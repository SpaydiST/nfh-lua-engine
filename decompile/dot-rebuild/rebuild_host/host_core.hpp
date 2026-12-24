#pragma once
#include "run_session.hpp"
#include "scene_assets.hpp"
#include "host_media.hpp"
#include "frame_cadence.hpp"
#include "settings_file.hpp"
#include "episode_ui.hpp"
#include "episode_snapshot.hpp"
#include "world_pointer.hpp"
#include "camera_input.hpp"
#include "utf_text.hpp"
#include "world_music_bridge.hpp"
#include "../rebuild_scene_render/scene_render.hpp"
#include "../rebuild_scene_render/scene_camera.hpp"
#include "../rebuild_audio/event_audio.hpp"
#include "../rebuild_audio/scene_output.hpp"
#include <algorithm>
#include <chrono>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Everything the player sees between input and pixels, shared by the hosts.
// A host supplies a window (Shell), glyphs (Canvas) and an audio WaveVoice.
namespace nfh::rebuild::host {
namespace render=nfh::b84::scene_render;
using utf::wide;
using utf::narrow;

struct Shell {
    virtual ~Shell()=default;
    virtual void invalidate()=0;       // the next frame differs
    virtual void presentNow()=0;       // show it before synchronous work
    virtual void quit()=0;
    virtual bool visible() const=0;
    virtual bool active() const=0;
    virtual void preview(){}           // developer thumbnail
    virtual void clearPreview(){}
    // A developer host shows an incomplete stage as an inspection screen.
    virtual bool inspects() const {return true;}
    virtual std::uint32_t tickMs() const=0;
    virtual std::uint32_t doubleClickMs() const=0;
};
// Text over an 800x600 BGRA frame.
struct Canvas {
    virtual ~Canvas()=default;
    virtual int measure(const ui::Label&)=0;
    virtual void speech(std::vector<std::uint8_t>& world,const ui::Label&)=0;
    virtual void bakeHud(std::vector<std::uint8_t>& pixels,const std::vector<ui::Label>&)=0;
    virtual void begin(const std::vector<std::uint8_t>& pixels)=0;
    virtual bool clipOut(const ui::Box&)=0; // false: draw nothing in this group
    virtual bool clipIn(const ui::Box&)=0;
    virtual void unclip()=0;
    virtual void label(const ui::Label&)=0;
};
inline std::uint32_t presentationClockMs() noexcept {
    // Unlike the coarse Windows GetTickCount input, the monotonic host clock
    // can observe the native 8 ms graphics budget and 83 ms logic deadline
    // without first quantizing them to the window timer period.
    using namespace std::chrono;
    static const auto epoch=steady_clock::now();
    return static_cast<std::uint32_t>(duration_cast<milliseconds>(steady_clock::now()-epoch).count());
}

struct Core {
    using WaveVoice=nfh::b84::audio::WaveVoice;
    using PcmOutput=nfh::b84::audio::SceneOutput<WaveVoice>;
    static constexpr int canvasWidth=ui::width, canvasHeight=ui::worldHeight;
    Shell* shell=nullptr;
    std::optional<ui::Page> paintedPage;
    std::unique_ptr<nfh::rebuild::RunSession> session;
    std::unique_ptr<nfh::rebuild::SceneAssets> art;
    std::unique_ptr<ui::Screen> screen;
    ui::State ui;
    nfh::rebuild::LeftWorldReleaseGate leftWorldRelease;
    bool diagnostics=false;
    std::wstring notice;
    std::wstring problem; // The only notice a menu page shows to the player.
    std::optional<nfh::b84::rebuild::Catalog> progress;
    std::filesystem::path data, graphics, sound;
    std::optional<std::filesystem::path> rebuiltProfile;
    std::unique_ptr<nfh::rebuild::HostMedia> media;
    std::vector<std::uint8_t> bgra;
    bool scenePixels=false;
    std::size_t decodedCues=0;
    nfh::b84::audio::WorldMusic worldMusic;
    bool popupOpen=false;
    render::SceneCamera camera;
    render::CameraFocusPolicy cameraFocus;
    std::size_t lessonLooks=0; // requests of the lesson's director already served
    nfh::rebuild::PortraitCamera portraitCamera;
    nfh::b84::audio::EventAudio audioEvents;
    nfh::b84::audio::BackgroundMusic music;
    std::optional<nfh::rebuild::GraphicsCadence> graphicsCadence;
    std::optional<nfh::rebuild::GraphicsCadence> uiCadence;
    std::uint32_t theaterStart{};
    bool playbackSynced=false;
    PcmOutput audio;

