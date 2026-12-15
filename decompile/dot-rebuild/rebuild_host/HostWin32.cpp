#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <shlobj.h>
#include "run_session.hpp"
#include "scene_assets.hpp"
#include "host_media.hpp"
#include "diagnostic_viewport.hpp"
#include "episode_ui.hpp"
#include "episode_snapshot.hpp"
#include <cstring>
#include "diagnostic_pointer.hpp"
#include "../rebuild_scene_render/scene_render.hpp"
#include "../rebuild_scene_render/scene_camera.hpp"
#include "../rebuild_scene_render/camera_focus.hpp"
#include "../rebuild_audio/event_audio.hpp"
#include "../rebuild_audio/scene_output.hpp"
#include <algorithm>
#include <memory>
#include <limits>
#include <iterator>
#include <string>
#include <vector>
#include <optional>

namespace {
using nfh::rebuild::RunSession;
constexpr wchar_t className[]=L"NFH84-Reconstruction-DevHost";
namespace ui=nfh::rebuild::ui;
namespace render=nfh::b84::scene_render;
// Original WindowContext::configureWindowed (0x428af0) uses 0x80c80000:
// caption + system menu, without a resize frame or a maximize button.
constexpr DWORD classicWindowStyle=WS_POPUP|WS_CAPTION|WS_SYSMENU;
static_assert(classicWindowStyle==0x80c80000u);
template<class Function> Function optionalUser32(const char* name) noexcept {
    const auto address=GetProcAddress(GetModuleHandleW(L"user32.dll"),name);
    Function function{};
    static_assert(sizeof(function)==sizeof(address));
    std::memcpy(&function,&address,sizeof(function));
    return function;
}
void makeDpiAware() noexcept {
    using SetContext=BOOL (WINAPI*)(HANDLE);
    using SetAware=BOOL (WINAPI*)();
    if(const auto set=optionalUser32<SetContext>("SetProcessDpiAwarenessContext"))
        if(set(reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-4))))return; // Per-monitor V2
    if(const auto set=optionalUser32<SetAware>("SetProcessDPIAware"))set();
}
std::optional<std::filesystem::path> chooseGameData() {
    // Bootstrap only. The dialog supplies a directory to the normal validated
    // loader, does not alter CWD, and never enables a save profile.
    std::wstring path(32768,L'\0');
    OPENFILENAMEW dialog{};
    dialog.lStructSize=sizeof(dialog);
    dialog.lpstrFilter=L"Build 84 data archive (gamedata.bnd)\0gamedata.bnd\0\0";
    dialog.lpstrTitle=L"Choose gamedata.bnd in Build 84's build\\data folder";
    dialog.lpstrFile=path.data();
    dialog.nMaxFile=static_cast<DWORD>(path.size());
    dialog.Flags=OFN_PATHMUSTEXIST|OFN_FILEMUSTEXIST|OFN_NOCHANGEDIR|OFN_DONTADDTORECENT;
    if(!GetOpenFileNameW(&dialog))return std::nullopt;
    path.resize(std::char_traits<wchar_t>::length(path.c_str()));
    return std::filesystem::path(path).parent_path();
}
void placeClassicWindow(HWND hwnd,const RECT* suggested=nullptr,UINT dpi=0) noexcept {
    using QueryDpi=UINT (WINAPI*)(HWND);
    using AdjustDpi=BOOL (WINAPI*)(LPRECT,DWORD,BOOL,DWORD,UINT);
    MONITORINFO info{};
    info.cbSize=sizeof(info);
    const auto monitor=suggested?MonitorFromRect(suggested,MONITOR_DEFAULTTONEAREST)
                               :MonitorFromWindow(hwnd,MONITOR_DEFAULTTOPRIMARY);
    if(!GetMonitorInfoW(monitor,&info))return;
    if(!dpi)
        if(const auto getDpi=optionalUser32<QueryDpi>("GetDpiForWindow"))dpi=getDpi(hwnd);
    RECT border{};
    const auto adjust=optionalUser32<AdjustDpi>("AdjustWindowRectExForDpi");
    if(!(dpi && adjust && adjust(&border,classicWindowStyle,FALSE,0,dpi))){
        border={};
        if(!AdjustWindowRectEx(&border,classicWindowStyle,FALSE,0))return;
    }
    const auto& work=info.rcWork;
    const int frameW=border.right-border.left,frameH=border.bottom-border.top;
    const auto client=ui::fit(work.right-work.left-frameW,work.bottom-work.top-frameH);
    if(client.right<=client.left || client.bottom<=client.top)return;
    const LONG w=client.right-client.left+frameW,h=client.bottom-client.top+frameH;
    const LONG x=suggested?std::clamp(suggested->left,work.left,work.right-w)
                          :work.left+(work.right-work.left-w)/2;
    const LONG y=suggested?std::clamp(suggested->top,work.top,work.bottom-h)
                          :work.top+(work.bottom-work.top-h)/2;
    SetWindowPos(hwnd,nullptr,x,y,w,h,SWP_NOZORDER|SWP_NOACTIVATE);
}

