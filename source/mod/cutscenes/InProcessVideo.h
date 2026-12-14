#pragma once
// Decodes a cutscene on a private worker thread and publishes finished frames
// as 24-bit TGA images that the game's own loading screen can draw. Nothing in
// here touches the game's graphics objects, window or COM apartment.
#include <windows.h>
#include <d3d11.h>
#include <d3d10.h>
#include <dxgi.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfmediaengine.h>
#include <mferror.h>
#include <wrl/client.h>
#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>
#include "VideoPolicy.h"
#include "RangeStream.h"

namespace Cutscenes {
using Microsoft::WRL::ComPtr;

struct VideoNotify final:IMFMediaEngineNotify {
    std::atomic<ULONG> references{1};
    std::atomic<bool> ended{false};
    std::atomic<HRESULT> error{S_OK};
    STDMETHODIMP QueryInterface(REFIID iid,void** out) override {
        if(!out)return E_POINTER;*out=nullptr;
        if(iid!=__uuidof(IUnknown)&&iid!=__uuidof(IMFMediaEngineNotify))return E_NOINTERFACE;
        *out=static_cast<IMFMediaEngineNotify*>(this);AddRef();return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override{return ++references;}
    STDMETHODIMP_(ULONG) Release() override {const ULONG n=--references;if(!n)delete this;return n;}
    STDMETHODIMP EventNotify(DWORD event,DWORD_PTR,DWORD detail) override {
        if(event==MF_MEDIA_ENGINE_EVENT_ENDED)ended=true;
        else if(event==MF_MEDIA_ENGINE_EVENT_ERROR)error=FAILED(static_cast<HRESULT>(detail))?static_cast<HRESULT>(detail):E_FAIL;
        return S_OK;
    }
};

// Letterbox canvas with the aspect of the game's screen: the loading screen
// covers the whole screen with its picture, so a canvas of the same aspect is
// neither cropped nor stretched, and the clip is fitted inside it.
inline void canvasSize(unsigned width,unsigned height,unsigned viewWidth,unsigned viewHeight,unsigned& canvasWidth,unsigned& canvasHeight) {
    (void)width;(void)height;
    // Same pixel size as the game's screen: the picture is then shown 1:1
    // whether the engine scales it or draws it unscaled.
    if(viewWidth&&viewHeight&&viewWidth<=4096&&viewHeight<=4096){canvasWidth=viewWidth;canvasHeight=viewHeight;return;}
    canvasWidth=1280;canvasHeight=720;
}

class VideoDecoder {
public:
    enum State : int { Opening=0, Playing=1, Ended=2, Failed=3 };
    VideoDecoder()=default;
    VideoDecoder(const VideoDecoder&)=delete;VideoDecoder& operator=(const VideoDecoder&)=delete;
    ~VideoDecoder(){stop();} // Owners that saw stop() fail never destroy the object.
    // Starts the worker and waits up to timeoutMs for the first frame.
    bool start(const std::wstring& path,uint64_t offset,uint64_t length,HANDLE sourceHandle,double volume,unsigned viewWidth,unsigned viewHeight,DWORD timeoutMs) {
        viewWidth_=viewWidth;viewHeight_=viewHeight;path_=path;offset_=offset;length_=length;volume_=volume;
        if(sourceHandle&&!DuplicateHandle(GetCurrentProcess(),sourceHandle,GetCurrentProcess(),&handle_,0,FALSE,DUPLICATE_SAME_ACCESS))return false;
        wake_=CreateEventW(nullptr,TRUE,FALSE,nullptr);if(!wake_)return false;
        thread_=CreateThread(nullptr,0,&VideoDecoder::entry,this,0,nullptr);if(!thread_)return false;
        const ULONGLONG begin=GetTickCount64();
        while(GetTickCount64()-begin<timeoutMs) {
            const int s=state_.load();
            if(s==Playing||s==Ended)return frames_.load()>0;
            if(s==Failed)return false;
            Sleep(5);
        }
        return false;
    }
    // False when the worker did not finish in time. It still uses this object,
    // so the owner must then leak the decoder instead of destroying it.
    bool stop() {
        stop_=true;
        if(wake_)SetEvent(wake_);
        if(thread_) {
            if(WaitForSingleObject(thread_,10000)!=WAIT_OBJECT_0)return false;
            CloseHandle(thread_);thread_=nullptr;
        }
        if(wake_) {CloseHandle(wake_);wake_=nullptr;}
        if(handle_) {CloseHandle(handle_);handle_=nullptr;}
        return true;
    }
    // Game thread: 1 = new frame in *tga, 0 = nothing new yet, 2 = finished.
    int next(const BYTE** tga,size_t* size) {
        released_=true;
        {
            std::lock_guard<std::mutex> guard(lock_);
            if(serial_!=served_) {served_=serial_;shown_.swap(ready_);*tga=shown_.data();*size=shown_.size();return 1;}
        }
        const int s=state_.load();
        if(s==Ended||s==Failed)return 2;
        return 0;
    }
    unsigned frames() const{return frames_.load();}
    unsigned canvasWidth()const{return canvasW_;}
    unsigned canvasHeight()const{return canvasH_;}
    unsigned width()const{return nativeWidth_;}
    unsigned height()const{return nativeHeight_;}
    HRESULT error() const{return error_.load();}
    const char* stage() const{return stage_;}
private:
    std::wstring path_;uint64_t offset_=0,length_=0;double volume_=1;
    HANDLE handle_=nullptr,thread_=nullptr,wake_=nullptr;
    std::atomic<bool> stop_{false},released_{false};
    std::atomic<int> state_{Opening};
    std::atomic<unsigned> frames_{0};
    std::atomic<HRESULT> error_{S_OK};
    const char* volatile stage_="start";
    unsigned nativeWidth_=0,nativeHeight_=0,canvasW_=0,canvasH_=0,viewWidth_=0,viewHeight_=0;
    std::mutex lock_;
    std::vector<BYTE> ready_,shown_;
    unsigned serial_=0,served_=0;