    void drainSceneEvents() {
        // Includes the first-frame jingle while world updates are still gated.
        audio.retire();
        for(const auto& hit:audioEvents.drain(session->sceneSerial(),session->soundRequests(),
                     session->data().levelData(),media->soundSource().get(),true)){
            if(!hit.pcm)continue;
            if(decodedCues<std::numeric_limits<std::size_t>::max())++decodedCues;
            if(!audio.play(hit))notice=L"Could not play a sound (device unavailable or voice limit).";
        }
    }
    // World +0x88 skips actor work, not the music poll (43b2dc -> 43b399).
    // The first request loads paused. Only SceneOutput may release it.
    void advanceWorldMusic() {
        if(!media || !media->boundTo(*session))return;
        if(const auto msg=nfh::rebuild::worldMusicTick(worldMusic,*session))
            (void)music.request(*msg,media->soundSource().get(),1u);
    }
    void refreshLiveMedia(bool advance,std::uint32_t elapsedMs=1000u/12u,bool cameraOnly=false) {
        scenePixels=false;
        if(!media || !media->boundTo(*session))return;
        if(advance)drainSceneEvents();
        if(advance && screen && !diagnostics && ui.page==ui::Page::play)advanceWorldMusic();
        const auto* room=session->data().observedRoom();
        const auto* stage=session->data().active();
        if(!media->hasGraphicsArchive() || !room || !stage)return;
        if(!camera.bindScene({canvasWidth,canvasHeight},stage->layout,*room))return;
        if(advance) {
            // Only a new world step may emit intro/retained focus. Drawing and
            // rebinding the click room never track an actor implicitly.
            const bool caught=session->caughtPresentationActive();
            cameraFocus.setAutoscroll(ui.settings.committed().trickCamera);
            cameraFocus.afterLogic(session->sceneFrame(),session->introFocusFrame(),
                caught && session->actor() && session->actor()->actor(),session->reactionPreludes(),[&](render::FocusActor actor) {
                    (void)render::focusFromRecords(camera,actor,stage->layout,session->drawRecords());
                });
            if(const auto* route=session->routeStage()){
                const auto& looks=route->lesson().looks;
                for(;lessonLooks<looks.size();++lessonLooks){
                    using Look=nfh::rebuild::RouteStockHost::Lesson::Look;
                    const auto& look=looks[lessonLooks];
                    const auto who=look.who==Look::none?std::nullopt:std::optional{
                        look.who==Look::woody?render::FocusActor::woody:render::FocusActor::neighbor};
                    if(look.keep)(void)cameraFocus.select(who,0x20u,true);
                    else if(who)(void)render::focusFromRecords(camera,*who,stage->layout,session->drawRecords());
                }
            }
            camera.advance(elapsedMs);
        }
        if(!cameraOnly || !playbackSynced){
            const auto ready=media->synchronize(render::Alpha::straight);
            playbackSynced=ready && bool(*ready);
            if(!playbackSynced)return;
        }
        bgra.assign(std::size_t{canvasWidth}*canvasHeight*4,24);
        const render::PlaybackDraw pass{advance,camera.adjustment(),
            {canvasWidth,canvasHeight},{bgra.data(),bgra.size(),0,canvasWidth*4},
            {0,0,canvasWidth,canvasHeight}};
        const auto composed=media->draw(pass);
        if(!composed || !*composed)return;
        scenePixels=media->hasHouseBackground() ||
            std::any_of(bgra.begin(),bgra.end(),[](auto n){return n!=24;});
        audio.retire();
        for(const auto& cue: composed->cues) if(cue.pcm){
            if(decodedCues<std::numeric_limits<std::size_t>::max())++decodedCues;
            if(!audio.play(cue.pcm))
                notice=L"Diagnostic PCM cue could not start (device unavailable or voice limit).";
        }
    }
    void bindLiveMedia() {
        problem.clear();
        audio.stop();
        media.reset();
        playbackSynced=false;
        bgra.clear();
        scenePixels=false;
        decodedCues=0;
        camera={};
        cameraFocus=render::CameraFocusPolicy{};
        lessonLooks=0;
        portraitCamera={};
        graphicsCadence.reset();
        audioEvents.reset();
        ui.selectedItem.clear();
        std::string issue;
        media=nfh::rebuild::HostMedia::bind(*session,data,graphics,sound,&issue);
        if(!media) {
            notice=L"Scene inspection only. Live compositor unavailable: "+wide(issue);
            return;
        }
        notice=L"Graphics and sound bound. F7 toggles sound.";
        if(const auto* mod=session->modCast())for(const auto& note:mod->notes)notice+=L"\n"+wide(note);
        if(!media->hasGraphicsArchive())notice=L"Graphics archive unavailable: "+wide(media->graphicsSource().detail);
        else if(!media->hasHouseBackground())notice=L"Room background unavailable: "+wide(std::string(media->houseMember()));
        else if(!media->hasSoundArchive())notice=L"Sound archive unavailable: "+wide(media->soundSource().detail);
        refreshLiveMedia(false);
    }
    bool inPresentation() const noexcept {return screen && !diagnostics;}
    void applyAudioLevels() {
        const auto options=ui.settings.preview(); // Modal edits preview until OK or Cancel.
        // Build 84 passes zero gain for each checked mute, not a pause.
        audio.setLevels(music,options.masterMute?0:options.masterVolume,options.musicVolume,options.musicMute);
    }
    void syncAudioMode() {
        applyAudioLevels();
        using nfh::b84::audio::OutputMode;
        const auto page=ui.page==ui::Page::options?ui.returnPage:ui.page;
        auto mode=OutputMode::suspended;
        if(page==ui::Page::selection || page==ui::Page::title ||
                page==ui::Page::credits || page==ui::Page::splash)mode=OutputMode::running;
        else if(page==ui::Page::play && session->walkPacerEnabled())
            mode=session->sceneFrame()==0?OutputMode::awaitingFirstTick:OutputMode::running;
        audio.sync(music,mode);
    }
    void menuMusic() {
        applyAudioLevels();
        using nfh::b84::audio::MusicTrack;
        audio.stop(); // also retire any paused jingle, including failed scene switches
        if(!inPresentation() || session->isPieDiagnostic()){
            music.stop();
        }else if(media && media->hasSoundArchive()){
            (void)music.start(MusicTrack::title,media->soundSource().get(),1u,false);
        }else{
            (void)music.start(MusicTrack::title,data,sound,1u,false);
        }
    }
    void suspend() {
        session->disableWalkPacer();
        camera.clearInput();
        graphicsCadence.reset();
        audio.sync(music,nfh::b84::audio::OutputMode::suspended);
    }
    bool run() {
        if(session->resultReady() || !session->data().active())return false;
        const auto now=presentationClockMs();
        graphicsCadence.emplace(now);
        session->enableWalkPacer(now);
        syncAudioMode();
        return true;
    }
    void disarmEpisodeGate() {
        uiCadence.reset();
        (void)session->acknowledgeEpisodeIntro(session->sceneSerial());
        ui.change(ui::Page::play);
    }
    void stepEpisodeIntro(bool skip) {
        if(!inPresentation() || !ui.introducing() || !session->episodeIntroPending())return;
        auto& clock=ui.intro;
        const auto serial=session->sceneSerial();
        if(clock.serial!=serial)return;
        const auto now=presentationClockMs();
        if(ui.page==ui::Page::loading){
            if(!clock.readyToPresent(now))return;
            // E:43b238. Do not call refreshLiveMedia(advance=true): only the
            // pre-ready world clock and exact jingle are due, not camera/jobs.
            if(session->pollEpisodeIntro(serial,now)){
                if(media)drainSceneEvents();
                advanceWorldMusic();
            }
            clock.present(presentationClockMs());
            ui.change(ui::Page::episodeIntro);
        }else{
            if(session->pollEpisodeIntro(serial,now))advanceWorldMusic();
            if(clock.acknowledge(serial,now,skip)){
                disarmEpisodeGate();
                run(); // new time origin, no catch-up on the first enabled tick
            }
        }
        shell->invalidate();
    }
    void showLoader(){
        ui.change(ui::Page::loading);
        shell->invalidate();
        shell->presentNow(); // a real paint before synchronous archive work
    }
    void openEpisode(std::string id) {
        using nfh::rebuild::OpenStage;
        const auto& levels=session->data().catalog().levels;
        const auto it=std::find_if(levels.begin(),levels.end(),[&](const auto& level){return level.name==id;});
        if(it==levels.end())return;
        suspend();
        ui.selected=static_cast<std::size_t>(it-levels.begin());
        const bool present=inPresentation() && screen->prepareEpisodeIntro(id);
        ui.intro={};
        if(present)showLoader();
        const auto gate=present && inPresentation()?nfh::rebuild::RunSession::IntroGate::waitForPresentation:
                                                        nfh::rebuild::RunSession::IntroGate::immediate;
        switch(session->openStage(id,ui.settings.committed().timeLimit,gate)){
            case OpenStage::opened:
                session->seedPresentation(shell->tickMs());
                ui.open();
                music.stop();
                if(session->episodeIntroPending()){
                    ui.intro.phase=ui::IntroClock::Phase::loading;
                    showLoader();
                }
                bindLiveMedia();
                if(!scenePixels || !media || !media->hasHouseBackground()){
                    if(session->episodeIntroPending())disarmEpisodeGate();
                    // Out of the game's own menu the player gets a message, not the inspection view.
                    if(!shell->inspects() || inPresentation()){
                        problem=L"This episode cannot be played yet.";
                        break;
                    }
                    diagnostics=true;
                    if(!scenePixels)shell->preview();
                    return;
                }
                if(inPresentation()){
                    if(media->hasSoundArchive())notice.clear();
                    worldMusic={}; // first World tick requests a paused bed
                    if(session->episodeIntroPending()){
                        ui.intro.loaded(session->sceneSerial(),presentationClockMs());
                        showLoader();
                        if(!inPresentation())return;
                        uiCadence.emplace(presentationClockMs());
                        return;
                    }
                    run();
                }
                return;
            case OpenStage::locked:problem=L"Episode is locked.";break;
            case OpenStage::not_in_catalog:problem=L"Episode is not in this catalog.";break;
            case OpenStage::invalid_resources:problem=L"Could not load scene: "+wide(session->data().lastError());break;
        }
        notice=problem;
        if(media && !media->boundTo(*session)){
            media.reset();scenePixels=false;shell->clearPreview();
        }
        ui.change(ui::Page::selection);
        menuMusic();
    }
    void startTheater(ui::Page page){
        ui.change(page);
        theaterStart=presentationClockMs();
        uiCadence.emplace(theaterStart);
    }
    void transition(const ui::Target& input) {
        using ui::Command;
        using ui::Page;
        const auto& levels=session->data().catalog().levels;
        const auto target=ui.gate(input,session->data().activeId(),session->sceneSerial());
        switch(target.command){
        case Command::pause:
            ui.pause(session->walkPacerEnabled());
            suspend();
            break;
        case Command::resume:
            notice.clear();
            if(ui.resume())run();
            break;
        case Command::quit:shell->quit();return;
        case Command::stage:
            for(std::size_t i=0;i<levels.size();++i)if(levels[i].name==target.name)ui.selected=i;
            notice.clear();
            break;
        case Command::start:case Command::restart:
            (void)ui.requestOpen(target,session->data().catalog(),
                session->data().activeId(),session->sceneSerial());
            break;
        case Command::credits:case Command::episodes:case Command::home: {
            const auto old=ui.page;
            if(!ui.navigate(target.command))break;
            if(old==Page::credits || old==Page::splash)uiCadence.reset();
            if(ui.page==Page::credits)startTheater(Page::credits);
            notice.clear();
            if(old==Page::pause || old==Page::result){
                suspend();
                menuMusic();
            }
            break;
        }
        case Command::neighborPortrait:
            if(ui.page==Page::play)
                (void)portraitCamera.release(camera,*session,shell->tickMs(),shell->doubleClickMs());
            break;
        case Command::prev:case Command::next:case Command::item:
            if(target.command==Command::item && session->directItem(target.name)){
                (void)session->useItem(target.name);
                ui.selectedItem.clear();
                notice.clear();
                break;
            }
            ui.inventory(target,nfh::rebuild::diagnosticItems(*session));
            notice.clear();
            break;
        case Command::options:case Command::toggleMute:case Command::toggleMusicMute:case Command::toggleTime:
        case Command::toggleColoredCursors:case Command::toggleTrickCamera:case Command::acceptOptions:case Command::cancelOptions:
            if(ui.optionsCommand(target.command)){
                syncAudioMode();
                notice.clear();
                if(target.command==Command::acceptOptions && rebuiltProfile){
                    try {ui::SettingsFile::save(*rebuiltProfile,ui.settings.committed());}
                    catch(const std::exception& e){notice=problem=L"Settings applied for this session only. "+wide(e.what());}
                }
            }
            break;
        case Command::confirmYes:case Command::confirmNo:
        case Command::none:case Command::world:
        case Command::masterVolume:case Command::musicVolume:break;
        }
        shell->invalidate();
    }
    void checkTerminal() {
        if(ui.page==ui::Page::play && session->terminalReport()){
            if(music.state()!=nfh::b84::audio::MusicState::stopped)music.stop(); // Keep the queued outcome audio.
            if(!session->resultReady())return;
            session->disableWalkPacer();
            graphicsCadence.reset();
            ui.change(ui::Page::result);
            notice.clear();
        }
    }
    bool gameplayClockRunning() const noexcept {
        return shell->visible() && !popupOpen &&
            graphicsCadence.has_value() && session->walkPacerEnabled();
    }
    // A graphics-only wake may move the camera, but never advances a sprite,
    // consumes a World event, or increments the gameplay clock.
    void pumpGameplay() {
        if(!gameplayClockRunning())return;
        const auto now=presentationClockMs();
        const auto elapsed=graphicsCadence->poll(now);
        if(elapsed && inPresentation() && ui.page==ui::Page::play &&
           ui.inventoryHint.poll(now))shell->invalidate();
        const auto before=session->sceneFrame();
        (void)session->pollWalk(now);
        if(before!=session->sceneFrame()){
            refreshLiveMedia(true,elapsed);
            if(!scenePixels)shell->preview();
            shell->invalidate();
        }else if(elapsed!=0 && camera.advance(elapsed)){
            refreshLiveMedia(false,0,true);
            shell->invalidate();
        }
        // A finished hardware jingle must not keep the backing track paused.
        if(!session->terminalReport())syncAudioMode();
        checkTerminal();
    }
    // Presentation uses wall time independently from world/sprite logic and
    // from WM_TIMER coalescing. A late frame samples the current menu pose.
    bool uiClockRunning() const noexcept {
        return uiCadence && shell->visible() && inPresentation() &&
            (ui.page==ui::Page::credits || ui.page==ui::Page::splash ||
             (ui.introducing() && shell->active()));
    }
    // The flip-books of a panel turn every 83 ms while nothing else repaints.
    static constexpr std::uint32_t panelStep=83;
    std::uint32_t panelStart{},panelPaint{};
    bool panelsTurn() const noexcept {
        return screen && screen->animated() && shell->visible() && inPresentation();
    }
    void pumpUiAnimation(){
        if(panelsTurn() && presentationClockMs()-panelPaint>=panelStep){
            panelPaint=presentationClockMs();
            shell->invalidate();
        }
        if(!uiClockRunning())return;
        const auto now=presentationClockMs();
        if(!uiCadence->poll(now))return;
        if(ui.introducing()){
            stepEpisodeIntro(false);
        }else{
            ui.menuMs=now-theaterStart;
            if(ui.page==ui::Page::splash && ui.menuMs>=4500){
                ui.menuMs=4500;
                uiCadence.reset();
            }
            shell->invalidate();
        }
    }
    // One left or right release over the presented world. A mouse host keeps
    // `gate`: it drops the second of two quick left releases, as the original.
    nfh::rebuild::DiagnosticPointerResult worldRelease(std::optional<ui::Point> at,bool right,bool gate=true) {
        using Outcome=nfh::rebuild::DiagnosticPointerResult;
        if(!at || !scenePixels || session->terminalReport())return Outcome::unavailable;
        // 0x407e7f: a focus release is consumed even when priority prevents clearing it.
        if(cameraFocus.pointer(right?2:1,0).consumesPointer){
            notice.clear();
            shell->invalidate();
            return Outcome::unavailable;
        }
        if(gate && !right && !leftWorldRelease.accept(session->sceneSerial(),shell->tickMs(),shell->doubleClickMs()))
            return Outcome::unavailable;
        if(!media)return Outcome::unavailable;
        auto result=Outcome::unavailable;
        if(const auto world=camera.worldPoint({at->x,at->y})){
            auto selection=nfh::rebuild::takeWorldSelection(*session,ui.selectedItem);
            result=nfh::rebuild::dispatchWorldPointer(*session,*media,*world,selection,
                right?nfh::rebuild::WorldButton::right:nfh::rebuild::WorldButton::left).result;
        }
        if(result==Outcome::illegal){
            session->recordPointerRejection();
            drainSceneEvents();
        }
        notice.clear();
        shell->invalidate();
        return result;
    }
    // Hosts with no keyboard: one step out of the current page, as Escape.
    void back() {
        using ui::Page;
        using ui::Command;
        if(!inPresentation() || ui.introducing())return;
        if(ui.confirmation){transition({Command::confirmNo});return;}
        const auto page=ui.page;
        transition({page==Page::title?Command::quit:page==Page::options?Command::cancelOptions:
            page==Page::play?Command::pause:page==Page::pause?Command::resume:
            page==Page::result?Command::episodes:Command::home});
    }
    // The player left the application or came back to it.
    void background(bool hidden) {
        using nfh::b84::audio::OutputMode;
        if(!hidden){
            if(ui.introducing())audio.sync(music,OutputMode::awaitingFirstTick);
            else syncAudioMode();
            shell->invalidate();
            return;
        }
        ui.cancelInput();
        if(ui.page==ui::Page::play && session->walkPacerEnabled()){
            ui.pause(true);
            suspend();
        }
        audio.sync(music,OutputMode::suspended);
    }
    // Move the bar grabbed by the last press; `x` is a logical column.
    void dragVolume(int x) {
        const auto command=ui.mouse.pressed.command;
        if(ui.page!=ui::Page::options || !screen ||
           (command!=ui::Command::masterVolume && command!=ui::Command::musicVolume))return;
        const auto level=screen->frame().volumeAt(command,{x,0});
        if(level && ui.optionsVolume(command,*level)){
            syncAudioMode(); // sync uses the draft until OK/Cancel closes.
            shell->invalidate();
        }
    }
    // A menu posts its level; it is opened outside input dispatch.
    void takePendingOpen() {
        if(!ui.pendingOpen)return;
        if(!shell->visible() || !inPresentation() || popupOpen){ui.cancelInput();return;}
        if(auto id=ui.takeOpen(session->data().catalog(),session->data().activeId(),session->sceneSerial())){
            openEpisode(std::move(*id));
            shell->invalidate();
        }
    }
    // Milliseconds until the next deadline, or nothing while only input can
    // change the screen.
    std::optional<std::uint32_t> nextDeadline() const {
        std::optional<std::uint32_t> delay;
        const auto now=presentationClockMs();
        if(gameplayClockRunning())
            delay=std::min<std::uint32_t>(graphicsCadence->pending_ms(now),session->pendingWalkMs(now));
        if(uiClockRunning()){
            const auto next=static_cast<std::uint32_t>(uiCadence->pending_ms(now));
            delay=delay?std::min(*delay,next):next;
        }
        if(panelsTurn()){
            const auto since=now-panelPaint;
            const auto next=since<panelStep?panelStep-since:0u;
            delay=delay?std::min(*delay,next):next;
        }
        return delay;
    }
    // Compose the presented page. `pointer` is the logical pixel under the
    // mouse or finger, if any.
    const ui::Frame& compose(Canvas& canvas,std::optional<ui::Point> pointer) {
        auto model=ui::snapshot(ui,*session,narrow(problem));
        if(!progress || ui.page!=paintedPage) {
            try {progress=session->progressCatalog();}
            catch(const std::exception&) {progress=session->data().catalog();}
        }
        // Resample against the displayed camera, even if a pan happened while
        // the physical mouse was still. The same ordered world hit feeds cursor
        // and release. A HUD panel must not be interpreted as a world target.
        std::optional<ui::Point> pixel;
        if(ui.page==ui::Page::play && paintedPage==ui::Page::play && !ui.confirmation && model.outcome.empty())
            pixel=pointer;
        const auto& previous=screen->frame();
        ui.inventoryHint.sample(previous,session->terminalReport()?std::nullopt:pixel,
                                ui.first,session->sceneSerial(),presentationClockMs());
        if(pixel && !cameraFocus.held() && scenePixels && media &&
           previous.hit(*pixel).command==ui::Command::world){
            try {
                if(const auto world=camera.worldPoint({pixel->x,pixel->y}))
                    model.hoverWorld=media->worldPointerTarget(*world,!ui.selectedItem.empty());
            } catch(const std::exception&) { /* A hover lookup cannot break drawing. */ }
        }
        ui::SpeechText speech;
        speech.measure=[&](const ui::Label& l){return canvas.measure(l);};
        speech.bakeHud=[&](auto& pixels,const auto& labels){canvas.bakeHud(pixels,labels);};
        if(ui.page==ui::Page::play) {
            if(scenePixels && media && !model.lookTarget.empty()){
                if(const auto p=media->worldTextOrigin("woody",camera.adjustment()))
                    model.lookAnchor=ui::Point{p->x,p->y};
            }
            if(const auto* route=session->routeStage();route && scenePixels && route->lesson().mark){
                const auto pan=camera.adjustment();
                const auto& at=*route->lesson().mark;
                model.lessonMark=ui::Point{at.x+pan.x,at.y+pan.y};
            }
            // The HUD owns its own bubble even if no Woody sprite was emitted.
            speech.paint=[&](auto& world,const ui::Label& l){canvas.speech(world,l);};
        }
        if(ui.page!=paintedPage)panelStart=presentationClockMs();
        ui.panelMs=presentationClockMs()-panelStart;
        const auto& frame=screen->render(ui,*progress,model,bgra,speech);
        paintedPage=ui.page;
        canvas.begin(frame.pixels);
        const auto paint=[&](std::size_t from,std::size_t to){
            for(;from<to;++from)canvas.label(frame.labels[from]);
        };
        if(frame.modal && canvas.clipOut(*frame.modal)){
            paint(0,frame.belowModal);
            canvas.unclip();
        }
        if(frame.theater){
            paint(0,frame.theaterFrom);
            if(canvas.clipIn(*frame.theater)){
                paint(frame.theaterFrom,frame.labels.size());
                canvas.unclip();
            }
        }else paint(frame.belowModal,frame.labels.size());
        return frame;
    }
};
} // namespace nfh::rebuild::host
