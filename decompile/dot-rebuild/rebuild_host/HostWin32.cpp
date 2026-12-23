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
#include "win32_cursor.hpp"
#include "win32_fonts.hpp"
#include "host_media.hpp"
#include "diagnostic_viewport.hpp"
#include "frame_cadence.hpp"
#include "display_options.hpp"
#include "settings_file.hpp"
#include "episode_ui.hpp"
#include "text_layout.hpp"
#include "episode_snapshot.hpp"
#include <cstring>
#include "world_pointer.hpp"
#include "../rebuild_scene_render/scene_render.hpp"
#include "../rebuild_scene_render/scene_camera.hpp"
#include "camera_input.hpp"
#include "../rebuild_audio/event_audio.hpp"
#include "../rebuild_audio/scene_output.hpp"
#include "world_music_bridge.hpp"
#include <algorithm>
#include <chrono>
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
bool placeClassicWindow(HWND hwnd,ui::Presentation mode,const RECT* suggested=nullptr,UINT dpi=0) noexcept {
    using QueryDpi=UINT (WINAPI*)(HWND);
    using AdjustDpi=BOOL (WINAPI*)(LPRECT,DWORD,BOOL,DWORD,UINT);
    MONITORINFO info{};
    info.cbSize=sizeof(info);
    const auto monitor=suggested?MonitorFromRect(suggested,MONITOR_DEFAULTTONEAREST)
                               :MonitorFromWindow(hwnd,MONITOR_DEFAULTTOPRIMARY);
    if(!GetMonitorInfoW(monitor,&info))return false;
    const auto& bounds=info.rcMonitor;
    if(mode==ui::Presentation::borderless)
        return SetWindowPos(hwnd,nullptr,bounds.left,bounds.top,bounds.right-bounds.left,
                            bounds.bottom-bounds.top,SWP_NOZORDER|SWP_NOACTIVATE)!=FALSE;
    if(!dpi)
        if(const auto getDpi=optionalUser32<QueryDpi>("GetDpiForWindow"))dpi=getDpi(hwnd);
    RECT border{};
    const auto adjust=optionalUser32<AdjustDpi>("AdjustWindowRectExForDpi");
    if(!(dpi && adjust && adjust(&border,classicWindowStyle,FALSE,0,dpi))){
        border={};
        if(!AdjustWindowRectEx(&border,classicWindowStyle,FALSE,0))return false;
    }
    const auto& work=info.rcWork;
    const int frameW=border.right-border.left,frameH=border.bottom-border.top;
    const auto client=ui::fit(work.right-work.left-frameW,work.bottom-work.top-frameH);
    if(client.right<=client.left || client.bottom<=client.top)return false;
    const LONG w=client.right-client.left+frameW,h=client.bottom-client.top+frameH;
    const LONG x=suggested?std::clamp(suggested->left,work.left,work.right-w)
        :ui::centeredFrameOrigin(bounds.left,bounds.right,w-frameW,border.left,work.left,work.right-w);
    const LONG y=suggested?std::clamp(suggested->top,work.top,work.bottom-h)
        :ui::centeredFrameOrigin(bounds.top,bounds.bottom,h-frameH,border.top,work.top,work.bottom-h);
    return SetWindowPos(hwnd,nullptr,x,y,w,h,SWP_NOZORDER|SWP_NOACTIVATE)!=FALSE;
}