// One verified PCM voice. The owning SceneOutput keeps a dedicated jingle
// slot separate from up to eight effects. Buffers live until WHDR_DONE/reset.
class WaveVoice {
    HWAVEOUT device{};
    WAVEHDR header{};
    std::shared_ptr<const render::PcmCue> cue;
    bool prepared=false;
public:
    WaveVoice()=default;
    WaveVoice(const WaveVoice&)=delete;
    WaveVoice& operator=(const WaveVoice&)=delete;
    ~WaveVoice(){
        if(!device)return;
        waveOutReset(device);
        if(prepared)waveOutUnprepareHeader(device,&header,sizeof(header));
        waveOutClose(device);
    }
    bool done() const {return (header.dwFlags & WHDR_DONE)!=0;}
    bool setPaused(bool paused) {
        return (paused?waveOutPause(device):waveOutRestart(device))==MMSYSERR_NOERROR;
    }
    bool play(std::shared_ptr<const render::PcmCue> sample) {
        if(!sample || device)return false;
        cue=std::move(sample);
        const auto pcm=cue->pcm;
        if(!pcm.sample_bytes || pcm.sample_offset>cue->bytes.size() ||
           pcm.sample_bytes>cue->bytes.size()-pcm.sample_offset ||
           pcm.sample_bytes>std::numeric_limits<DWORD>::max())return false;
        WAVEFORMATEX fmt{};
        fmt.wFormatTag=WAVE_FORMAT_PCM;
        fmt.nChannels=pcm.channels;
        fmt.wBitsPerSample=pcm.bits;
        fmt.nSamplesPerSec=pcm.frames_per_second;
        fmt.nBlockAlign=static_cast<WORD>(pcm.channels*(pcm.bits/8));
        if(!fmt.nBlockAlign || fmt.nSamplesPerSec>std::numeric_limits<DWORD>::max()/fmt.nBlockAlign)return false;
        fmt.nAvgBytesPerSec=fmt.nSamplesPerSec*fmt.nBlockAlign;
        if(waveOutOpen(&device,WAVE_MAPPER,&fmt,0,0,CALLBACK_NULL)!=MMSYSERR_NOERROR)return false;
        header.lpData=reinterpret_cast<LPSTR>(const_cast<std::uint8_t*>(cue->bytes.data()+pcm.sample_offset));
        header.dwBufferLength=static_cast<DWORD>(pcm.sample_bytes);
        if(waveOutPrepareHeader(device,&header,sizeof(header))!=MMSYSERR_NOERROR)return false;
        prepared=true;
        return waveOutWrite(device,&header,sizeof(header))==MMSYSERR_NOERROR;
    }
};
using PcmOutput=nfh::b84::audio::SceneOutput<WaveVoice>;
struct View {
    std::unique_ptr<RunSession> session;
    std::unique_ptr<nfh::rebuild::SceneAssets> art;
    std::optional<nfh::b84::tga::Image> thumb;
    std::unique_ptr<ui::Screen> screen;
    ui::State ui;
    bool diagnostics=false;
    std::wstring notice;
    std::filesystem::path data, graphics, sound;
    std::optional<std::filesystem::path> rebuiltProfile;
    std::unique_ptr<nfh::rebuild::HostMedia> media;
    static constexpr int canvasWidth=ui::width, canvasHeight=ui::worldHeight;
    std::vector<std::uint8_t> bgra;
    bool scenePixels=false;
    std::size_t decodedCues=0;
    bool audioEnabled=true;
    bool popupOpen=false;
    render::SceneCamera camera;
    render::CameraFocusPolicy cameraFocus;
    bool followWoody=true;
    nfh::b84::audio::EventAudio audioEvents;
    nfh::b84::audio::BackgroundMusic music;
    std::optional<DWORD> cameraTimer;
    PcmOutput audio;
};
std::wstring wide(const std::string& s) {
    if(s.empty()) return {};
    if(s.size()>65535) return L"(text too long)";
    const int size=static_cast<int>(s.size());
    const int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s.data(),size,nullptr,0);
    if(n<=0) return L"(invalid UTF-8)";
    std::wstring out(static_cast<std::size_t>(n),L'\0');
    if(MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s.data(),size,out.data(),n)!=n)
        return L"(invalid UTF-8)";
    return out;
}
void line(HDC dc,int x,int y,const std::wstring& s) {
    TextOutW(dc,x,y,s.data(),static_cast<int>(s.size()));
}
void loadPreview(View& v) {
    v.thumb.reset();
    if(!v.art || !v.session->bindings() || !v.session->data().observedRoom())return;
    if(v.session->actor() && v.session->actor()->actor() && v.session->actor()->room()==v.session->data().observedRoom()->name) {
        const auto* actor=v.session->actor()->actor();
        try {
            if(auto frame=v.session->bindings()->frame(actor->location.name,actor->animation,0)) {
                auto img=v.art->sprite(*frame);
                if(img){v.thumb.emplace(std::move(img.image));return;}
            }
        } catch(const std::exception&) {}
    }
    for(const auto& item:v.session->data().observedRoom()->placements) {
        if(!item.animation)continue;
        try {
            if(auto frame=v.session->bindings()->frame(item.name,*item.animation,0)) {
                auto img=v.art->sprite(*frame);
                if(img){v.thumb.emplace(std::move(img.image));return;}
            }
        } catch(const std::exception&) {}
    }
}
void refreshLiveMedia(View& v,bool advance,std::uint32_t elapsedMs=1000u/12u) {
    v.scenePixels=false;
    if(!v.media || !v.media->boundTo(*v.session))return;
    if(advance){
        // Event requests advance with the simulation, not with paint or
        // camera-only interpolation. Muting still consumes the requests.
        v.audio.retire();
        for(const auto& hit:v.audioEvents.drain(v.session->sceneSerial(),v.session->soundRequests(),
                     v.session->data().levelData(),v.media->soundSource().get(),v.audioEnabled)){
            if(!hit.pcm)continue;
            if(v.decodedCues<std::numeric_limits<std::size_t>::max())++v.decodedCues;
            if(!v.audio.play(hit))v.notice=L"Could not play a sound (device unavailable or voice limit).";
        }
    }
    const auto* room=v.session->data().observedRoom();
    const auto* stage=v.session->data().active();
    if(!v.media->hasGraphicsArchive() || !room || !stage)return;
    std::optional<render::PointI> actorLocal;
    std::optional<render::FocusPose> neighbor;
    const auto records=v.session->drawRecords();
    for(const auto& record:records){
        if(!record.active || !record.point || !record.room)continue;
        if(record.name=="woody" && record.room==room->name && v.followWoody)
            actorLocal=render::PointI{record.point->x,record.point->y};
        if(record.name=="neighbor" && v.cameraFocus.held()==render::FocusActor::neighbor){
            const auto parent=std::find_if(stage->layout.rooms.begin(),stage->layout.rooms.end(),
                [&](const auto& candidate){return candidate.name==*record.room;});
            if(parent!=stage->layout.rooms.end())
                neighbor=render::FocusPose{{parent->offset.x,parent->offset.y},{record.point->x,record.point->y}};
        }
    }
    if(!v.camera.updateScene({View::canvasWidth,View::canvasHeight},stage->layout,*room,actorLocal,
                            v.session->startupPending(),v.session->sceneFrame(),false,elapsedMs))return;
    if(v.cameraFocus.held())
        (void)render::applyFocus(v.camera,v.cameraFocus.afterEnabledWork(),{},neighbor);
    if(advance)v.camera.advance(elapsedMs);
    if(const auto ready=v.media->synchronize(render::Alpha::straight);!ready || !*ready)return;
    v.bgra.assign(std::size_t{View::canvasWidth}*View::canvasHeight*4,24);
    const render::PlaybackDraw pass{advance,v.camera.adjustment(),
        {View::canvasWidth,View::canvasHeight},{v.bgra.data(),v.bgra.size(),0,View::canvasWidth*4},
        {0,0,View::canvasWidth,View::canvasHeight}};
    const auto composed=v.media->draw(pass);
    if(!composed || !*composed)return;
    v.scenePixels=v.media->hasHouseBackground() ||
        std::any_of(v.bgra.begin(),v.bgra.end(),[](auto n){return n!=24;});
    v.audio.retire();
    for(const auto& cue: composed->cues) if(cue.pcm){
        if(v.decodedCues<std::numeric_limits<std::size_t>::max())++v.decodedCues;
        if(v.audioEnabled && !v.audio.play(cue.pcm))
            v.notice=L"Diagnostic PCM cue could not start (device unavailable or voice limit).";
    }
}
void bindLiveMedia(View& v) {
    v.audio.stop();
    v.media.reset();
    v.bgra.clear();
    v.scenePixels=false;
    v.decodedCues=0;
    v.camera={};
    v.cameraFocus=render::CameraFocusPolicy{};
    v.followWoody=true;
    v.cameraTimer.reset();
    v.audioEvents.reset();
    v.ui.selectedItem.clear();
    std::string issue;
    v.media=nfh::rebuild::HostMedia::bind(*v.session,v.data,v.graphics,v.sound,&issue);
    if(!v.media) {
        v.notice=L"Scene inspection only. Live compositor unavailable: "+wide(issue);
        return;
    }
    v.notice=L"Graphics and sound bound. F7 toggles sound.";
    if(!v.media->hasGraphicsArchive())v.notice=L"Graphics archive unavailable: "+wide(v.media->graphicsSource().detail);
    else if(!v.media->hasHouseBackground())v.notice=L"Room background unavailable: "+wide(std::string(v.media->houseMember()));
    else if(!v.media->hasSoundArchive())v.notice=L"Sound archive unavailable: "+wide(v.media->soundSource().detail);
    refreshLiveMedia(v,false);
}
nfh::rebuild::DiagnosticViewport liveArea(RECT client) {
    return nfh::rebuild::DiagnosticViewport::fit(client.right,client.bottom,View::canvasWidth,View::canvasHeight);
}
void printLiveMedia(HDC dc,const nfh::rebuild::DiagnosticViewport& area,const View& v) {
    if(area.right<=area.left || area.bottom<=area.top)return;
    BITMAPINFO dib{};
    dib.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    dib.bmiHeader.biWidth=View::canvasWidth;
    dib.bmiHeader.biHeight=-View::canvasHeight;
    dib.bmiHeader.biPlanes=1;
    dib.bmiHeader.biBitCount=32;
    dib.bmiHeader.biCompression=BI_RGB;
    StretchDIBits(dc,area.left,area.top,area.right-area.left,area.bottom-area.top,
                  0,0,View::canvasWidth,View::canvasHeight,v.bgra.data(),&dib,DIB_RGB_COLORS,SRCCOPY);
}
void printThumb(HDC dc,int x,int y,const nfh::b84::tga::Image& img) {
    // Diagnostic thumbnail, not the native painter or scene composition.
    if(!img.width||!img.height || img.rgba.size()!=std::size_t{img.width}*img.height*4) return;
    if (img.width>1024 || img.height>1024)return;
    using namespace nfh::b84::scene_render;
    std::vector<std::uint8_t> bgra(img.rgba.size(),25);
    const Extent extent{img.width,img.height};
    const Sprite sprite{extent,img.rgba.data(),img.rgba.size(),Alpha::straight};
    const Draw draw{0,Bucket::zero,{0,0}};
    if(compose({sprite},{draw},extent,{bgra.data(),bgra.size(),0,4*img.width},
               {0,0,img.width,img.height})!=Error::none)return;
    BITMAPINFO info{};
    info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth=img.width;
    info.bmiHeader.biHeight=-static_cast<LONG>(img.height);
    info.bmiHeader.biPlanes=1;
    info.bmiHeader.biBitCount=32;
    info.bmiHeader.biCompression=BI_RGB;
    const auto max=std::max<unsigned>(img.width,img.height);
    const auto w=std::max(1u,140u*img.width/max),h=std::max(1u,140u*img.height/max);
    StretchDIBits(dc,x,y,w,h,0,0,img.width,img.height,bgra.data(),&info,DIB_RGB_COLORS,SRCCOPY);
}
bool inPresentation(const View& v) noexcept {return v.screen && !v.diagnostics;}
void syncAudioMode(View& v) {
    using nfh::b84::audio::OutputMode;
    const auto page=v.ui.page==ui::Page::options?v.ui.returnPage:v.ui.page;
    auto mode=OutputMode::suspended;
    if(!v.audioEnabled)mode=OutputMode::muted;
    else if(page==ui::Page::selection)mode=OutputMode::running;
    else if(page==ui::Page::play && v.session->walkPacerEnabled())
        mode=v.session->sceneFrame()==0?OutputMode::awaitingFirstTick:OutputMode::running;
    v.audio.sync(v.music,mode);
}
void menuMusic(View& v) {
    using nfh::b84::audio::MusicTrack;
    v.audio.stop(); // also retire any paused jingle, including failed scene switches
    if(!inPresentation(v) || v.session->isPieDiagnostic()){
        v.music.stop();
    }else if(v.media && v.media->hasSoundArchive()){
        (void)v.music.start(MusicTrack::menu,v.media->soundSource().get(),1u,!v.audioEnabled);
    }else{
        (void)v.music.start(MusicTrack::menu,v.data,v.sound,1u,!v.audioEnabled);
    }
}
void suspend(HWND hwnd,View& v) {
    v.session->disableWalkPacer();
    KillTimer(hwnd,1);
    v.cameraTimer.reset();
    v.audio.sync(v.music,nfh::b84::audio::OutputMode::suspended);
}
bool run(HWND hwnd,View& v) {
    if(v.session->terminalReport() || !v.session->data().active())return false;
    if(!SetTimer(hwnd,1,16,nullptr)){
        v.notice=L"Could not start the world clock. Press Space to retry.";
        return false;
    }
    const auto now=GetTickCount();
    v.cameraTimer=now;
    v.session->enableWalkPacer(now);
    syncAudioMode(v);
    return true;
}
void openEpisode(HWND hwnd,View& v,std::string id) {
    using nfh::rebuild::OpenStage;
    const auto& levels=v.session->data().catalog().levels;
    const auto it=std::find_if(levels.begin(),levels.end(),[&](const auto& level){return level.name==id;});
    if(it==levels.end())return;
    suspend(hwnd,v);
    v.ui.selected=static_cast<std::size_t>(it-levels.begin());
    switch(v.session->openStage(id,v.ui.settings.committed().timeLimit)){
        case OpenStage::opened:
            v.ui.open();
            v.music.stop();
            bindLiveMedia(v);
            if(!v.scenePixels || !v.media || !v.media->hasHouseBackground()){
                v.diagnostics=true;
                if(!v.scenePixels)loadPreview(v);
                return;
            }
            if(inPresentation(v)){
                if(v.media->hasSoundArchive())v.notice.clear();
                (void)v.music.start(nfh::b84::audio::MusicTrack::normal,v.media->soundSource().get(),1u,true);
                run(hwnd,v);
            }
            return;
        case OpenStage::locked:v.notice=L"Episode is locked.";break;
        case OpenStage::not_in_catalog:v.notice=L"Episode is not in this catalog.";break;
        case OpenStage::invalid_resources:v.notice=L"Could not load scene: "+wide(v.session->data().lastError());break;
    }
    if(v.media && !v.media->boundTo(*v.session)){
        v.media.reset();v.scenePixels=false;v.thumb.reset();
    }
    v.ui.change(ui::Page::selection);
    menuMusic(v);
}
void transition(HWND hwnd,View& v,const ui::Target& target) {
    using ui::Command;
    using ui::Page;
    const auto& levels=v.session->data().catalog().levels;
    switch(target.command){
    case Command::pause:
        v.ui.pause(v.session->walkPacerEnabled());
        suspend(hwnd,v);
        break;
    case Command::resume:
        v.notice.clear();
        if(v.ui.resume())run(hwnd,v);
        break;
    case Command::quit:DestroyWindow(hwnd);return;
    case Command::stage:
        for(std::size_t i=0;i<levels.size();++i)if(levels[i].name==target.name)v.ui.selected=i;
        v.notice.clear();
        break;
    case Command::start:case Command::restart:
        (void)v.ui.requestOpen(target,v.session->data().catalog(),
            v.session->data().activeId(),v.session->sceneSerial());
        break;
    case Command::episodes:
        suspend(hwnd,v);
        v.notice.clear();
        v.ui.change(Page::selection);
        menuMusic(v);
        break;
    case Command::prev:case Command::next:case Command::item:
        v.ui.inventory(target,nfh::rebuild::diagnosticItems(*v.session));
        v.notice.clear();
        break;
    case Command::options:case Command::toggleMute:case Command::toggleTime:
    case Command::acceptOptions:case Command::cancelOptions:
        if(v.ui.optionsCommand(target.command)){
            v.audioEnabled=!v.ui.settings.committed().masterMute;
            syncAudioMode(v);
            v.notice.clear();
        }
        break;
    case Command::none:case Command::world:return;
    }
    InvalidateRect(hwnd,nullptr,FALSE);
}
void checkTerminal(HWND hwnd,View& v) {
    if(v.ui.page==ui::Page::play && v.session->terminalReport()){
        v.session->disableWalkPacer();
        KillTimer(hwnd,1);
        v.music.stop(); // Keep the separately queued one-shot outcome audio.
        v.ui.change(ui::Page::result);
        v.notice.clear();
    }
}
std::string narrow(const std::wstring& s) {
    if(s.empty() || s.size()>65535)return {};
    const int size=static_cast<int>(s.size());
    const int n=WideCharToMultiByte(CP_UTF8,0,s.data(),size,nullptr,0,nullptr,nullptr);
    if(n<=0)return {};
    std::string out(static_cast<std::size_t>(n),'\0');
    WideCharToMultiByte(CP_UTF8,0,s.data(),size,out.data(),n,nullptr,nullptr);
    return out;
}
ui::Snapshot snapshot(View& v) {
    return ui::snapshot(v.ui,*v.session,narrow(v.notice));
}
void label(HDC dc,const ui::Label& l) {
    const auto& b=l.bounds;
    RECT rect{b.x,b.y,b.x+b.w,b.y+b.h};
    const auto text=wide(l.text);
    SetTextColor(dc,RGB((l.rgb>>16)&255,(l.rgb>>8)&255,l.rgb&255));
    const auto align=l.align==ui::Label::wrap?DT_WORDBREAK|DT_LEFT:
        DT_SINGLELINE|DT_VCENTER|(l.align==ui::Label::center?DT_CENTER:l.align==ui::Label::right?DT_RIGHT:DT_LEFT);
    for(int size=l.size;size>=10;--size){
        const auto font=CreateFontW(-size,0,0,0,l.size>=17?FW_BOLD:FW_NORMAL,FALSE,FALSE,FALSE,
            DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,L"Segoe UI");
        if(!font)break;
        const auto old=SelectObject(dc,font);
        auto measured=rect;
        DrawTextW(dc,text.c_str(),-1,&measured,align|DT_NOPREFIX|DT_CALCRECT);
        const bool fit=(measured.right<=rect.right && measured.bottom<=rect.bottom)||size==10;
        if(fit)DrawTextW(dc,text.c_str(),-1,&rect,align|DT_NOPREFIX|DT_END_ELLIPSIS);
        SelectObject(dc,old);
        DeleteObject(font);
        if(fit)break;
    }
}
void paintScreen(HDC dc,RECT client,View& v){
    const auto area=ui::fit(client.right,client.bottom);
    if(area.right<=area.left||area.bottom<=area.top)return;
    const auto& frame=v.screen->render(v.ui,v.session->data().catalog(),snapshot(v),v.bgra);
    BITMAPINFO dib{};
    dib.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    dib.bmiHeader.biWidth=ui::width;dib.bmiHeader.biHeight=-ui::height;
    dib.bmiHeader.biPlanes=1;dib.bmiHeader.biBitCount=32;dib.bmiHeader.biCompression=BI_RGB;
    const auto buffer=CreateCompatibleDC(dc);
    if(!buffer)throw std::runtime_error("Cannot create GUI DC");
    void* bits=nullptr;
    const auto bitmap=CreateDIBSection(dc,&dib,DIB_RGB_COLORS,&bits,nullptr,0);
    if(!bitmap||!bits){
        if(bitmap)DeleteObject(bitmap);
        DeleteDC(buffer);
        throw std::runtime_error("Cannot create GUI back buffer");
    }
    const auto old=SelectObject(buffer,bitmap);
    std::memcpy(bits,frame.pixels.data(),frame.pixels.size());
    SetBkMode(buffer,TRANSPARENT);
    for(const auto& l:frame.labels)label(buffer,l);
    // Paint only the bars; clearing the whole client produces a black flash.
    const auto saved=SaveDC(dc);
    if(saved){
        ExcludeClipRect(dc,area.left,area.top,area.right,area.bottom);
        FillRect(dc,&client,static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
        RestoreDC(dc,saved);
    }
    const int outputWidth=area.right-area.left,outputHeight=area.bottom-area.top;
    if(outputWidth==ui::width && outputHeight==ui::height){
        BitBlt(dc,area.left,area.top,ui::width,ui::height,buffer,0,0,SRCCOPY);
    }else{
        SetStretchBltMode(dc,HALFTONE);
        SetBrushOrgEx(dc,0,0,nullptr);
        StretchBlt(dc,area.left,area.top,outputWidth,outputHeight,
                   buffer,0,0,ui::width,ui::height,SRCCOPY);
    }
    SelectObject(buffer,old);
    DeleteObject(bitmap);
    DeleteDC(buffer);
}
std::optional<ui::Point> screenPoint(HWND hwnd,LPARAM data){
    RECT rect{};
    GetClientRect(hwnd,&rect);
    return ui::fit(rect.right,rect.bottom).map(GET_X_LPARAM(data),GET_Y_LPARAM(data));
}
ui::Target underMouse(HWND hwnd,const View& v,LPARAM data){
    const auto p=screenPoint(hwnd,data);
    return p?v.screen->frame().hit(*p):ui::Target{};
}
void paint(HWND hwnd,View& v) {
    PAINTSTRUCT p{};
    HDC dc=BeginPaint(hwnd,&p);
    if(!dc) return;
    RECT rect{};
    GetClientRect(hwnd,&rect);
    if(inPresentation(v)){
        try {
            paintScreen(dc,rect,v);
            EndPaint(hwnd,&p);
            return;
        }catch(const std::exception& e){
            v.diagnostics=true;
            v.ui.mouse.clear();
            v.notice=L"Diagnostics only: "+wide(e.what());
            suspend(hwnd,v);
        }
    }
    FillRect(dc,&rect,static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
    SetTextColor(dc,RGB(227,235,229));
    SetBkMode(dc,TRANSPARENT);
    const auto old=SelectObject(dc,GetStockObject(DEFAULT_GUI_FONT));
    line(dc,20,16,L"Build 84 | developer host | F2: return to presentation");
    line(dc,20,40,L"Enter: open  Click: act/walk  Tab: item  Ctrl+arrows: pan  Home: follow  F8: actions  F6: step  F7: sound  Space: auto");
    line(dc,20,64,v.notice);
    int y=100;
    const auto& catalog=v.session->data().catalog();
    for(std::size_t i=0;i<catalog.levels.size();++i) {
        const auto& l=catalog.levels[i];
        line(dc,24,y,(i==v.ui.selected?L"> ":L"  ")+wide(l.name)+L"  ["+wide(l.set)+L"]");
        y+=20;
        if(y>=rect.bottom-20)break;
    }
    const auto* active=v.session->data().active();
    const auto* room=v.session->data().observedRoom();
    if(active && room && rect.right>420) {
        const int x=354;
        line(dc,x,100,L"Episode: "+wide(v.session->data().activeId())+L"   Rooms: "+std::to_wstring(active->layout.rooms.size()));
        auto inventory=wide(nfh::rebuild::diagnosticInventory(*v.session));
        if(!v.ui.selectedItem.empty() && v.session->heldItem(v.ui.selectedItem)>0)inventory+=L"  |  Selected: "+wide(v.ui.selectedItem);
        line(dc,x,124,L"Room: "+wide(room->name)+L"   |   "+inventory);
        if(v.session->actor() && v.session->actor()->actor() && v.session->actor()->room()==room->name){
            const auto pt=v.session->actor()->actor()->location.position;
            auto msg=L"Woody: ("+std::to_wstring(pt.x)+L", "+std::to_wstring(pt.y)+L")   "+wide(v.session->actor()->actor()->animation);
            if(auto dest=v.session->actor()->target())msg+=L"   target x="+std::to_wstring(dest->x);
            line(dc,x,148,msg);
        }
        if(v.scenePixels) {
            if(const auto* report=v.session->terminalReport()) {
                const auto& notice=report->notice;
                using Mode=nfh84::rules::Mode;
                const auto outcome=notice.won?L"Won":
                    notice.mode==Mode::caught?L"Caught":notice.mode==Mode::timeout?L"Time expired":L"Stopped";
                line(dc,x,172,std::wstring(outcome)+L" | progress "+std::to_wstring(notice.quota)+L"% | tricks "+
                    std::to_wstring(notice.distinctTricks));
            } else {
                auto info=L"Frame "+std::to_wstring(v.session->sceneFrame())+
                    L" | PCM cues decoded: "+std::to_wstring(v.decodedCues);
                if(const auto pie=v.session->pieNeighbor())
                    info+=L" | Pie diagnostic: "+std::to_wstring(pie->points)+L" pts ("+
                        std::to_wstring(pie->count)+L" tricks)";
                line(dc,x,172,info);
            }
            printLiveMedia(dc,liveArea(rect),v);
        } else {
        line(dc,x,172,L"Object and actor placements from level.xml:");
        if(v.thumb && rect.right>800) printThumb(dc,rect.right-165,104,*v.thumb);
        int row=196;
        for(const auto& p0: room->placements){
            if(row>=rect.bottom-20)break;
            std::wstring s=wide(p0.name)+L"  layer "+std::to_wstring(p0.layer);
            if(p0.position) s+=L"  ("+std::to_wstring(p0.position->x)+L","+std::to_wstring(p0.position->y)+L")";
            line(dc,x,row,s);
            row+=20;
        }
        }
    }
    if(old)SelectObject(dc,old);
    EndPaint(hwnd,&p);
}
void stepRoom(View& v,bool forward) {
    const auto* level=v.session->data().active();
    const auto* room=v.session->data().observedRoom();
    if(!level||!room||level->layout.rooms.empty()) return;
    const auto& rooms=level->layout.rooms;
    const auto idx=static_cast<std::size_t>(room-rooms.data());
    const auto next=forward?(idx+1)%rooms.size():(idx+rooms.size()-1)%rooms.size();
    if(v.session->inspectRoom(rooms[next].name)) {
        v.camera={};
        loadPreview(v);
        refreshLiveMedia(v,false);
    }
}
void showSceneMenu(HWND hwnd,View& v,POINT screen) {
    if(v.popupOpen)return;
    const auto actions=nfh::rebuild::diagnosticActions(*v.session);
    const auto menu=CreatePopupMenu();
    if(!menu)return;
    constexpr UINT first=1;
    AppendMenuW(menu,MF_STRING|MF_GRAYED,0,wide(nfh::rebuild::diagnosticInventory(*v.session)).c_str());
    AppendMenuW(menu,MF_SEPARATOR,0,nullptr);
    if(actions.empty())AppendMenuW(menu,MF_STRING|MF_GRAYED,0,L"No verified actions available here");
    for(std::size_t n=0;n<actions.size();++n)
        AppendMenuW(menu,MF_STRING,first+static_cast<UINT>(n),wide(actions[n].label).c_str());

    // TrackPopupMenu has its own message loop; do not move the observed room
    // or expire inventory while choices are on-screen. Dispatch still
    // revalidates the generated option against current world state.
    const bool running=v.session->walkPacerEnabled();
    if(running) {
        v.session->disableWalkPacer();
        KillTimer(hwnd,1);
        v.cameraTimer.reset();
        v.audio.sync(v.music,nfh::b84::audio::OutputMode::suspended);
    }
    v.popupOpen=true;
    const auto chosen=static_cast<UINT>(TrackPopupMenuEx(menu,TPM_RETURNCMD|TPM_NONOTIFY|TPM_RIGHTBUTTON,
        screen.x,screen.y,hwnd,nullptr));
    v.popupOpen=false;
    DestroyMenu(menu);
    if(!IsWindow(hwnd))return;
    if(chosen>=first && chosen-first<actions.size()){
        const auto& action=actions[chosen-first];
        v.notice=nfh::rebuild::dispatchDiagnosticAction(*v.session,action)
            ?L"Queued: "+wide(action.label)
            :L"Action is no longer available.";
    }
    if(running && !v.session->terminalReport())run(hwnd,v);
    InvalidateRect(hwnd,nullptr,FALSE);
}
POINT defaultMenuPosition(HWND hwnd){
    POINT screen{374,196};
    ClientToScreen(hwnd,&screen);
    return screen;
}
LRESULT CALLBACK WndProc(HWND hwnd,UINT message,WPARAM key,LPARAM data){
    if(message==WM_NCCREATE) {
        auto* create=reinterpret_cast<CREATESTRUCTW*>(data);
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(create->lpCreateParams));
        return TRUE;
    }
    if(message==WM_DESTROY){PostQuitMessage(0);return 0;}
    auto* v=reinterpret_cast<View*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    if(!v)return DefWindowProcW(hwnd,message,key,data);
    switch(message){
        case WM_DPICHANGED:
            v->ui.cancelInput();
            if(GetCapture()==hwnd)ReleaseCapture();
            placeClassicWindow(hwnd,reinterpret_cast<const RECT*>(data),LOWORD(key));
            InvalidateRect(hwnd,nullptr,FALSE);
            return 0;
        case WM_ACTIVATEAPP:
        case WM_SIZE:
            if((message==WM_ACTIVATEAPP && !key) || (message==WM_SIZE && key==SIZE_MINIMIZED)){
                v->ui.cancelInput();
                if(GetCapture()==hwnd)ReleaseCapture();
                if(!v->popupOpen && v->ui.page==ui::Page::play && v->session->walkPacerEnabled()){
                    if(inPresentation(*v))v->ui.pause(true);
                    suspend(hwnd,*v);
                }
            }
            if(message==WM_SIZE || !key)InvalidateRect(hwnd,nullptr,FALSE);
            return 0;
        case WM_ERASEBKGND:return 1;
        case WM_PAINT:paint(hwnd,*v);return 0;
        case WM_TIMER:
            if(key==1 && v->session->walkPacerEnabled() && !v->popupOpen) {
                const auto now=GetTickCount();
                const auto elapsed=v->cameraTimer?now-*v->cameraTimer:16u;
                v->cameraTimer=now;
                const auto before=v->session->sceneFrame();
                (void)v->session->pollWalk(now);
                if(before!=v->session->sceneFrame()){
                    refreshLiveMedia(*v,true,elapsed);
                    if(!v->scenePixels)loadPreview(*v);
                    InvalidateRect(hwnd,nullptr,FALSE);
                }else if(v->camera.advance(elapsed)){
                    refreshLiveMedia(*v,false);
                    InvalidateRect(hwnd,nullptr,FALSE);
                }
                // Poll actual hardware completion even between logic frames.
                // Never restart the background over a terminal result cue.
                if(!v->session->terminalReport())syncAudioMode(*v);
                checkTerminal(hwnd,*v);
            }
            return 0;
        case WM_MOUSEMOVE:
            if(inPresentation(*v) && !v->popupOpen) {
                const auto hit=underMouse(hwnd,*v,data);
                if(!(v->ui.mouse.hot==hit)){
                    v->ui.mouse.hot=hit;
                    TRACKMOUSEEVENT tracking{sizeof(TRACKMOUSEEVENT),TME_LEAVE,hwnd,0};
                    TrackMouseEvent(&tracking);
                    InvalidateRect(hwnd,nullptr,FALSE);
                }
            }
            return 0;
        case WM_CAPTURECHANGED:
            // ReleaseCapture sends this synchronously after a completed click.
            // Preserve that tile until the second press; cancel interrupted drags.
            if(v->ui.mouse.pressed.command==ui::Command::none)return 0;
            [[fallthrough]];
        case WM_MOUSELEAVE:
            if(inPresentation(*v)){
                v->ui.mouse.clear();
                InvalidateRect(hwnd,nullptr,FALSE);
            }
            return 0;
        case WM_CANCELMODE:
            v->ui.cancelInput();
            InvalidateRect(hwnd,nullptr,FALSE);
            return DefWindowProcW(hwnd,message,key,data);
        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK:
            if(inPresentation(*v) && !v->popupOpen){
                UpdateWindow(hwnd);
                if(!inPresentation(*v))return 0;
                SetCapture(hwnd);
                v->ui.mouse.press(underMouse(hwnd,*v,data),message==WM_LBUTTONDBLCLK);
                InvalidateRect(hwnd,nullptr,FALSE);
            }
            return 0;
        case WM_LBUTTONUP: {
            if(v->popupOpen)return 0;
            std::optional<ui::Point> local;
            if(inPresentation(*v)){
                UpdateWindow(hwnd);
                if(!inPresentation(*v)){if(GetCapture()==hwnd)ReleaseCapture();return 0;}
                const auto target=v->ui.mouse.release(underMouse(hwnd,*v,data));
                if(GetCapture()==hwnd)ReleaseCapture();
                if(target.command!=ui::Command::world){
                    transition(hwnd,*v,target);
                    return 0;
                }
                local=screenPoint(hwnd,data);
            } else {
                RECT client{};
                GetClientRect(hwnd,&client);
                local=liveArea(client).map(GET_X_LPARAM(data),GET_Y_LPARAM(data));
            }
            if(!local || !v->scenePixels || v->session->terminalReport())return 0;
            if(v->cameraFocus.pointer(1,0).consumesPointer){
                v->notice.clear();
                InvalidateRect(hwnd,nullptr,FALSE);
                return 0;
            }
            const auto* actor=v->session->actor();
            const auto* room=v->session->data().observedRoom();
            if(!actor || !actor->actor() || !room || actor->room()!=room->name)return 0;
            const auto worldLocal=v->camera.roomPoint({local->x,local->y},room->name);
            if(!v->media || !worldLocal)return 0;
            if(v->session->heldItem(v->ui.selectedItem)<=0)v->ui.selectedItem.clear();
            const auto sent=nfh::rebuild::dispatchDiagnosticPointer(*v->session,*v->media,*worldLocal,v->ui.selectedItem);
            using Outcome=nfh::rebuild::DiagnosticPointerResult;
            switch(sent.result){
            case Outcome::action:
                v->followWoody=true;
                v->camera.follow();
                v->notice=L"Queued: "+wide(sent.label);
                v->ui.selectedItem.clear();
                break;
            case Outcome::walk:
                v->followWoody=true;
                v->camera.follow();
                v->notice=L"Walking.";break;
            case Outcome::ambiguous:v->notice=L"Overlapping objects: use the named actions menu (F8).";break;
            case Outcome::no_action:case Outcome::unavailable:v->notice=L"No verified target here.";break;
            }
            InvalidateRect(hwnd,nullptr,FALSE);
            return 0;
        }
        case WM_CONTEXTMENU: {
            if(inPresentation(*v) && v->ui.page!=ui::Page::play)return 0;
            if(v->cameraFocus.pointer(2,0).consumesPointer){
                v->notice.clear();
                InvalidateRect(hwnd,nullptr,FALSE);
                return 0;
            }
            POINT screen{GET_X_LPARAM(data),GET_Y_LPARAM(data)};
            if(screen.x==-1 && screen.y==-1)screen=defaultMenuPosition(hwnd);
            showSceneMenu(hwnd,*v,screen);
            return 0;
        }
        case WM_KEYDOWN: {
            if(v->popupOpen)return 0;
            const auto& levels=v->session->data().catalog().levels;
            const bool fresh=(data & (LPARAM{1}<<30))==0;
            if(key==VK_F2 && fresh && v->screen && !v->session->isPieDiagnostic() && GetCapture()!=hwnd){
                if(!v->diagnostics && (v->ui.page==ui::Page::pause || v->ui.page==ui::Page::options))return 0;
                v->diagnostics=!v->diagnostics;
                v->ui.mouse.clear();
                InvalidateRect(hwnd,nullptr,FALSE);
                return 0;
            }
            if(inPresentation(*v)){
                using ui::Page;
                using ui::Command;
                const auto page=v->ui.page;
                if(page==Page::options){
                    if(fresh){
                        if(key==VK_ESCAPE)transition(hwnd,*v,{Command::cancelOptions});
                        else if(key==VK_RETURN)transition(hwnd,*v,{Command::acceptOptions});
                        else if(key=='M')transition(hwnd,*v,{Command::toggleMute});
                        else if(key=='T')transition(hwnd,*v,{Command::toggleTime});
                    }
                    return 0;
                }
                if(key=='O' && fresh && (page==Page::selection || page==Page::pause)){
                    transition(hwnd,*v,{Command::options});
                    return 0;
                }
                if(key==VK_ESCAPE){
                    if(fresh)transition(hwnd,*v,{page==Page::play?Command::pause:page==Page::pause?
                        Command::resume:page==Page::result?Command::episodes:Command::quit});
                    return 0;
                }
                if(page!=Page::play) {
                    if(key==VK_RETURN && fresh){
                        if(page==Page::selection && v->ui.selected<levels.size())
                            transition(hwnd,*v,{Command::start,levels[v->ui.selected].name});
                        else if(page!=Page::selection)
                            transition(hwnd,*v,{page==Page::pause?Command::resume:Command::episodes});
                    } else if((key=='R') && page!=Page::selection && fresh) {
                        transition(hwnd,*v,{Command::restart});
                    } else if(page==Page::selection && !levels.empty() &&
                              (key==VK_LEFT || key==VK_UP || key==VK_RIGHT || key==VK_DOWN)){
                        const auto dir=(key==VK_LEFT || key==VK_UP)?levels.size()-1:1;
                        v->ui.selected=(v->ui.selected+dir)%levels.size();
                        v->notice.clear();
                        InvalidateRect(hwnd,nullptr,FALSE);
                    }
                    return 0;
                }
                if(key==VK_RETURN || ((key==VK_UP || key==VK_DOWN || key==VK_LEFT || key==VK_RIGHT)
                        && !(GetKeyState(VK_CONTROL)&0x8000)))return 0;
            }
            if(key==VK_ESCAPE){DestroyWindow(hwnd);return 0;}
            if((GetKeyState(VK_CONTROL)&0x8000) &&
               (key==VK_LEFT || key==VK_RIGHT || key==VK_UP || key==VK_DOWN)) {
                (void)v->cameraFocus.select({},{},false);
                v->followWoody=false;
                v->camera.pan({key==VK_LEFT?-160:key==VK_RIGHT?160:0,key==VK_UP?-100:key==VK_DOWN?100:0});
                refreshLiveMedia(*v,false);
                InvalidateRect(hwnd,nullptr,FALSE);
                return 0;
            }
            if((key==VK_END || key=='1') && fresh && v->ui.page==ui::Page::play && !v->session->startupPending()){
                const auto records=v->session->drawRecords();
                const bool present=std::any_of(records.begin(),records.end(),[](const auto& record){
                    return record.name=="neighbor" && record.active;
                });
                (void)v->cameraFocus.toggleNeighbor(present?std::optional<std::uint32_t>{0x20}:std::nullopt);
                v->followWoody=false;
                refreshLiveMedia(*v,false);
                InvalidateRect(hwnd,nullptr,FALSE);
                return 0;
            }
            if((key==VK_HOME || key=='3') && fresh){
                (void)v->cameraFocus.center(render::FocusActor::woody);
                v->followWoody=true;
                v->camera.follow();
                refreshLiveMedia(*v,false);
                InvalidateRect(hwnd,nullptr,FALSE);
                return 0;
            }
            if(key==VK_TAB && !(data & (LPARAM{1}<<30))) {
                const auto items=nfh::rebuild::diagnosticItems(*v->session);
                const auto current=std::find(items.begin(),items.end(),v->ui.selectedItem);
                if(items.empty())v->ui.selectedItem.clear();
                else if(current==items.end())v->ui.selectedItem=items.front();
                else if(std::next(current)==items.end())v->ui.selectedItem.clear();
                else v->ui.selectedItem=*std::next(current);
                v->ui.reconcile(items,true);
            }
            if((key==VK_UP||key==VK_DOWN)&&!levels.empty())
                v->ui.selected=(v->ui.selected+(key==VK_UP?levels.size()-1:1))%levels.size();
            if(key==VK_LEFT||key==VK_RIGHT) stepRoom(*v,key==VK_RIGHT);
            if(key==VK_SPACE && fresh) {
                if(v->session->walkPacerEnabled()) {
                    suspend(hwnd,*v);
                    v->notice=L"Auto-step off.";
                } else if((v->ui.page==ui::Page::play || v->diagnostics) && run(hwnd,*v)) {
                    v->notice=L"Auto-step on (12 logic updates/s).";
                }
            }
            if(key==VK_F7 && !(data & (LPARAM{1}<<30))) {
                v->ui.settings.toggleMasterMute();
                v->audioEnabled=!v->ui.settings.committed().masterMute;
                syncAudioMode(*v);
                v->notice=v->audioEnabled?L"Sound enabled.":L"Sound muted.";
            }
            if(key==VK_F8 && !(data & (LPARAM{1}<<30))) {
                showSceneMenu(hwnd,*v,defaultMenuPosition(hwnd));
                return 0;
            }
            if(key=='A'||key=='D') {
                const bool queued=v->session->edgeWalk(key=='D');
                v->notice=queued?L"Walk queued. F6 advances one verified walk update.":L"No resolved actor/speed table in this room.";
            }
            if(key==VK_F6) {
                const auto before=v->session->sceneFrame();
                if(auto tick=v->session->advanceScene()){
                    if(tick->status==nfh::b84::motion::StepStatus::arrived)v->notice=L"Reached the projected target.";
                    if(tick->status==nfh::b84::motion::StepStatus::missing_speed)v->notice=L"Stopped: a required speed was not found.";
                }
                if(before!=v->session->sceneFrame()) {
                    refreshLiveMedia(*v,true);
                    if(!v->scenePixels)loadPreview(*v);
                }
            }
            if(key==VK_RETURN && fresh && !levels.empty())
                openEpisode(hwnd,*v,levels[v->ui.selected].name);
            checkTerminal(hwnd,*v);
            InvalidateRect(hwnd,nullptr,FALSE);
            return 0;
        }
        default: return DefWindowProcW(hwnd,message,key,data);
    }
}
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,LPWSTR,int show) {
    int argc=0;
    LPWSTR* argv=CommandLineToArgvW(GetCommandLineW(),&argc);
    if(!argv) return 2;
    makeDpiAware();
    View view;
    const bool pie=argc>1 && std::wstring_view(argv[1])==L"--pie-diagnostic";
    const int first=pie?2:1;
    view.data=argc>first?argv[first]:L"data";
    if(argc>first+1)view.graphics=argv[first+1];
    if(argc>first+2)view.sound=argv[first+2];
    if(argc>first+3 && *argv[first+3]!=L'\0')view.rebuiltProfile=argv[first+3];
    LocalFree(argv);
    if(argc>first+4 || (pie && view.rebuiltProfile)) {
        MessageBoxW(nullptr,L"Usage: NFH84DevHost.exe [data folder] [graphics archive] [sound archive] [separate rebuilt profile folder]\nOr: NFH84DevHost.exe --pie-diagnostic [data folder] [graphics archive] [sound archive]",
                    L"NFH84 developer host",MB_ICONERROR);
        return 2;
    }
    try {
        if(argc==1){
            std::error_code ec;
            if(!std::filesystem::is_regular_file(view.data/L"gamedata.bnd",ec)){
                auto chosen=chooseGameData();
                if(!chosen){
                    if(!CommDlgExtendedError())return 0;
                    MessageBoxW(nullptr,L"Could not open the data file chooser. Pass build\\data as the first argument.",
                                L"NFH84",MB_ICONERROR);
                    return 2;
                }
                view.data=std::move(*chosen);
            }
        }
        if(view.rebuiltProfile && !std::filesystem::is_directory(*view.rebuiltProfile)){
            MessageBoxW(nullptr,L"Use an existing, separate directory for the rebuilt profile.",
                        L"NFH84 developer host",MB_ICONERROR);
            return 2;
        }
        view.session=std::make_unique<RunSession>(view.data,true,view.rebuiltProfile);
    } catch (const std::exception& e) {
        const auto text=L"Could not load Build 84 data/gamedata.bnd. Pass the data directory as the first argument.\n\n"+wide(e.what());
        MessageBoxW(nullptr,text.c_str(),L"NFH84 developer host",MB_ICONERROR);
        return 2;
    }
    try { view.art=std::make_unique<nfh::rebuild::SceneAssets>(view.data,view.graphics); } catch(const std::exception&) {}
    if(view.art && !pie) {
        view.screen=std::make_unique<ui::Screen>(view.session->data().levelData(),*view.art);
        const auto& catalog=view.session->data().catalog();
        for(std::size_t i=0;i<catalog.levels.size();++i)
            if(ui::allowed(catalog,catalog.levels[i])){view.ui.selected=i;break;}
    }
    if(pie) {
        view.diagnostics=true;
        view.ui.open();
        if(view.session->openDiagnosticPie()!=nfh::rebuild::OpenStage::opened){
            MessageBoxW(nullptr,L"The verified Pie diagnostic resources did not bind.",
                        L"NFH84 developer host",MB_ICONERROR);
            return 2;
        }
        bindLiveMedia(view);
        if(!view.scenePixels)loadPreview(view);
        view.notice=L"Pie diagnostic: no campaign score or save. Space runs; F6 steps.";
    }
    WNDCLASSEXW cls{};
    cls.cbSize=sizeof(cls);
    cls.style=CS_HREDRAW|CS_VREDRAW|CS_DBLCLKS;
    cls.hInstance=instance;
    cls.lpszClassName=className;
    cls.lpfnWndProc=WndProc;
    cls.hCursor=LoadCursorW(nullptr,MAKEINTRESOURCEW(32512));
    if(!RegisterClassExW(&cls))return 3;
    HWND hwnd=CreateWindowExW(0,className,L"NFH84 | Rebuilt engine",classicWindowStyle,
                              0,0,ui::width,ui::height,nullptr,nullptr,instance,&view);
    if(!hwnd)return 4;
    placeClassicWindow(hwnd);
    ShowWindow(hwnd,show==SW_SHOWMAXIMIZED?SW_SHOWNORMAL:show);
    if(!pie)menuMusic(view);
    MSG message{};
    BOOL got=0;
    while((got=GetMessageW(&message,nullptr,0,0))>0){
        TranslateMessage(&message);
        DispatchMessageW(&message);
        // Consume an owned request only after the control callback unwinds.
        // Menu pages have no running world timer, so do not wait for WM_TIMER.
        if(view.ui.pendingOpen){
            if(!IsWindow(hwnd) || !inPresentation(view) || view.popupOpen || IsIconic(hwnd)){
                view.ui.cancelInput();
                continue;
            }
            if(GetCapture()==hwnd)ReleaseCapture();
            if(auto id=view.ui.takeOpen(view.session->data().catalog(),
                                        view.session->data().activeId(),view.session->sceneSerial())){
                openEpisode(hwnd,view,std::move(*id));
                InvalidateRect(hwnd,nullptr,FALSE);
            }
        }
    }
    return got<0?5:static_cast<int>(message.wParam);
}