    static DWORD WINAPI entry(void* self){return static_cast<VideoDecoder*>(self)->run();}
    static void require(HRESULT hr){if(FAILED(hr))throw hr;}
    void publish(const BYTE* bgra,unsigned pitch,unsigned width,unsigned height) {
        std::vector<BYTE> tga(18+size_t(width)*height*3);
        tga[2]=2;tga[12]=BYTE(width);tga[13]=BYTE(width>>8);tga[14]=BYTE(height);tga[15]=BYTE(height>>8);tga[16]=24;
        BYTE* out=tga.data()+18;
        for(unsigned y=0;y<height;++y) {
            const BYTE* row=bgra+size_t(height-1-y)*pitch; // bottom-up TGA
            for(unsigned x=0;x<width;++x,out+=3,row+=4) {out[0]=row[0];out[1]=row[1];out[2]=row[2];}
        }
        std::lock_guard<std::mutex> guard(lock_);
        ready_.swap(tga);++serial_;
    }
    DWORD run() {
        const HRESULT com=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
        if(FAILED(com)) {error_=com;stage_="com";state_=Failed;return 1;}
        bool started=false;
        try {
            stage_="mfstartup";require(MFStartup(MF_VERSION));started=true;
            play();
            state_=Ended;
        } catch(HRESULT hr) {error_=hr;state_=Failed;}
        catch(...) {error_=E_FAIL;state_=Failed;}
        if(started)MFShutdown();
        CoUninitialize();
        return 0;
    }
    void play() {
        stage_="source";
        ComPtr<IStream> source;
        require(handle_?RangeStream::fromHandle(handle_,offset_,length_,&source):RangeStream::open(path_.c_str(),offset_,length_,&source));
        stage_="d3d11";
        ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;
        require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,
            D3D11_CREATE_DEVICE_VIDEO_SUPPORT|D3D11_CREATE_DEVICE_BGRA_SUPPORT,nullptr,0,D3D11_SDK_VERSION,&device,nullptr,&context));
        ComPtr<ID3D10Multithread> multithread;require(device.As(&multithread));multithread->SetMultithreadProtected(TRUE);
        ComPtr<IMFDXGIDeviceManager> manager;UINT token=0;require(MFCreateDXGIDeviceManager(&token,&manager));
        require(manager->ResetDevice(device.Get(),token));
        stage_="engine";
        ComPtr<VideoNotify> notify;notify.Attach(new VideoNotify);
        ComPtr<IMFAttributes> attributes;require(MFCreateAttributes(&attributes,3));
        require(attributes->SetUnknown(MF_MEDIA_ENGINE_DXGI_MANAGER,manager.Get()));
        require(attributes->SetUnknown(MF_MEDIA_ENGINE_CALLBACK,notify.Get()));
        require(attributes->SetUINT32(MF_MEDIA_ENGINE_VIDEO_OUTPUT_FORMAT,DXGI_FORMAT_B8G8R8A8_UNORM));
        ComPtr<IMFMediaEngineClassFactory> factory;
        require(CoCreateInstance(CLSID_MFMediaEngineClassFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory)));
        ComPtr<IMFMediaEngine> engine;require(factory->CreateInstance(0,attributes.Get(),&engine));
        struct Shutdown {IMFMediaEngine* e;~Shutdown(){e->Shutdown();}} shutdown{engine.Get()};
        require(engine->SetVolume(volume_<0?0.0:volume_>1?1.0:volume_));
        ComPtr<IStream> clone;require(source->Clone(&clone));LARGE_INTEGER zero{};require(clone->Seek(zero,STREAM_SEEK_SET,nullptr));
        ComPtr<IMFByteStream> bytes;require(MFCreateMFByteStreamOnStream(clone.Get(),&bytes));
        ComPtr<IMFMediaEngineEx> extended;require(engine.As(&extended));
        BSTR hint=SysAllocString(L"cutscene.mp4");if(!hint)throw E_OUTOFMEMORY;
        const HRESULT sourceResult=extended->SetSourceFromByteStream(bytes.Get(),hint);SysFreeString(hint);require(sourceResult);
        stage_="play";require(engine->Play());
        ComPtr<ID3D11Texture2D> canvas,staging;ComPtr<ID3D11RenderTargetView> target;
        unsigned& canvasW=canvasW_;unsigned& canvasH=canvasH_;Placement placement;
        ULONGLONG lastFrame=GetTickCount64();
        stage_="decode";
        while(!stop_&&!notify->ended) {
            require(notify->error.load());
            LONGLONG tick=0;const HRESULT tickResult=engine->OnVideoStreamTick(&tick);require(tickResult);
            if(tickResult==S_OK) {
                if(!canvas) {
                    DWORD w=0,h=0;require(engine->GetNativeVideoSize(&w,&h));
                    if(!w||!h||w>16384||h>16384)throw MF_E_INVALIDMEDIATYPE;
                    nativeWidth_=w;nativeHeight_=h;canvasSize(w,h,viewWidth_,viewHeight_,canvasW,canvasH);
                    placement=place(w,h,canvasW,canvasH);
                    D3D11_TEXTURE2D_DESC d{};d.Width=canvasW;d.Height=canvasH;d.MipLevels=1;d.ArraySize=1;
                    d.Format=DXGI_FORMAT_B8G8R8A8_UNORM;d.SampleDesc.Count=1;d.Usage=D3D11_USAGE_DEFAULT;d.BindFlags=D3D11_BIND_RENDER_TARGET;
                    require(device->CreateTexture2D(&d,nullptr,&canvas));
                    require(device->CreateRenderTargetView(canvas.Get(),nullptr,&target));
                    d.Usage=D3D11_USAGE_STAGING;d.BindFlags=0;d.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
                    require(device->CreateTexture2D(&d,nullptr,&staging));
                }
                const float black[4]={0,0,0,1};context->ClearRenderTargetView(target.Get(),black);
                MFVideoNormalizedRect sourceRect{0,0,1,1};MFARGB border{0,0,0,255};
                require(engine->TransferVideoFrame(canvas.Get(),&sourceRect,&placement.destination,&border));
                context->CopyResource(staging.Get(),canvas.Get());
                D3D11_MAPPED_SUBRESOURCE pixels{};require(context->Map(staging.Get(),0,D3D11_MAP_READ,0,&pixels));
                publish(static_cast<const BYTE*>(pixels.pData),pixels.RowPitch,canvasW,canvasH);
                context->Unmap(staging.Get(),0);
                ++frames_;state_=Playing;
                if(!released_) {
                    // First frame is ready; hold the clock (and sound) until the
                    // game thread starts drawing it.
                    engine->Pause();
                    while(!stop_&&!released_)WaitForSingleObject(wake_,5);
                    if(!stop_)require(engine->Play());
                }
                lastFrame=GetTickCount64();
            }
            if(GetTickCount64()-lastFrame>30000)throw HRESULT_FROM_WIN32(WAIT_TIMEOUT);
            WaitForSingleObject(wake_,4);
        }
        stage_="done";
    }
};
}