using WaveVoice=nfh::b84::audio::WaveVoice;
using PcmOutput=nfh::b84::audio::SceneOutput<WaveVoice>;
// The logical canvas does not vary with DPI or window size. Keep its GDI
// surface across paints instead of creating a bitmap and DC on every pan.
class PresentationBuffer {
    HDC dc_{};
    HBITMAP image_{};
    HGDIOBJ original_{};
    void* bits_{};
    static constexpr std::size_t surfaceBytes=static_cast<std::size_t>(ui::width)*ui::height*4u;
public:
    PresentationBuffer()=default;
    PresentationBuffer(const PresentationBuffer&)=delete;
    PresentationBuffer& operator=(const PresentationBuffer&)=delete;
    ~PresentationBuffer(){
        if(original_ && original_!=HGDI_ERROR)SelectObject(dc_,original_);
        if(image_)DeleteObject(image_);
        if(dc_)DeleteDC(dc_);
    }
    HDC copyFrom(HDC destination,const std::vector<std::uint8_t>& pixels){
        if(!dc_){
            BITMAPINFO dib{};
            dib.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
            dib.bmiHeader.biWidth=ui::width;dib.bmiHeader.biHeight=-ui::height;
            dib.bmiHeader.biPlanes=1;dib.bmiHeader.biBitCount=32;dib.bmiHeader.biCompression=BI_RGB;
            dc_=CreateCompatibleDC(destination);
            if(dc_)image_=CreateDIBSection(destination,&dib,DIB_RGB_COLORS,&bits_,nullptr,0);
            if(image_ && bits_)original_=SelectObject(dc_,image_);
        }
        if(!original_ || original_==HGDI_ERROR)throw std::runtime_error("Cannot create GUI back buffer");
        if(pixels.size()>surfaceBytes)throw std::runtime_error("GUI buffer is larger than the back buffer");
        GdiFlush(); // Complete pending label/blit work before changing DIB bits.
        std::memcpy(bits_,pixels.data(),pixels.size());
        return dc_;
    }
    void copyTo(std::vector<std::uint8_t>& pixels)const{
        if(!bits_ || pixels.size()>surfaceBytes)throw std::runtime_error("GUI buffer is larger than the back buffer");
        GdiFlush();
        std::memcpy(pixels.data(),bits_,pixels.size());
    }
};
struct View {
    PresentationBuffer presentation;
    std::optional<ui::Page> paintedPage;
    std::unique_ptr<RunSession> session;
    std::unique_ptr<nfh::rebuild::SceneAssets> art;
    nfh::rebuild::cursor::Win32Set cursors;
    nfh::rebuild::font::Win32Set fonts;
    std::optional<nfh::b84::tga::Image> thumb;
    std::unique_ptr<ui::Screen> screen;
    ui::State ui;
    nfh::rebuild::LeftWorldReleaseGate leftWorldRelease;
    ui::Presentation display=ui::Presentation::windowed;
    bool diagnostics=false;
    std::wstring notice;
    std::wstring problem; // The only notice a menu page shows to the player.
    std::optional<nfh::b84::rebuild::Catalog> progress;
    std::filesystem::path data, graphics, sound;
    std::optional<std::filesystem::path> rebuiltProfile;
    std::unique_ptr<nfh::rebuild::HostMedia> media;
    static constexpr int canvasWidth=ui::width, canvasHeight=ui::worldHeight;
    std::vector<std::uint8_t> bgra;
    bool scenePixels=false;
    std::size_t decodedCues=0;
    nfh::b84::audio::WorldMusic worldMusic;
    bool popupOpen=false;
    render::SceneCamera camera;
    render::CameraFocusPolicy cameraFocus;
    nfh::rebuild::PortraitCamera portraitCamera;
    nfh::b84::audio::EventAudio audioEvents;
    nfh::b84::audio::BackgroundMusic music;
    std::optional<nfh::rebuild::GraphicsCadence> graphicsCadence;
    std::optional<nfh::rebuild::GraphicsCadence> uiCadence;
    std::uint32_t theaterStart{};
    bool playbackSynced=false;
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
void drainSceneEvents(View& v) {
    // Includes the first-frame jingle while world updates are still gated.
    v.audio.retire();
    for(const auto& hit:v.audioEvents.drain(v.session->sceneSerial(),v.session->soundRequests(),
                 v.session->data().levelData(),v.media->soundSource().get(),true)){
        if(!hit.pcm)continue;
        if(v.decodedCues<std::numeric_limits<std::size_t>::max())++v.decodedCues;
        if(!v.audio.play(hit))v.notice=L"Could not play a sound (device unavailable or voice limit).";
    }
}
// World +0x88 skips actor work, not the music poll (43b2dc -> 43b399).
// The first request loads paused. Only SceneOutput may release it.
void advanceWorldMusic(View& v) {
    if(!v.media || !v.media->boundTo(*v.session))return;
    if(const auto msg=nfh::rebuild::worldMusicTick(v.worldMusic,*v.session))
        (void)v.music.request(*msg,v.media->soundSource().get(),1u);
}
void refreshLiveMedia(View& v,bool advance,std::uint32_t elapsedMs=1000u/12u,bool cameraOnly=false) {
    v.scenePixels=false;
    if(!v.media || !v.media->boundTo(*v.session))return;
    if(advance)drainSceneEvents(v);
    if(advance && v.screen && !v.diagnostics && v.ui.page==ui::Page::play)advanceWorldMusic(v);
    const auto* room=v.session->data().observedRoom();
    const auto* stage=v.session->data().active();
    if(!v.media->hasGraphicsArchive() || !room || !stage)return;
    if(!v.camera.bindScene({View::canvasWidth,View::canvasHeight},stage->layout,*room))return;
    if(advance) {
        // Only a new world step may emit intro/retained focus. Drawing and
        // rebinding the click room never track an actor implicitly.
        const bool caught=v.session->caughtPresentationActive();
        v.cameraFocus.setAutoscroll(v.ui.settings.committed().trickCamera);
        v.cameraFocus.afterLogic(v.session->sceneFrame(),v.session->introFocusFrame(),
            caught && v.session->actor() && v.session->actor()->actor(),v.session->reactionPreludes(),[&](render::FocusActor actor) {
                (void)render::focusFromRecords(v.camera,actor,stage->layout,v.session->drawRecords());
            });
        v.camera.advance(elapsedMs);
    }
    if(!cameraOnly || !v.playbackSynced){
        const auto ready=v.media->synchronize(render::Alpha::straight);
        v.playbackSynced=ready && bool(*ready);
        if(!v.playbackSynced)return;
    }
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
        if(!v.audio.play(cue.pcm))
            v.notice=L"Diagnostic PCM cue could not start (device unavailable or voice limit).";
    }
}
void bindLiveMedia(View& v) {
    v.problem.clear();
    v.audio.stop();
    v.media.reset();
    v.playbackSynced=false;
    v.bgra.clear();
    v.scenePixels=false;
    v.decodedCues=0;
    v.camera={};
    v.cameraFocus=render::CameraFocusPolicy{};
    v.portraitCamera={};
    v.graphicsCadence.reset();
    v.audioEvents.reset();
    v.ui.selectedItem.clear();
    std::string issue;
    v.media=nfh::rebuild::HostMedia::bind(*v.session,v.data,v.graphics,v.sound,&issue);
    if(!v.media) {
        v.notice=L"Scene inspection only. Live compositor unavailable: "+wide(issue);
        return;
    }
    v.notice=L"Graphics and sound bound. F7 toggles sound.";
    if(const auto* mod=v.session->modCast())for(const auto& note:mod->notes)v.notice+=L"\n"+wide(note);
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
void applyAudioLevels(View& v) {
    const auto options=v.ui.settings.preview(); // Modal edits preview until OK or Cancel.
    // Build 84 passes zero gain for each checked mute, not a pause.
    v.audio.setLevels(v.music,options.masterMute?0:options.masterVolume,options.musicVolume,options.musicMute);
}
void syncAudioMode(View& v) {
    applyAudioLevels(v);
    using nfh::b84::audio::OutputMode;
    const auto page=v.ui.page==ui::Page::options?v.ui.returnPage:v.ui.page;
    auto mode=OutputMode::suspended;
    if(page==ui::Page::selection || page==ui::Page::title ||
            page==ui::Page::credits || page==ui::Page::splash)mode=OutputMode::running;
    else if(page==ui::Page::play && v.session->walkPacerEnabled())
        mode=v.session->sceneFrame()==0?OutputMode::awaitingFirstTick:OutputMode::running;
    v.audio.sync(v.music,mode);
}
void menuMusic(View& v) {
    applyAudioLevels(v);
    using nfh::b84::audio::MusicTrack;
    v.audio.stop(); // also retire any paused jingle, including failed scene switches
    if(!inPresentation(v) || v.session->isPieDiagnostic()){
        v.music.stop();
    }else if(v.media && v.media->hasSoundArchive()){
        (void)v.music.start(MusicTrack::title,v.media->soundSource().get(),1u,false);
    }else{
        (void)v.music.start(MusicTrack::title,v.data,v.sound,1u,false);
    }
}
std::uint32_t presentationClockMs() noexcept {
    // Unlike the coarse Windows GetTickCount input, the monotonic host clock
    // can observe the native 8 ms graphics budget and 83 ms logic deadline
    // without first quantizing them to the window timer period.
    using namespace std::chrono;
    static const auto epoch=steady_clock::now();
    return static_cast<std::uint32_t>(duration_cast<milliseconds>(steady_clock::now()-epoch).count());
}
void suspend(HWND,View& v) {
    v.session->disableWalkPacer();
    v.camera.clearInput();
    v.graphicsCadence.reset();
    v.audio.sync(v.music,nfh::b84::audio::OutputMode::suspended);
}
bool run(HWND,View& v) {
    if(v.session->resultReady() || !v.session->data().active())return false;
    const auto now=presentationClockMs();
    v.graphicsCadence.emplace(now);
    v.session->enableWalkPacer(now);
    syncAudioMode(v);
    return true;
}
void disarmEpisodeGate(HWND,View& v) {
    v.uiCadence.reset();
    (void)v.session->acknowledgeEpisodeIntro(v.session->sceneSerial());
    v.ui.change(ui::Page::play);
}
void stepEpisodeIntro(HWND hwnd,View& v,bool skip) {
    if(!inPresentation(v) || !v.ui.introducing() || !v.session->episodeIntroPending())return;
    auto& clock=v.ui.intro;
    const auto serial=v.session->sceneSerial();
    if(clock.serial!=serial)return;
    const auto now=presentationClockMs();
    if(v.ui.page==ui::Page::loading){
        if(!clock.readyToPresent(now))return;
        // E:43b238. Do not call refreshLiveMedia(advance=true): only the
        // pre-ready world clock and exact jingle are due, not camera/jobs.
        if(v.session->pollEpisodeIntro(serial,now)){
            if(v.media)drainSceneEvents(v);
            advanceWorldMusic(v);
        }
        clock.present(presentationClockMs());
        v.ui.change(ui::Page::episodeIntro);
    }else{
        if(v.session->pollEpisodeIntro(serial,now))advanceWorldMusic(v);
        if(clock.acknowledge(serial,now,skip)){
            disarmEpisodeGate(hwnd,v);
            run(hwnd,v); // new time origin, no catch-up on the first enabled tick
        }
    }
    InvalidateRect(hwnd,nullptr,FALSE);
}
void showLoader(HWND hwnd,View& v){
    v.ui.change(ui::Page::loading);
    InvalidateRect(hwnd,nullptr,FALSE);
    UpdateWindow(hwnd); // a real paint before synchronous archive work
}
void openEpisode(HWND hwnd,View& v,std::string id) {
    using nfh::rebuild::OpenStage;
    const auto& levels=v.session->data().catalog().levels;
    const auto it=std::find_if(levels.begin(),levels.end(),[&](const auto& level){return level.name==id;});
    if(it==levels.end())return;
    suspend(hwnd,v);
    v.ui.selected=static_cast<std::size_t>(it-levels.begin());
    const bool present=inPresentation(v) && v.screen->prepareEpisodeIntro(id);
    v.ui.intro={};
    if(present)showLoader(hwnd,v);
    const auto gate=present && inPresentation(v)?RunSession::IntroGate::waitForPresentation:
                                                    RunSession::IntroGate::immediate;
    switch(v.session->openStage(id,v.ui.settings.committed().timeLimit,gate)){
        case OpenStage::opened:
            v.session->seedPresentation(GetTickCount());
            v.ui.open();
            v.music.stop();
            if(v.session->episodeIntroPending()){
                v.ui.intro.phase=ui::IntroClock::Phase::loading;
                showLoader(hwnd,v);
            }
            bindLiveMedia(v);
            if(!v.scenePixels || !v.media || !v.media->hasHouseBackground()){
                if(v.session->episodeIntroPending())disarmEpisodeGate(hwnd,v);
                v.diagnostics=true;
                if(!v.scenePixels)loadPreview(v);
                return;
            }
            if(inPresentation(v)){
                if(v.media->hasSoundArchive())v.notice.clear();
                v.worldMusic={}; // first World tick requests a paused bed
                if(v.session->episodeIntroPending()){
                    v.ui.intro.loaded(v.session->sceneSerial(),presentationClockMs());
                    showLoader(hwnd,v);
                    if(!inPresentation(v))return;
                    v.uiCadence.emplace(presentationClockMs());
                    return;
                }
                run(hwnd,v);
            }
            return;
        case OpenStage::locked:v.problem=L"Episode is locked.";break;
        case OpenStage::not_in_catalog:v.problem=L"Episode is not in this catalog.";break;
        case OpenStage::invalid_resources:v.problem=L"Could not load scene: "+wide(v.session->data().lastError());break;
    }
    v.notice=v.problem;
    if(v.media && !v.media->boundTo(*v.session)){
        v.media.reset();v.scenePixels=false;v.thumb.reset();
    }
    v.ui.change(ui::Page::selection);
    menuMusic(v);
}
void startTheater(HWND,View& v,ui::Page page){
    v.ui.change(page);
    v.theaterStart=presentationClockMs();
    v.uiCadence.emplace(v.theaterStart);
}
void transition(HWND hwnd,View& v,const ui::Target& input) {
    using ui::Command;
    using ui::Page;
    const auto& levels=v.session->data().catalog().levels;
    const auto target=v.ui.gate(input,v.session->data().activeId(),v.session->sceneSerial());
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
    case Command::credits:case Command::episodes:case Command::home: {
        const auto old=v.ui.page;
        if(!v.ui.navigate(target.command))break;
        if(old==Page::credits || old==Page::splash)v.uiCadence.reset();
        if(v.ui.page==Page::credits)startTheater(hwnd,v,Page::credits);
        v.notice.clear();
        if(old==Page::pause || old==Page::result){
            suspend(hwnd,v);
            menuMusic(v);
        }
        break;
    }
    case Command::neighborPortrait:
        if(v.ui.page==Page::play)
            (void)v.portraitCamera.release(v.camera,*v.session,GetTickCount(),GetDoubleClickTime());
        break;
    case Command::prev:case Command::next:case Command::item:
        if(target.command==Command::item && v.session->directItem(target.name)){
            (void)v.session->useItem(target.name);
            v.ui.selectedItem.clear();
            v.notice.clear();
            break;
        }
        v.ui.inventory(target,nfh::rebuild::diagnosticItems(*v.session));
        v.notice.clear();
        break;
    case Command::options:case Command::toggleMute:case Command::toggleMusicMute:case Command::toggleTime:
    case Command::toggleColoredCursors:case Command::toggleTrickCamera:case Command::acceptOptions:case Command::cancelOptions:
        if(v.ui.optionsCommand(target.command)){
            syncAudioMode(v);
            v.notice.clear();
            if(target.command==Command::acceptOptions && v.rebuiltProfile){
                try {ui::SettingsFile::save(*v.rebuiltProfile,v.ui.settings.committed());}
                catch(const std::exception& e){v.notice=v.problem=L"Settings applied for this session only. "+wide(e.what());}
            }
        }
        break;
    case Command::confirmYes:case Command::confirmNo:
    case Command::none:case Command::world:
    case Command::masterVolume:case Command::musicVolume:break;
    }
    InvalidateRect(hwnd,nullptr,FALSE);
}
void checkTerminal(HWND hwnd,View& v) {
    (void)hwnd;
    if(v.ui.page==ui::Page::play && v.session->terminalReport()){
        if(v.music.state()!=nfh::b84::audio::MusicState::stopped)v.music.stop(); // Keep the queued outcome audio.
        if(!v.session->resultReady())return;
        v.session->disableWalkPacer();
        v.graphicsCadence.reset();
        v.ui.change(ui::Page::result);
        v.notice.clear();
    }
}
bool gameplayClockRunning(HWND hwnd,const View& v) noexcept {
    return IsWindow(hwnd) && !IsIconic(hwnd) && !v.popupOpen &&
        v.graphicsCadence.has_value() && v.session->walkPacerEnabled();
}
// A graphics-only wake may move the camera, but never advances a sprite,
// consumes a World event, or increments the gameplay clock.
void pumpGameplay(HWND hwnd,View& v) {
    if(!gameplayClockRunning(hwnd,v))return;
    const auto now=presentationClockMs();
    const auto elapsed=v.graphicsCadence->poll(now);
    if(elapsed && inPresentation(v) && v.ui.page==ui::Page::play &&
       v.ui.inventoryHint.poll(now))InvalidateRect(hwnd,nullptr,FALSE);
    const auto before=v.session->sceneFrame();
    (void)v.session->pollWalk(now);
    if(before!=v.session->sceneFrame()){
        refreshLiveMedia(v,true,elapsed);
        if(!v.scenePixels)loadPreview(v);
        InvalidateRect(hwnd,nullptr,FALSE);
    }else if(elapsed!=0 && v.camera.advance(elapsed)){
        refreshLiveMedia(v,false,0,true);
        InvalidateRect(hwnd,nullptr,FALSE);
    }
    // A finished hardware jingle must not keep the backing track paused.
    if(!v.session->terminalReport())syncAudioMode(v);
    checkTerminal(hwnd,v);
}
// Presentation uses wall time independently from world/sprite logic and
// from WM_TIMER coalescing. A late frame samples the current menu pose.
bool uiClockRunning(HWND hwnd,const View& v) noexcept {
    return v.uiCadence && IsWindow(hwnd) && !IsIconic(hwnd) && inPresentation(v) &&
        (v.ui.page==ui::Page::credits || v.ui.page==ui::Page::splash ||
         (v.ui.introducing() && GetActiveWindow()==hwnd));
}
void pumpUiAnimation(HWND hwnd,View& v){
    if(!uiClockRunning(hwnd,v))return;
    const auto now=presentationClockMs();
    if(!v.uiCadence->poll(now))return;
    if(v.ui.introducing()){
        stepEpisodeIntro(hwnd,v,false);
    }else{
        v.ui.menuMs=now-v.theaterStart;
        if(v.ui.page==ui::Page::splash && v.ui.menuMs>=4500){
            v.ui.menuMs=4500;
            v.uiCadence.reset();
        }
        InvalidateRect(hwnd,nullptr,FALSE);
    }
}
class GameplayWait {
    HANDLE timer_=nullptr;
public:
    GameplayWait() noexcept {
        using Create=HANDLE (WINAPI*)(LPSECURITY_ATTRIBUTES,LPCWSTR,DWORD,DWORD);
        const auto kernel=GetModuleHandleW(L"kernel32.dll");
        const auto address=kernel?GetProcAddress(kernel,"CreateWaitableTimerExW"):nullptr;
        Create create{};
        static_assert(sizeof(create)==sizeof(address));
        std::memcpy(&create,&address,sizeof(create));
        if(create)timer_=create(nullptr,nullptr,0x2u,TIMER_MODIFY_STATE|SYNCHRONIZE);
    }
    ~GameplayWait(){if(timer_)CloseHandle(timer_);}
    GameplayWait(const GameplayWait&)=delete;
    GameplayWait& operator=(const GameplayWait&)=delete;
    bool wait(DWORD delay) const noexcept {
        if(timer_ && delay!=0 && delay!=INFINITE){
            LARGE_INTEGER due{};
            due.QuadPart=-static_cast<LONGLONG>(delay)*10000;
            if(SetWaitableTimer(timer_,&due,0,nullptr,nullptr,FALSE))
                return MsgWaitForMultipleObjectsEx(1,&timer_,INFINITE,QS_ALLINPUT,MWMO_INPUTAVAILABLE)!=WAIT_FAILED;
        }
        return MsgWaitForMultipleObjectsEx(0,nullptr,delay,QS_ALLINPUT,MWMO_INPUTAVAILABLE)!=WAIT_FAILED;
    }
};
std::string narrow(const std::wstring& s) {
    if(s.empty() || s.size()>65535)return {};
    const int size=static_cast<int>(s.size());
    const int n=WideCharToMultiByte(CP_UTF8,0,s.data(),size,nullptr,0,nullptr,nullptr);
    if(n<=0)return {};
    std::string out(static_cast<std::size_t>(n),'\0');
    WideCharToMultiByte(CP_UTF8,0,s.data(),size,out.data(),n,nullptr,nullptr);
    return out;
}
// Text blocks of the authored dialogs, stacked as in GFXEngine 1002d0f0.
// Returns the block height; the box only aligns it, it does not clip it.
// Without the authored face the substitute may be wider: then, and only
// then, reduce the size until the block fits.
int textBlock(HDC dc,const ui::Label& l,BYTE charset,bool paint) {
    const auto text=wide(l.text),family=wide(l.family);
    const auto& b=l.bounds;
    for(int size=l.size;;--size){
        const auto font=CreateFontW(-size,0,0,0,l.bold?FW_BOLD:FW_NORMAL,l.italic,FALSE,FALSE,
            charset,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,family.c_str());
        if(!font)return 0;
        const auto old=SelectObject(dc,font);
        if(!old || old==HGDI_ERROR){DeleteObject(font);return 0;}
        wchar_t face[LF_FACESIZE]{};
        GetTextFaceW(dc,LF_FACESIZE,face);
        const auto extent=[&](std::wstring_view s){
            SIZE out{};
            GetTextExtentPoint32W(dc,s.empty()?L" ":s.data(),s.empty()?1:static_cast<int>(s.size()),&out);
            return nfh::rebuild::text::Size{s.empty()?0:static_cast<int>(out.cx),static_cast<int>(out.cy)};
        };
        const auto block=nfh::rebuild::text::layout(text,b.w,l.flow==ui::Label::Flow::wrap,extent);
        const bool fit=size<=10 || CompareStringOrdinal(face,-1,family.c_str(),-1,TRUE)==CSTR_EQUAL ||
            (block.w<=b.w && (block.lines.size()==1 || block.h<=b.h || !paint));
        if(fit && paint){
            using A=ui::Label;
            const auto a=l.align;
            const bool right=a==A::right||a==A::topRight||a==A::bottomRight;
            const bool center=a==A::center||a==A::topCenter||a==A::bottomCenter;
            const bool top=a==A::topLeft||a==A::topCenter||a==A::topRight;
            const bool bottom=a==A::bottomLeft||a==A::bottomCenter||a==A::bottomRight;
            const int y=b.y+(top?0:bottom?b.h-block.h:(b.h-block.h)/2);
            SetTextColor(dc,RGB((l.rgb>>16)&255,(l.rgb>>8)&255,l.rgb&255));
            for(const auto& row:block.lines)if(!row.text.empty())
                TextOutW(dc,b.x+(right?b.w-row.w:center?(b.w-row.w)/2:0),y+row.y,
                         row.text.c_str(),static_cast<int>(row.text.size()));
        }
        SelectObject(dc,old);
        DeleteObject(font);
        if(fit)return block.h;
    }
}
void label(HDC dc,const ui::Label& l,const nfh::rebuild::font::Win32Set& fonts) {
    if(l.flow!=ui::Label::Flow::none){(void)textBlock(dc,l,fonts.charset(),true);return;}
    const auto& b=l.bounds;
    RECT rect{b.x,b.y,b.x+b.w,b.y+b.h};
    const auto text=wide(l.text);
    SetTextColor(dc,RGB((l.rgb>>16)&255,(l.rgb>>8)&255,l.rgb&255));
    const auto align=l.align==ui::Label::wrapCenter?DT_WORDBREAK|DT_CENTER:
        l.align==ui::Label::wrap?DT_WORDBREAK|DT_LEFT:
        l.align==ui::Label::bottomLeft?DT_SINGLELINE|DT_BOTTOM|DT_LEFT:
        l.align==ui::Label::bottomRight?DT_SINGLELINE|DT_BOTTOM|DT_RIGHT:
        l.align==ui::Label::topLeft?DT_SINGLELINE|DT_TOP|DT_LEFT:
        l.align==ui::Label::topRight?DT_SINGLELINE|DT_TOP|DT_RIGHT:
        l.align==ui::Label::topCenter?DT_SINGLELINE|DT_TOP|DT_CENTER:
        DT_SINGLELINE|DT_VCENTER|(l.align==ui::Label::center?DT_CENTER:l.align==ui::Label::right?DT_RIGHT:DT_LEFT);
    const auto family=l.family.empty()?std::wstring{L"Segoe UI"}:wide(l.family);
    const bool bold=l.family.empty()?l.size>=17:l.bold;
    const BYTE charset=l.family.empty()?static_cast<BYTE>(DEFAULT_CHARSET):fonts.charset();
    if(l.fitCell && !text.empty()){
        // Measure the selected face (including fallback) at the same size
        // used to paint it. A negative em-height and DT_END_ELLIPSIS can
        // clip the 17px option row even when DT_CALCRECT appears to fit.
        const auto count=static_cast<int>(text.size());
        for(const auto* face:{family.c_str(),L"Segoe UI"}){
            for(int cell=std::min(l.size,b.h-2);cell>=10;--cell){
                const auto f=CreateFontW(cell,0,0,0,bold?FW_BOLD:FW_NORMAL,l.italic,FALSE,FALSE,
                    charset,OUT_TT_ONLY_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,face);
                if(!f)break;
                const auto previous=SelectObject(dc,f);
                if(!previous || previous==HGDI_ERROR){DeleteObject(f);break;}
                TEXTMETRICW tm{};
                SIZE extent{};
                ABC first{},last{};
                const bool measured=GetTextMetricsW(dc,&tm) &&
                    GetTextExtentPoint32W(dc,text.c_str(),count,&extent);
                GetCharABCWidthsW(dc,text.front(),text.front(),&first);
                GetCharABCWidthsW(dc,text.back(),text.back(),&last);
                const auto at=measured?l.cellOrigin(extent.cx,std::max(tm.tmHeight,extent.cy),
                    std::max(0,-first.abcA),std::max(0,-last.abcC)):std::nullopt;
                if(at){
                    // The upper-right corner of the original TV has bright
                    // glare; a one-pixel dark edge keeps green strokes legible.
                    if(l.rgb){
                        const auto color=SetTextColor(dc,RGB(12,21,8));
                        for(const auto d:{ui::Point{-1,0},ui::Point{1,0},ui::Point{0,-1},ui::Point{0,1}})
                            ExtTextOutW(dc,at->x+d.x,at->y+d.y,ETO_CLIPPED,&rect,text.c_str(),count,nullptr);
                        SetTextColor(dc,color);
                    }
                    ExtTextOutW(dc,at->x,at->y,ETO_CLIPPED,&rect,text.c_str(),count,nullptr);
                }
                SelectObject(dc,previous);
                DeleteObject(f);
                if(at)return;
            }
        }
        // An oversized custom translation still goes through the host's
        // general fallback; never silently drop a control caption.
    }
    for(int size=l.size;size>=10;--size){
        const auto font=CreateFontW(-size,0,0,0,bold?FW_BOLD:FW_NORMAL,l.italic,FALSE,FALSE,
            charset,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,family.c_str());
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
int worldSpeechGlyphs(HDC dc,const ui::Label& l,BYTE charset,bool measure) {
    // Use the same authored face/size and flags on both passes. Do not
    // shrink or ellipsize a localized line the way button captions do.
    const auto face=wide(l.family), text=wide(l.text);
    const auto font=CreateFontW(-l.size,0,0,0,l.bold?FW_BOLD:FW_NORMAL,l.italic,FALSE,FALSE,
        charset,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,face.c_str());
    if(!font)return 0;
    const auto old=SelectObject(dc,font);
    if(!old || old==HGDI_ERROR){DeleteObject(font);return 0;}
    RECT box{l.bounds.x,l.bounds.y,l.bounds.x+l.bounds.w,l.bounds.y+l.bounds.h};
    const auto saved=measure?0:SaveDC(dc);
    int h=0;
    if(measure || saved) {
        if(!measure){
            IntersectClipRect(dc,0,0,ui::width,l.hudBubble?ui::height:ui::worldHeight);
            SetBkMode(dc,TRANSPARENT);
            SetTextColor(dc,RGB(0,0,0));
        }
        h=DrawTextW(dc,text.c_str(),-1,&box,DT_CENTER|DT_WORDBREAK|DT_NOPREFIX|
                   (measure?DT_CALCRECT:0));
        if(saved)RestoreDC(dc,saved);
    }
    SelectObject(dc,old);
    DeleteObject(font);
    return h;
}
nfh::rebuild::DiagnosticViewport presentationArea(RECT client,const View& v) noexcept {
    return ui::fit(client.right,client.bottom,v.display==ui::Presentation::borderless);
}
void paintScreen(HWND hwnd,HDC dc,RECT client,View& v){
    const auto area=presentationArea(client,v);
    if(area.right<=area.left||area.bottom<=area.top)return;
    auto model=ui::snapshot(v.ui,*v.session,narrow(v.problem));
    if(!v.progress || v.ui.page!=v.paintedPage) {
        try {v.progress=v.session->progressCatalog();}
        catch(const std::exception&) {v.progress=v.session->data().catalog();}
    }
    // Resample against the displayed camera, even if a pan happened while
    // the physical mouse was still. The same ordered world hit feeds cursor
    // and release. A HUD panel must not be interpreted as a world target.
    std::optional<ui::Point> pixel;
    if(v.ui.page==ui::Page::play && v.paintedPage==ui::Page::play &&
       !v.ui.confirmation && model.outcome.empty() && GetActiveWindow()==hwnd){
        POINT current{};
        if(GetCursorPos(&current) && WindowFromPoint(current)==hwnd && ScreenToClient(hwnd,&current))
            pixel=area.map(current.x,current.y);
    }
    const auto& previous=v.screen->frame();
    v.ui.inventoryHint.sample(previous,v.session->terminalReport()?std::nullopt:pixel,
                              v.ui.first,v.session->sceneSerial(),presentationClockMs());
    if(pixel && !v.cameraFocus.held() && v.scenePixels && v.media &&
       previous.hit(*pixel).command==ui::Command::world){
        try {
            if(const auto world=v.camera.worldPoint({pixel->x,pixel->y}))
                model.hoverWorld=v.media->worldPointerTarget(*world,!v.ui.selectedItem.empty());
        } catch(const std::exception&) { /* A hover lookup cannot break drawing. */ }
    }
    ui::SpeechText speech;
    speech.measure=[&](const ui::Label& l){
        return l.flow==ui::Label::Flow::none?worldSpeechGlyphs(dc,l,v.fonts.charset(),true):
                                             textBlock(dc,l,v.fonts.charset(),false);
    };
    speech.bakeHud=[&](auto& pixels,const auto& labels){
        const auto canvas=v.presentation.copyFrom(dc,pixels);
        SetBkMode(canvas,TRANSPARENT);
        for(const auto& l:labels)label(canvas,l,v.fonts);
        v.presentation.copyTo(pixels);
    };
    if(v.ui.page==ui::Page::play) {
        if(v.scenePixels && v.media && !model.lookTarget.empty()){
            if(const auto p=v.media->worldTextOrigin("woody",v.camera.adjustment()))
                model.lookAnchor=ui::Point{p->x,p->y};
        }
        // The HUD owns its own bubble even if no Woody sprite was emitted.
        speech.paint=[&](auto& world,const ui::Label& l) {
            const auto canvas=v.presentation.copyFrom(dc,world);
            (void)worldSpeechGlyphs(canvas,l,v.fonts.charset(),false);
            v.presentation.copyTo(world);
        };
    }
    const auto& frame=v.screen->render(v.ui,*v.progress,model,v.bgra,speech);
    v.paintedPage=v.ui.page;
    const auto buffer=v.presentation.copyFrom(dc,frame.pixels);
    SetBkMode(buffer,TRANSPARENT);
    if(frame.modal){
        const auto& b=*frame.modal;
        const auto saved=SaveDC(buffer);
        if(saved){
            ExcludeClipRect(buffer,b.x,b.y,b.x+b.w,b.y+b.h);
            for(std::size_t i=0;i<frame.belowModal;++i)label(buffer,frame.labels[i],v.fonts);
            RestoreDC(buffer,saved);
        }
    }
    if(frame.theater){
        const auto& b=*frame.theater;
        for(std::size_t i=0;i<frame.theaterFrom;++i)label(buffer,frame.labels[i],v.fonts);
        const auto saved=SaveDC(buffer);
        if(saved){
            IntersectClipRect(buffer,b.x,b.y,b.x+b.w,b.y+b.h);
            for(std::size_t i=frame.theaterFrom;i<frame.labels.size();++i)label(buffer,frame.labels[i],v.fonts);
            RestoreDC(buffer,saved);
        }
    }else for(std::size_t i=frame.belowModal;i<frame.labels.size();++i)label(buffer,frame.labels[i],v.fonts);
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
        const bool integral=outputWidth%ui::width==0 && outputHeight%ui::height==0;
        SetStretchBltMode(dc,integral?COLORONCOLOR:HALFTONE);
        if(!integral)SetBrushOrgEx(dc,0,0,nullptr);
        StretchBlt(dc,area.left,area.top,outputWidth,outputHeight,
                   buffer,0,0,ui::width,ui::height,SRCCOPY);
    }
}
std::optional<ui::Point> screenPoint(HWND hwnd,LPARAM data){
    RECT rect{};
    const auto* v=reinterpret_cast<View*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    if(!v || !GetClientRect(hwnd,&rect))return std::nullopt;
    return presentationArea(rect,*v).map(GET_X_LPARAM(data),GET_Y_LPARAM(data));
}
ui::Target underMouse(HWND hwnd,const View& v,LPARAM data){
    const auto p=screenPoint(hwnd,data);
    return p?v.screen->frame().hit(*p):ui::Target{};
}
void updateVolumeDrag(HWND hwnd,View& v,LPARAM data){
    const auto command=v.ui.mouse.pressed.command;
    if(v.ui.page!=ui::Page::options || !v.screen ||
       (command!=ui::Command::masterVolume && command!=ui::Command::musicVolume))return;
    RECT rect{};
    if(!GetClientRect(hwnd,&rect))return;
    const auto area=presentationArea(rect,v);
    if(area.right<=area.left)return;
    const auto x=std::clamp(GET_X_LPARAM(data),area.left,area.right-1);
    if(const auto logical=area.map(x,area.top)){
        const auto level=v.screen->frame().volumeAt(command,*logical);
        if(level && v.ui.optionsVolume(command,*level)){
            syncAudioMode(v); // sync uses the draft until OK/Cancel closes.
            InvalidateRect(hwnd,nullptr,FALSE);
        }
    }
}
// WM_SETCURSOR handles normal mouse movement. Also reevaluate immediately
// after presentation so a stationary pointer sees camera pans, inventory
// changes and replaced objects. This is a read-only hit test, not a release.
bool updateGameCursor(HWND hwnd,const View& v) {
    namespace cursor=nfh::rebuild::cursor;
    using Shape=cursor::Shape;
    if(!inPresentation(v) || v.popupOpen || GetActiveWindow()!=hwnd || IsIconic(hwnd))return false;
    POINT position{};
    if(!GetCursorPos(&position) || WindowFromPoint(position)!=hwnd ||
       !ScreenToClient(hwnd,&position))return false;
    RECT rect{};
    if(!GetClientRect(hwnd,&rect))return false;
    const auto at=presentationArea(rect,v).map(position.x,position.y);
    if(!at)return false; // including frame, caption and viewport bars
    Shape shape=Shape::arrow;
    try {
        if(v.ui.page==ui::Page::loading)shape=Shape::wait;
        else if(v.ui.page==ui::Page::play && !v.ui.confirmation) {
            const bool held=!v.ui.selectedItem.empty() && v.session->heldItem(v.ui.selectedItem)>0;
            const auto zone=v.screen->frame().hit(*at);
            if(zone.command!=ui::Command::world)shape=cursor::hud(held,zone.command==ui::Command::item);
            else if(v.cameraFocus.held())shape=Shape::camera;
            else if(v.scenePixels && !v.session->startupPending() && !v.session->terminalReport() &&
                    v.media && v.media->boundTo(*v.session)) {
                if(const auto world=v.camera.worldPoint({at->x,at->y}))
                    shape=cursor::world(v.session->bindings(),v.media->worldPointerTarget(*world,held),held);
            }
        }
    } catch(const std::exception&) {
        // A hover allocation/lookup failure must not take down the window.
        shape=Shape::arrow;
    }
    v.cursors.select(shape,v.ui.settings.preview().coloredCursors);
    return true;
}
void paint(HWND hwnd,View& v) {
    PAINTSTRUCT p{};
    HDC dc=BeginPaint(hwnd,&p);
    if(!dc) return;
    RECT rect{};
    GetClientRect(hwnd,&rect);
    if(inPresentation(v)){
        try {
            paintScreen(hwnd,dc,rect,v);
            EndPaint(hwnd,&p);
            updateGameCursor(hwnd,v);
            return;
        }catch(const std::exception& e){
            v.diagnostics=true;
            if(v.ui.introducing())disarmEpisodeGate(hwnd,v);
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
    line(dc,20,40,L"Enter: open  Click: act/walk  Tab: item  Ctrl+arrows: pan  Home: center  F8: actions  F6: step  F7: sound  Space: auto");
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
        // A diagnostic room jump is explicit inspection, not placement.
        v.camera.inspect({rooms[next].offset.x,rooms[next].offset.y});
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
        v.graphicsCadence.reset();
        v.audio.sync(v.music,nfh::b84::audio::OutputMode::suspended);
    }
    v.camera.clearInput();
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
    if(running && !v.session->resultReady())run(hwnd,v);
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
        // DefWindowProc applies the caption text and finishes non-client setup.
        return DefWindowProcW(hwnd,message,key,data);
    }
    if(message==WM_DESTROY){PostQuitMessage(0);return 0;}
    auto* v=reinterpret_cast<View*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    if(!v)return DefWindowProcW(hwnd,message,key,data);
    if(message==WM_SETCURSOR && LOWORD(data)==HTCLIENT && updateGameCursor(hwnd,*v))return TRUE;
    if(inPresentation(*v) && (v->ui.page==ui::Page::splash || v->ui.page==ui::Page::credits)){
        const bool keyboard=message==WM_KEYDOWN;
        const unsigned changed=message==WM_LBUTTONDOWN || message==WM_LBUTTONUP || message==WM_LBUTTONDBLCLK?1u:
            message==WM_RBUTTONDOWN || message==WM_RBUTTONUP || message==WM_RBUTTONDBLCLK?2u:
            message==WM_MBUTTONDOWN || message==WM_MBUTTONUP || message==WM_MBUTTONDBLCLK?4u:0u;
        if(keyboard || changed){
            if(v->ui.closeTheater(keyboard && !(data & (LPARAM{1}<<30)),static_cast<unsigned>(key),changed))
                transition(hwnd,*v,{ui::Command::home});
            return 0;
        }
    }
    if(inPresentation(*v) && v->ui.introducing()){
        // Consume the release or key here. In particular Escape must not
        // also open pause, and a skip click must never enqueue a world job.
        const bool showing=v->ui.page==ui::Page::episodeIntro;
        // G:10011f3a tests event type 1, the release. Consume that same
        // release here: End cannot both skip the intro and enable focus.
        if(message==WM_KEYDOWN || message==WM_KEYUP){
            if(showing && message==WM_KEYUP && ui::EpisodeIntro::skipKey(static_cast<std::uint32_t>(key)))
                stepEpisodeIntro(hwnd,*v,true);
            return 0;
        }
        if(message==WM_LBUTTONUP){
            if(showing && ui::EpisodeIntro::skipMouse(static_cast<unsigned>(key),1u))
                stepEpisodeIntro(hwnd,*v,true);
            return 0;
        }
        if(message==WM_LBUTTONDOWN || message==WM_LBUTTONDBLCLK || message==WM_CONTEXTMENU)return 0;
        if(showing && (message==WM_ACTIVATEAPP || message==WM_SIZE)){
            using nfh::b84::audio::OutputMode;
            const bool hidden=message==WM_ACTIVATEAPP?!key:key==SIZE_MINIMIZED;
            v->audio.sync(v->music,hidden?OutputMode::suspended:OutputMode::awaitingFirstTick);
        }
    }
    switch(message){
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
            v->ui.cancelInput();
            if(GetCapture()==hwnd)ReleaseCapture();
            if(message==WM_DPICHANGED)
                placeClassicWindow(hwnd,v->display,reinterpret_cast<const RECT*>(data),LOWORD(key));
            else if(v->display==ui::Presentation::borderless)
                placeClassicWindow(hwnd,v->display);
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
        case WM_MOUSEMOVE:
            if(inPresentation(*v) && !v->popupOpen) {
                if(GetCapture()==hwnd && (key&MK_LBUTTON))updateVolumeDrag(hwnd,*v,data);
                if(v->ui.page==ui::Page::play && !v->cameraFocus.held()) {
                    if(const auto p=screenPoint(hwnd,data))
                        v->camera.pointer(render::PointI{p->x,p->y});
                    else v->camera.pointer({});
                }
                TRACKMOUSEEVENT tracking{sizeof(TRACKMOUSEEVENT),TME_LEAVE,hwnd,0};
                TrackMouseEvent(&tracking);
                const auto hit=underMouse(hwnd,*v,data);
                if(v->ui.page==ui::Page::play && !v->ui.confirmation && !v->session->terminalReport())
                    v->ui.inventoryHint.sample(v->screen->frame(),screenPoint(hwnd,data),v->ui.first,
                                               v->session->sceneSerial(),presentationClockMs());
                if(!(v->ui.mouse.hot==hit) || hit.command==ui::Command::world){
                    v->ui.mouse.hot=hit;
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
            v->ui.inventoryHint.clear();
            v->camera.pointer({});
            if(inPresentation(*v)){
                const auto dragging=v->ui.mouse.pressed.command;
                if(message==WM_MOUSELEAVE && GetCapture()==hwnd && v->ui.page==ui::Page::options &&
                   (dragging==ui::Command::masterVolume || dragging==ui::Command::musicVolume))
                    v->ui.mouse.hot={};
                else v->ui.mouse.clear();
                InvalidateRect(hwnd,nullptr,FALSE);
            }
            return 0;
        case WM_CANCELMODE:
            v->camera.clearInput();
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
                updateVolumeDrag(hwnd,*v,data);
                InvalidateRect(hwnd,nullptr,FALSE);
            }
            return 0;
        case WM_LBUTTONUP:
        case WM_RBUTTONUP: {
            if(v->popupOpen)return 0;
            const bool right=message==WM_RBUTTONUP;
            if(right && !inPresentation(*v))return DefWindowProcW(hwnd,message,key,data);
            std::optional<ui::Point> local;
            if(inPresentation(*v)){
                UpdateWindow(hwnd);
                if(!inPresentation(*v)){if(!right && GetCapture()==hwnd)ReleaseCapture();return 0;}
                const auto hit=underMouse(hwnd,*v,data);
                if(right){
                    // Right release is independent of the UI's left press/capture.
                    if(v->ui.page!=ui::Page::play || hit.command!=ui::Command::world)return 0;
                }else{
                    if(GetCapture()==hwnd)updateVolumeDrag(hwnd,*v,data);
                    const auto target=v->ui.mouse.release(hit);
                    if(GetCapture()==hwnd)ReleaseCapture();
                    if(target.command!=ui::Command::world){
                        transition(hwnd,*v,target);
                        return 0;
                    }
                }
                local=screenPoint(hwnd,data);
            } else {
                RECT client{};
                GetClientRect(hwnd,&client);
                local=liveArea(client).map(GET_X_LPARAM(data),GET_Y_LPARAM(data));
            }
            if(!local || !v->scenePixels || v->session->terminalReport())return 0;
            // 0x407e7f: a focus release is consumed even when priority prevents clearing it.
            if(key & (right?MK_RBUTTON:MK_LBUTTON))return 0;
            if(v->cameraFocus.pointer(right?2:1,0).consumesPointer){
                v->notice.clear();
                InvalidateRect(hwnd,nullptr,FALSE);
                return 0;
            }
            if(!right && inPresentation(*v)){
                const auto now=GetTickCount();
                if(!v->leftWorldRelease.accept(v->session->sceneSerial(),now,GetDoubleClickTime()))return 0;
            }
            if(!v->media)return 0;
            using Button=nfh::rebuild::WorldButton;
            using Outcome=nfh::rebuild::DiagnosticPointerResult;
            const auto button=right?Button::right:Button::left;
            const auto sent=[&]() -> nfh::rebuild::DiagnosticPointerDispatch {
                const render::PointI pixel{local->x,local->y};
                if(inPresentation(*v)) {
                    const auto world=v->camera.worldPoint(pixel);
                    if(!world)return {Outcome::unavailable,{}};
                    auto selection=nfh::rebuild::takeWorldSelection(*v->session,v->ui.selectedItem);
                    return nfh::rebuild::dispatchWorldPointer(*v->session,*v->media,*world,selection,button);
                }
                // Named/synthetic targets from the observed room remain
                // available only in the explicitly selected diagnostic view.
                const auto* scoped=v->session->data().observedRoom();
                if(!scoped)return {Outcome::unavailable,{}};
                const auto point=v->camera.roomPoint(pixel,scoped->name);
                if(!point)return {Outcome::unavailable,{}};
                return nfh::rebuild::dispatchDiagnosticPointer(*v->session,*v->media,*point,
                    v->ui.selectedItem,button);
            }();
            if(sent.result==Outcome::illegal){
                v->session->recordPointerRejection();
                drainSceneEvents(*v);
            }
            if(inPresentation(*v))v->notice.clear();
            else switch(sent.result){
            case Outcome::action:
                v->notice=L"Queued: "+wide(sent.label);
                v->ui.selectedItem.clear();
                break;
            case Outcome::walk:v->notice=right?L"Sneaking.":L"Walking.";break;
            case Outcome::illegal:break;
            case Outcome::ambiguous:v->notice=L"Overlapping objects: use the named actions menu (F8).";break;
            case Outcome::no_action:case Outcome::unavailable:v->notice=L"No verified target here.";break;
            }
            InvalidateRect(hwnd,nullptr,FALSE);
            return 0;
        }
        case WM_CONTEXTMENU: {
            // Normal play uses the native right-release path above. The
            // developer action list remains explicitly available via F8.
            if(inPresentation(*v))return 0;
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
        case WM_KILLFOCUS:
            v->camera.clearInput();
            return DefWindowProcW(hwnd,message,key,data);
        case WM_KEYUP: {
            const bool playing=!v->popupOpen && !v->ui.confirmation && v->ui.page==ui::Page::play;
            if(nfh::rebuild::cameraKey(v->camera,v->cameraFocus,*v->session,key,false,playing)){
                if(playing)InvalidateRect(hwnd,nullptr,FALSE);
                return 0;
            }
            return DefWindowProcW(hwnd,message,key,data);
        }
        case WM_KEYDOWN: {
            if(v->popupOpen)return 0;
            const auto& levels=v->session->data().catalog().levels;
            const bool fresh=(data & (LPARAM{1}<<30))==0;
            if(key==VK_F2 && fresh && v->screen && !v->session->isPieDiagnostic() && GetCapture()!=hwnd){
                if(!v->diagnostics && (v->ui.page==ui::Page::pause || v->ui.page==ui::Page::options ||
                    v->ui.confirmation))return 0;
                v->camera.clearInput();
                v->diagnostics=!v->diagnostics;
                v->ui.inventoryHint.clear();
                v->ui.mouse.clear();
                InvalidateRect(hwnd,nullptr,FALSE);
                return 0;
            }
            if(inPresentation(*v)){
                using ui::Page;
                using ui::Command;
                const auto page=v->ui.page;
                if(v->ui.confirmation){
                    if(fresh && key==VK_ESCAPE)transition(hwnd,*v,{Command::confirmNo});
                    return 0;
                }
                if(page==Page::title){
                    if(fresh && key==VK_RETURN)transition(hwnd,*v,{Command::episodes});
                    else if(fresh && key==VK_ESCAPE)transition(hwnd,*v,{Command::quit});
                    else if(fresh && key=='O')transition(hwnd,*v,{Command::options});
                    return 0;
                }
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
                        Command::resume:page==Page::result?Command::episodes:Command::home});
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
                if(key==VK_RETURN || nfh::rebuild::cameraKey(v->camera,v->cameraFocus,*v->session,key,true,true))return 0;
            }
            if(key==VK_ESCAPE){DestroyWindow(hwnd);return 0;}
            if((GetKeyState(VK_CONTROL)&0x8000) &&
               (key==VK_LEFT || key==VK_RIGHT || key==VK_UP || key==VK_DOWN)) {
                (void)v->cameraFocus.select({},{},false);
                v->camera.pan({key==VK_LEFT?-160:key==VK_RIGHT?160:0,key==VK_UP?-100:key==VK_DOWN?100:0});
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
                syncAudioMode(*v);
                v->notice=v->ui.settings.committed().masterMute?L"Sound muted.":L"Sound enabled.";
            }
            if(key==VK_F8 && !(data & (LPARAM{1}<<30))) {
                showSceneMenu(hwnd,*v,defaultMenuPosition(hwnd));
                return 0;
            }
            if(key=='A'||key=='D') {
                const bool queued=v->session->edgeWalk(key=='D');
                v->notice=queued?L"Walk queued. F6 advances one verified walk update.":L"No resolved actor/speed table in this room.";
            }
            // Developer stepping is not a second active World clock.
            if(key==VK_F6 && v->diagnostics && !v->session->walkPacerEnabled() && fresh) {
                const auto before=v->session->sceneFrame();
                if(auto tick=v->session->advanceScene()){
                    if(tick->status==nfh::b84::motion::StepStatus::arrived)v->notice=L"Reached the projected target.";
                    if(tick->status==nfh::b84::motion::StepStatus::missing_speed)v->notice=L"Stopped: a required speed was not found.";
                }
                if(before!=v->session->sceneFrame()) {
                    refreshLiveMedia(*v,true,nfh::rebuild::GraphicsCadence::step_ms);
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
    const std::wstring_view option=argc>1?argv[1]:L"";
    const bool pie=option==L"--pie-diagnostic";
    const bool importScreen=option==L"--screen-options";
    const bool borderless=option==L"--borderless";
    const int first=importScreen?3:(pie || borderless?2:1);
    std::filesystem::path screenOptions;
    if(importScreen && argc>=first)screenOptions=argv[2];
    view.data=argc>first?argv[first]:L"data";
    if(argc>first+1)view.graphics=argv[first+1];
    if(argc>first+2)view.sound=argv[first+2];
    if(argc>first+3 && *argv[first+3]!=L'\0')view.rebuiltProfile=argv[first+3];
    LocalFree(argv);
    if(argc>first+4 || (pie && view.rebuiltProfile) || (importScreen && screenOptions.empty())) {
        MessageBoxW(nullptr,L"Usage: NFH84DevHost.exe [--borderless | --screen-options FILE] [data folder] [graphics archive] [sound archive] [separate rebuilt profile folder]\nOr: NFH84DevHost.exe --pie-diagnostic [data folder] [graphics archive] [sound archive]",
                    L"NFH84 developer host",MB_ICONERROR);
        return 2;
    }
    if(borderless)view.display=ui::Presentation::borderless;
    if(importScreen){
        try {
            view.display=ui::readPresentation(screenOptions);
        } catch(const std::exception& e) {
            const auto text=L"Could not import screen options.\n\n"+wide(e.what());
            MessageBoxW(nullptr,text.c_str(),L"NFH84",MB_ICONERROR);
            return 2;
        }
    }
    try {
        if(!pie && argc==first){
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
    if(view.rebuiltProfile && !pie){
        try {
            if(const auto saved=ui::SettingsFile::load(*view.rebuiltProfile))
                view.ui.settings.initialize(*saved);
        } catch(const std::exception& e) {
            view.notice=view.problem=L"Using default settings. "+wide(e.what());
            OutputDebugStringW(view.notice.c_str());
        }
    }
    try { view.art=std::make_unique<nfh::rebuild::SceneAssets>(view.data,view.graphics); } catch(const std::exception&) {}
    if(view.art && !pie) {
        view.ui.cursorBanksReady=view.cursors.load(*view.art,view.data);
        view.fonts.load(view.session->data().levelData(),view.data);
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
    const DWORD style=view.display==ui::Presentation::borderless?WS_POPUP:classicWindowStyle;
    HWND hwnd=CreateWindowExW(0,className,L"NFH84 | Rebuilt engine",style,
                              0,0,ui::width,ui::height,nullptr,nullptr,instance,&view);
    if(!hwnd)return 4;
    if(!placeClassicWindow(hwnd,view.display)){
        DestroyWindow(hwnd);
        MessageBoxW(nullptr,L"Cannot fit the game window on this display.",L"NFH84",MB_ICONERROR);
        return 4;
    }
    if(inPresentation(view))startTheater(hwnd,view,ui::Page::splash);
    ShowWindow(hwnd,show==SW_SHOWMAXIMIZED?SW_SHOWNORMAL:show);
    if(!pie)menuMusic(view);
    GameplayWait wait;
    MSG message{};
    for(;;){
        // Keep a mouse-message flood from starving a ready World or graphics
        // deadline, while keeping state transitions outside callbacks.
        for(unsigned n=0;n<128 && PeekMessageW(&message,nullptr,0,0,PM_REMOVE);++n){
            if(message.message==WM_QUIT)return static_cast<int>(message.wParam);
            TranslateMessage(&message);
            DispatchMessageW(&message);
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
        pumpUiAnimation(hwnd,view);
        pumpGameplay(hwnd,view);
        // Present even when a long input queue would defer WM_PAINT.
        if(IsWindow(hwnd) && !IsIconic(hwnd))UpdateWindow(hwnd);
        DWORD delay=INFINITE;
        if(gameplayClockRunning(hwnd,view)){
            const auto now=presentationClockMs();
            delay=std::min(view.graphicsCadence->pending_ms(now),view.session->pendingWalkMs(now));
        }
        if(uiClockRunning(hwnd,view))
            delay=std::min<DWORD>(delay,view.uiCadence->pending_ms(presentationClockMs()));
        if(!wait.wait(delay))return 5;
    }
}
