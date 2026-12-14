#define UNICODE
#define NOMINMAX
#define _WIN32_WINNT 0x0602
#include <windows.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <d3d11.h>
#include <d3d10.h>
#include <dxgi1_2.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mfmediaengine.h>
#include <mferror.h>
#include <wrl/client.h>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdarg>
#include <string>
#include "VideoPolicy.h"
#include "RangeStream.h"
using Microsoft::WRL::ComPtr;
namespace {
void report(const char* format,...) {
    char text[1024]{};va_list args;va_start(args,format);
    _vsnprintf_s(text,_countof(text)-2,_TRUNCATE,format,args);va_end(args);
    strcat_s(text,"\n");DWORD written=0;
    WriteFile(GetStdHandle(STD_OUTPUT_HANDLE),text,static_cast<DWORD>(strlen(text)),&written,nullptr);
}
void require(HRESULT hr) {if(FAILED(hr))throw hr;}
struct Foundation {
    Foundation(){require(MFStartup(MF_VERSION));}
    ~Foundation(){MFShutdown();}
};
struct Notify final:IMFMediaEngineNotify {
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
    STDMETHODIMP EventNotify(DWORD event,DWORD_PTR parameter,DWORD detail) override {
        if(event==MF_MEDIA_ENGINE_EVENT_NOTIFYSTABLESTATE)SetEvent(reinterpret_cast<HANDLE>(parameter));
        else if(event==MF_MEDIA_ENGINE_EVENT_ENDED)ended=true;
        else if(event==MF_MEDIA_ENGINE_EVENT_ERROR)error=FAILED(static_cast<HRESULT>(detail))?static_cast<HRESULT>(detail):E_FAIL;
        return S_OK;
    }
};
struct WindowState {
    bool stop=false,resized=false,displayChanged=false;
};
LRESULT CALLBACK windowProc(HWND window,UINT message,WPARAM w,LPARAM l) {
    auto* state=reinterpret_cast<WindowState*>(GetWindowLongPtrW(window,GWLP_USERDATA));
    if(message==WM_NCCREATE) {
        state=static_cast<WindowState*>(reinterpret_cast<CREATESTRUCTW*>(l)->lpCreateParams);
        SetWindowLongPtrW(window,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(state));
    }
    if(state) {
        if(message==WM_CLOSE||(message==WM_KEYDOWN&&w==VK_ESCAPE)) {state->stop=true;return 0;}
        if(message==WM_SIZE)state->resized=true;
        if(message==WM_DISPLAYCHANGE||message==WM_DPICHANGED)state->displayChanged=true;
    }
    if(message==WM_ERASEBKGND)return 1;
    if(message==WM_PAINT) {PAINTSTRUCT p{};BeginPaint(window,&p);EndPaint(window,&p);return 0;}
    return DefWindowProcW(window,message,w,l);
}
struct Window {
    HWND value=nullptr;
    ~Window(){if(value)DestroyWindow(value);}
};
struct Media {
    ComPtr<IMFMediaEngine> engine;
    ~Media(){if(engine)engine->Shutdown();}
};
void captureFrame(ID3D11Device* device,ID3D11DeviceContext* context,ID3D11Texture2D* image,const std::wstring& path) {
    D3D11_TEXTURE2D_DESC description{};image->GetDesc(&description);
    description.Usage=D3D11_USAGE_STAGING;description.BindFlags=0;description.CPUAccessFlags=D3D11_CPU_ACCESS_READ;description.MiscFlags=0;
    ComPtr<ID3D11Texture2D> copy;require(device->CreateTexture2D(&description,nullptr,&copy));context->CopyResource(copy.Get(),image);
    D3D11_MAPPED_SUBRESOURCE pixels{};require(context->Map(copy.Get(),0,D3D11_MAP_READ,0,&pixels));
    struct Unmap {ID3D11DeviceContext* c;ID3D11Texture2D* t;~Unmap(){c->Unmap(t,0);}} unmap{context,copy.Get()};
    HANDLE file=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(file==INVALID_HANDLE_VALUE)throw HRESULT_FROM_WIN32(GetLastError());
    struct Close {HANDLE h;~Close(){CloseHandle(h);}} close{file};
    BITMAPINFOHEADER info{};info.biSize=sizeof(info);info.biWidth=static_cast<LONG>(description.Width);info.biHeight=-static_cast<LONG>(description.Height);
    info.biPlanes=1;info.biBitCount=32;info.biCompression=BI_RGB;info.biSizeImage=description.Width*description.Height*4;
    BITMAPFILEHEADER header{};header.bfType=0x4d42;header.bfOffBits=sizeof(header)+sizeof(info);header.bfSize=header.bfOffBits+info.biSizeImage;
    auto write=[&](const void* data,DWORD size) {DWORD written=0;if(!WriteFile(file,data,size,&written,nullptr)||written!=size)throw HRESULT_FROM_WIN32(ERROR_WRITE_FAULT);};
    write(&header,sizeof(header));write(&info,sizeof(info));
    for(UINT y=0;y<description.Height;++y)write(static_cast<const BYTE*>(pixels.pData)+y*pixels.RowPitch,description.Width*4);
}
// Read metadata without decoding the movie a second time. Hardware capability
// and DXGI negotiation are not measurements of the driver's actual workload;
// the latter is checked independently by the standalone verification.
ComPtr<IMFByteStream> byteStream(IStream* source) {
    ComPtr<IStream> clone;require(source->Clone(&clone));LARGE_INTEGER zero{};require(clone->Seek(zero,STREAM_SEEK_SET,nullptr));
    ComPtr<IMFByteStream> bytes;require(MFCreateMFByteStreamOnStream(clone.Get(),&bytes));return bytes;
}
void inspectVideo(IStream* source,IMFDXGIDeviceManager* manager,ID3D11Device* device,unsigned& width,unsigned& height) {
    ComPtr<IMFAttributes> attributes;require(MFCreateAttributes(&attributes,3));
    require(attributes->SetUnknown(MF_SOURCE_READER_D3D_MANAGER,manager));
    require(attributes->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS,TRUE));
    auto bytes=byteStream(source);
    ComPtr<IMFSourceReader> reader;require(MFCreateSourceReaderFromByteStream(bytes.Get(),attributes.Get(),&reader));
    require(reader->SetStreamSelection(static_cast<DWORD>(MF_SOURCE_READER_ALL_STREAMS),FALSE));
    require(reader->SetStreamSelection(static_cast<DWORD>(MF_SOURCE_READER_FIRST_VIDEO_STREAM),TRUE));
    ComPtr<IMFMediaType> native;require(reader->GetNativeMediaType(static_cast<DWORD>(MF_SOURCE_READER_FIRST_VIDEO_STREAM),0,&native));
    GUID subtype{};require(native->GetGUID(MF_MT_SUBTYPE,&subtype));
    if(subtype!=MFVideoFormat_H264)throw MF_E_INVALIDMEDIATYPE;
    require(MFGetAttributeSize(native.Get(),MF_MT_FRAME_SIZE,&width,&height));
    if(!width||!height||width>16384||height>16384)throw MF_E_INVALIDMEDIATYPE;
    ComPtr<ID3D11VideoDevice> video;require(device->QueryInterface(IID_PPV_ARGS(&video)));
    D3D11_VIDEO_DECODER_DESC description{};description.Guid=D3D11_DECODER_PROFILE_H264_VLD_NOFGT;
    description.SampleWidth=width;description.SampleHeight=height;description.OutputFormat=DXGI_FORMAT_NV12;
    UINT count=0;require(video->GetVideoDecoderConfigCount(&description,&count));
    for(UINT i=0;i<count;++i) {
        D3D11_VIDEO_DECODER_CONFIG configuration{};require(video->GetVideoDecoderConfig(&description,i,&configuration));
        ComPtr<ID3D11VideoDecoder> decoder;
        if(SUCCEEDED(video->CreateVideoDecoder(&description,&configuration,&decoder))) {
            report("DXVA H.264 capability available: native=%ux%u; hardware acceleration enabled.",width,height);
            return;
        }
    }
    throw DXGI_ERROR_UNSUPPORTED;
}
unsigned play(const std::wstring& path,HWND owner,DWORD parent,double volume,bool hidden,unsigned skipAfter,const std::wstring& capture,uint64_t offset,uint64_t length,HANDLE inherited) {
    WindowState state;WNDCLASSW cls{};cls.lpfnWndProc=&windowProc;cls.hInstance=GetModuleHandleW(nullptr);
    cls.lpszClassName=L"NFH_CutscenePlayer";cls.hbrBackground=static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    cls.hCursor=LoadCursorW(nullptr,IDC_ARROW);if(!RegisterClassW(&cls))throw HRESULT_FROM_WIN32(GetLastError());
    RECT view{0,0,640,360};POINT origin{};HMONITOR monitor=nullptr;bool fullscreen=false;
    if(owner) {
        if(!IsWindow(owner)||!GetClientRect(owner,&view)||!ClientToScreen(owner,&origin))throw E_INVALIDARG;
        const LONG_PTR style=GetWindowLongPtrW(owner,GWL_STYLE);
        fullscreen=(style&WS_POPUP)&&!(style&WS_CAPTION);monitor=MonitorFromWindow(owner,MONITOR_DEFAULTTONEAREST);
    }
    // The video window is intentionally unowned. DirectDraw may minimize its
    // game window on deactivation; an owned video window would disappear too.
    // Fullscreen: never take activation from the game. Deactivating the
    // DirectDraw window is what makes it minimize; Esc still reaches the host.
    const DWORD exStyle=WS_EX_TOOLWINDOW|(fullscreen?(WS_EX_NOACTIVATE|WS_EX_TOPMOST):0);
    Window window;window.value=CreateWindowExW(exStyle,cls.lpszClassName,L"Neighbours from Hell — cutscene",WS_POPUP,
        origin.x,origin.y,view.right,view.bottom,nullptr,nullptr,cls.hInstance,&state);
    if(!window.value)throw HRESULT_FROM_WIN32(GetLastError());
    auto reveal=[&]() {
        if(fullscreen)ShowWindow(window.value,SW_SHOWNOACTIVATE);
        else {ShowWindow(window.value,SW_SHOWNORMAL);SetForegroundWindow(window.value);}
    };
    if(!hidden)reveal();
    auto resizeFullscreen=[&]() {
        if(!fullscreen||hidden)return;
        monitor=MonitorFromWindow(owner,MONITOR_DEFAULTTONEAREST);
        MONITORINFO info{sizeof(info)};
        if(GetMonitorInfoW(monitor,&info))SetWindowPos(window.value,nullptr,info.rcMonitor.left,info.rcMonitor.top,
            info.rcMonitor.right-info.rcMonitor.left,info.rcMonitor.bottom-info.rcMonitor.top,SWP_NOZORDER|SWP_NOACTIVATE);
    };
    resizeFullscreen();GetClientRect(window.value,&view);
    Foundation foundation;
    ComPtr<IStream> source;require(inherited?RangeStream::fromHandle(inherited,offset,length,&source):RangeStream::open(path.c_str(),offset,length,&source));
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;
    require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,
        D3D11_CREATE_DEVICE_VIDEO_SUPPORT|D3D11_CREATE_DEVICE_BGRA_SUPPORT,nullptr,0,D3D11_SDK_VERSION,&device,nullptr,&context));
    ComPtr<ID3D10Multithread> multithread;require(device.As(&multithread));multithread->SetMultithreadProtected(TRUE);
    ComPtr<IMFDXGIDeviceManager> manager;UINT token=0;require(MFCreateDXGIDeviceManager(&token,&manager));
    require(manager->ResetDevice(device.Get(),token));
    unsigned width=0,height=0;inspectVideo(source.Get(),manager.Get(),device.Get(),width,height);
    ComPtr<IDXGIDevice> dxgi;require(device.As(&dxgi));ComPtr<IDXGIAdapter> adapter;require(dxgi->GetAdapter(&adapter));
    DXGI_ADAPTER_DESC adapterInfo{};require(adapter->GetDesc(&adapterInfo));
    report("GPU adapter: vendor=%04x device=%04x; D3D11 hardware device.",adapterInfo.VendorId,adapterInfo.DeviceId);
    ComPtr<IDXGIFactory2> factory;require(adapter->GetParent(IID_PPV_ARGS(&factory)));
    resizeFullscreen();GetClientRect(window.value,&view);
    DXGI_SWAP_CHAIN_DESC1 description{};description.Width=std::max<LONG>(1,view.right);description.Height=std::max<LONG>(1,view.bottom);
    description.Format=DXGI_FORMAT_B8G8R8A8_UNORM;description.SampleDesc.Count=1;description.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;
    description.BufferCount=2;description.SwapEffect=DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    ComPtr<IDXGISwapChain1> swap;require(factory->CreateSwapChainForHwnd(device.Get(),window.value,&description,nullptr,nullptr,&swap));
    require(factory->MakeWindowAssociation(window.value,DXGI_MWA_NO_ALT_ENTER));
    ComPtr<ID3D11Texture2D> backBuffer;ComPtr<ID3D11RenderTargetView> target;
    auto buffers=[&]() {
        require(swap->GetBuffer(0,IID_PPV_ARGS(&backBuffer)));
        require(device->CreateRenderTargetView(backBuffer.Get(),nullptr,&target));
    };buffers();
    ComPtr<Notify> notify;notify.Attach(new Notify);
    ComPtr<IMFAttributes> attributes;require(MFCreateAttributes(&attributes,3));
    require(attributes->SetUnknown(MF_MEDIA_ENGINE_DXGI_MANAGER,manager.Get()));
    require(attributes->SetUnknown(MF_MEDIA_ENGINE_CALLBACK,notify.Get()));
    require(attributes->SetUINT32(MF_MEDIA_ENGINE_VIDEO_OUTPUT_FORMAT,DXGI_FORMAT_B8G8R8A8_UNORM));
    ComPtr<IMFMediaEngineClassFactory> mediaFactory;require(CoCreateInstance(CLSID_MFMediaEngineClassFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&mediaFactory)));
    Media media;require(mediaFactory->CreateInstance(0,attributes.Get(),&media.engine));
    require(media.engine->SetVolume(hidden?0.0:std::clamp(volume,0.0,1.0)));
    auto bytes=byteStream(source.Get());ComPtr<IMFMediaEngineEx> extended;require(media.engine.As(&extended));
    BSTR hint=SysAllocString(L"cutscene.mp4");if(!hint)throw E_OUTOFMEMORY;
    const HRESULT sourceResult=extended->SetSourceFromByteStream(bytes.Get(),hint);SysFreeString(hint);require(sourceResult);
    require(media.engine->Play());
    HANDLE parentProcess=parent?OpenProcess(SYNCHRONIZE,FALSE,parent):nullptr;
    struct Close {HANDLE h;~Close(){if(h)CloseHandle(h);}} parentOwner{parentProcess};
    if(parent&&!parentProcess)throw HRESULT_FROM_WIN32(GetLastError());
    const ULONGLONG started=GetTickCount64();ULONGLONG lastFrame=started;unsigned frames=0;
    bool shown=false;unsigned result=Cutscenes::Ended;
    while(!notify->ended&&!state.stop) {
        MSG message{};
        while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)) {
            if(message.message==WM_QUIT) {state.stop=true;break;}
            TranslateMessage(&message);DispatchMessageW(&message);
        }
        if(parentProcess&&WaitForSingleObject(parentProcess,0)==WAIT_OBJECT_0) {result=Cutscenes::ParentClosed;break;}
        if(owner&&!IsWindow(owner)) {result=Cutscenes::ParentClosed;break;}
        require(notify->error.load());
        if(state.displayChanged) {state.displayChanged=false;resizeFullscreen();}
        if(state.resized) {
            state.resized=false;GetClientRect(window.value,&view);
            if(view.right>0&&view.bottom>0) {
                target.Reset();backBuffer.Reset();
                require(swap->ResizeBuffers(0,static_cast<UINT>(view.right),static_cast<UINT>(view.bottom),DXGI_FORMAT_UNKNOWN,0));buffers();
            }
        }
        LONGLONG tick=0;
        const HRESULT tickResult=media.engine->OnVideoStreamTick(&tick);require(tickResult);
        if(tickResult==S_OK) {
            const float black[4]={0,0,0,1};context->ClearRenderTargetView(target.Get(),black);
            auto p=Cutscenes::place(width,height,static_cast<unsigned>(view.right),static_cast<unsigned>(view.bottom));
            if(p.visible) {
                MFVideoNormalizedRect sourceRect{p.left,p.top,p.right,p.bottom};MFARGB border{0,0,0,255};
                require(media.engine->TransferVideoFrame(backBuffer.Get(),&sourceRect,&p.destination,&border));
            }
            if(!frames&&!capture.empty())captureFrame(device.Get(),context.Get(),backBuffer.Get(),capture);
            require(swap->Present(hidden?0:1,0));++frames;lastFrame=GetTickCount64();
            if(!shown) {
                shown=true;report("READY native=%ux%u viewport=%ldx%ld; scaled to fit, aspect kept.",width,height,view.right,view.bottom);
                if(!hidden) {reveal();resizeFullscreen();}
            }
        }
        const ULONGLONG now=GetTickCount64();
        if(skipAfter&&now-started>=skipAfter)PostMessageW(window.value,WM_KEYDOWN,VK_ESCAPE,0);
        if(now-lastFrame>30000)throw HRESULT_FROM_WIN32(WAIT_TIMEOUT);
        if(!state.stop)MsgWaitForMultipleObjectsEx(0,nullptr,10,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
    }
    if(state.stop)result=Cutscenes::Skipped;
    if(!frames&&result==Cutscenes::Ended)throw MF_E_INVALID_FILE_FORMAT;
    report("Finished: result=%u frames=%u elapsed=%llu ms.",result,frames,GetTickCount64()-started);
    if(parent&&!hidden)AllowSetForegroundWindow(parent);
    return result;
}
}
int WINAPI wWinMain(HINSTANCE,HINSTANCE,PWSTR,int) {
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
    // The embedded DPI manifest also covers Windows 8/8.1: no DPI bitmap
    // virtualization may scale the encoded pixels after our 1:1 placement.
    int count=0;auto args=CommandLineToArgvW(GetCommandLineW(),&count);if(!args)return Cutscenes::Failed;
    struct Free {wchar_t** p;~Free(){LocalFree(p);}} arguments{args};
    if(count!=8&&count!=9&&count!=10&&count!=11)return Cutscenes::Failed;
    wchar_t* end=nullptr;const auto window=_wcstoui64(args[2],&end,10);if(!end||*end)return Cutscenes::Failed;
    const unsigned long parent=wcstoul(args[3],&end,10);if(!end||*end)return Cutscenes::Failed;
    const double volume=wcstod(args[4],&end);if(!end||*end||!std::isfinite(volume))return Cutscenes::Failed;
    const bool hidden=!wcscmp(args[5],L"hidden");if(!hidden&&wcscmp(args[5],L"show"))return Cutscenes::Failed;
    if(count==9&&!hidden)return Cutscenes::Failed;
    const unsigned long skip=wcstoul(args[6],&end,10);if(!end||*end)return Cutscenes::Failed;
    if(wcscmp(args[7],L"v1"))return Cutscenes::Failed;
    uint64_t offset=0,length=0;
    if(count>=10) {
        offset=_wcstoui64(args[8],&end,10);if(!end||*end||args[8][0]==L'-')return Cutscenes::Failed;
        length=_wcstoui64(args[9],&end,10);if(!end||*end||!length||args[9][0]==L'-')return Cutscenes::Failed;
    }
    HANDLE inherited=nullptr;
    if(count==11) {
        const auto handle=_wcstoui64(args[10],&end,10);if(!end||*end||!handle||handle>UINTPTR_MAX)return Cutscenes::Failed;
        inherited=reinterpret_cast<HANDLE>(static_cast<uintptr_t>(handle));
    }
    struct CloseInherited {HANDLE h;~CloseInherited(){if(h)CloseHandle(h);}} closeInherited{inherited};
    const HRESULT initialized=CoInitializeEx(nullptr,COINIT_MULTITHREADED);if(FAILED(initialized))return Cutscenes::Unavailable;
    struct Uninit {~Uninit(){CoUninitialize();}} uninit;
    try{return static_cast<int>(play(args[1],reinterpret_cast<HWND>(static_cast<uintptr_t>(window)),parent,volume,hidden,skip,count==9?args[8]:L"",offset,length,inherited));}
    catch(HRESULT error) {report("Video unavailable: HRESULT=%08lx; continue normal loading.",static_cast<unsigned long>(error));return Cutscenes::Unavailable;}
    catch(...) {report("Video failed; continue normal loading.");return Cutscenes::Failed;}
}
