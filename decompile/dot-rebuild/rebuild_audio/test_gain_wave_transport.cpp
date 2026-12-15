// Compiles the real GainWave with a deterministic WinMM driver double.
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <iostream>
#include <mutex>
#include <stdexcept>
#include <thread>

using DWORD=std::uint32_t;
using WORD=std::uint16_t;
using DWORD_PTR=std::uintptr_t;
using LPSTR=char*;
struct WAVEHDR {LPSTR lpData{};DWORD dwBufferLength{};std::atomic<DWORD> dwFlags{0};};
struct WAVEFORMATEX {WORD wFormatTag{},nChannels{};DWORD nSamplesPerSec{},nAvgBytesPerSec{};WORD nBlockAlign{},wBitsPerSample{};};
struct MMTIME {unsigned wType; union Time {DWORD sample,cb,ms;} u;};
struct Event {std::mutex lock;std::condition_variable cv;bool signal=false;};
struct Device {
    Event* event=nullptr;
    unsigned rate=0;
    bool paused=false;
    DWORD frames=0;
    unsigned stride=0;
    std::deque<WAVEHDR*> queue;
};
using HANDLE=Event*;
using HWAVEOUT=Device*;
constexpr DWORD CALLBACK_NULL=0,CALLBACK_EVENT=0x50000,WAVE_MAPPER=0xffffffff;
constexpr DWORD MMSYSERR_NOERROR=0,MMSYSERR_INVALPARAM=11,MMSYSERR_INVALFLAG=10;
constexpr DWORD MMSYSERR_NOTSUPPORTED=8, WAVERR_BADFORMAT=32;
constexpr DWORD WHDR_DONE=1,WAIT_OBJECT_0=0,WAIT_TIMEOUT=258,INFINITE=0xffffffff;
constexpr unsigned TIME_SAMPLES=2,TIME_BYTES=4,TIME_MS=1,WAVE_FORMAT_PCM=1;
constexpr bool FALSE=false;
#define CHECK(test) do{if(!(test))throw std::runtime_error(#test);}while(false)

static std::mutex driver;
static HWAVEOUT current=nullptr;
static bool rejectEvent=false, forceStereo48=false, rejectPosition=false, rejectWrite=false;
static unsigned recycled=0,resets=0,pausedWake=0,bytesSubmitted=0;
static bool signalRead=false;
static std::uint8_t firstBlock[4]{};
static HANDLE CreateEventW(void*,bool,bool,void*) {return new Event;}
static bool SetEvent(HANDLE e) {
    std::lock_guard<std::mutex> l(e->lock);
    e->signal=true;
    e->cv.notify_all();
    return true;
}
static bool ResetEvent(HANDLE e) {std::lock_guard<std::mutex> l(e->lock);e->signal=false;return true;}
static bool CloseHandle(HANDLE e){delete e;return true;}
static DWORD WaitForSingleObject(HANDLE e,DWORD ms) {
    std::unique_lock<std::mutex> l(e->lock);
    const auto signaled=[&]{return e->signal;};
    if(ms==INFINITE)e->cv.wait(l,signaled);
    else if(!e->cv.wait_for(l,std::chrono::milliseconds(ms),signaled))return WAIT_TIMEOUT;
    e->signal=false;
    l.unlock();
    std::lock_guard<std::mutex> d(driver);
    if(signalRead && current && current->paused)++pausedWake;
    return WAIT_OBJECT_0;
}
static DWORD waveOutOpen(HWAVEOUT* d,DWORD mapper,const WAVEFORMATEX* f,DWORD_PTR callback,DWORD,DWORD flags) {
    std::lock_guard<std::mutex> lock(driver);
    if(mapper!=WAVE_MAPPER || f->nAvgBytesPerSec!=f->nBlockAlign*f->nSamplesPerSec)return MMSYSERR_INVALPARAM;
    if(flags==CALLBACK_EVENT && rejectEvent)return MMSYSERR_INVALFLAG;
    if(forceStereo48 && (f->nSamplesPerSec!=48000u || f->nChannels!=2u || f->wBitsPerSample!=16u))
        return WAVERR_BADFORMAT;
    *d=current=new Device;
    (*d)->event=reinterpret_cast<Event*>(callback);
    (*d)->rate=f->nSamplesPerSec;
    (*d)->stride=f->nBlockAlign;
    return MMSYSERR_NOERROR;
}
static DWORD waveOutPause(HWAVEOUT d){std::lock_guard<std::mutex> l(driver);d->paused=true;return MMSYSERR_NOERROR;}
static DWORD waveOutRestart(HWAVEOUT d){std::lock_guard<std::mutex> l(driver);d->paused=false;return MMSYSERR_NOERROR;}
static DWORD waveOutPrepareHeader(HWAVEOUT,WAVEHDR*,unsigned){return MMSYSERR_NOERROR;}
static DWORD waveOutUnprepareHeader(HWAVEOUT d,WAVEHDR*,unsigned) {
    std::lock_guard<std::mutex> l(driver);
    if(!d->queue.empty())std::terminate();
    return MMSYSERR_NOERROR;
}
static DWORD waveOutWrite(HWAVEOUT d,WAVEHDR* h,unsigned) {
    std::lock_guard<std::mutex> l(driver);
    if(rejectWrite)return MMSYSERR_INVALPARAM;
    if(h->dwFlags&WHDR_DONE)++recycled;
    h->dwFlags=0;
    if(!bytesSubmitted && h->dwBufferLength>=4){
        for(unsigned i=0;i<4;++i)firstBlock[i]=static_cast<std::uint8_t>(h->lpData[i]);
    }
    bytesSubmitted+=h->dwBufferLength;
    d->queue.push_back(h);
    return MMSYSERR_NOERROR;
}
static void complete(bool notify) {
    std::lock_guard<std::mutex> l(driver);
    auto* h=current->queue.front();current->queue.pop_front();
    current->frames+=h->dwBufferLength/current->stride;
    h->dwFlags=WHDR_DONE;
    if(notify && current->event)(void)SetEvent(current->event);
}
static DWORD waveOutReset(HWAVEOUT d){
    std::lock_guard<std::mutex> l(driver);
    ++resets;
    for(auto* h:d->queue)h->dwFlags=WHDR_DONE;
    d->queue.clear();d->frames=0;
    if(d->event)(void)SetEvent(d->event);
    return MMSYSERR_NOERROR;
}
static DWORD waveOutGetPosition(HWAVEOUT d,MMTIME* p,unsigned) {
    std::lock_guard<std::mutex> l(driver);
    if(rejectPosition)return MMSYSERR_NOTSUPPORTED;
    p->wType=TIME_BYTES;
    p->u.cb=d->frames*d->stride;
    return MMSYSERR_NOERROR;
}
static DWORD waveOutClose(HWAVEOUT d){
    std::lock_guard<std::mutex> l(driver);
    if(d==current)current=nullptr;
    delete d;
    return MMSYSERR_NOERROR;
}

#define NFH_AUDIO_TEST_WINMM
#include "gain_wave.hpp"

namespace {
using nfh::b84::audio::detail::GainWave;
using nfh::b84::scene_render::PcmCue;
using namespace std::chrono_literals;

template<class Predicate> void waitFor(Predicate p) {
    const auto end=std::chrono::steady_clock::now()+2s;
    while(!p()){
        CHECK(std::chrono::steady_clock::now()<end);
        std::this_thread::sleep_for(1ms);
    }
}
unsigned queued() {
    std::lock_guard<std::mutex> l(driver);
    return static_cast<unsigned>(current->queue.size());
}

void callbackWhilePaused() {
    const PcmCue cue{nfh::bnd::Bytes(48000u*4u,91),{2,16,48000,0,48000u*4u,48000}};
    GainWave voice;
    CHECK(voice.open({&cue},10000,false));
    CHECK(voice.setPaused(true));
    auto n=queued();
    CHECK(n>0);
    unsigned before;
    {
        std::lock_guard<std::mutex> l(driver);
        signalRead=true;
        before=pausedWake;
    }
    for(;n;--n)complete(true);
    waitFor([&]{std::lock_guard<std::mutex> l(driver);return pausedWake>before;});
    std::this_thread::sleep_for(30ms);
    CHECK(queued()==0);
    CHECK(voice.setPaused(false) && queued()>0 && !voice.done());
    {
        std::lock_guard<std::mutex> l(driver);
        signalRead=false;
    }
}
void endWhilePaused() {
    const PcmCue cue{nfh::bnd::Bytes(4u,91),{2,16,48000,0,4u,1}};
    GainWave voice;
    CHECK(voice.open({&cue},10000,false) && queued()==1);
    CHECK(voice.setPaused(true));
    complete(true);
    CHECK(!voice.setPaused(false) && voice.done());
}
void unsupportedPausedCursor() {
    const PcmCue cue{nfh::bnd::Bytes(8000u,91),{1,8,8000,0,8000,8000}};
    GainWave voice;
    CHECK(voice.open({&cue},10000,false) && voice.setPaused(true));
    rejectPosition=true;
    voice.setGain(0);
    CHECK(voice.setPaused(false) && !voice.done());
    rejectPosition=false;
}
void formatAndNotifyFallbacks() {
    forceStereo48=rejectEvent=true;
    bytesSubmitted=0;
    const PcmCue cue{nfh::bnd::Bytes(8001,144),{1,8,8000,0,8001,8001}};
    GainWave voice;
    CHECK(voice.open({&cue},5000,false));
    CHECK(firstBlock[0]==0 && firstBlock[1]==8 && firstBlock[2]==0 && firstBlock[3]==8);
    unsigned total=0;
    while(!voice.done()){
        if(!queued()){
            waitFor([&]{return queued()>0 || voice.done();});
            continue;
        }
        complete(false);
        ++total;
        CHECK(total<=100);
    }
    CHECK(voice.position()==8001u && bytesSubmitted==8001u*6u*4u);
    rejectEvent=forceStereo48=false;
}
void lostWrite() {
    const PcmCue cue{nfh::bnd::Bytes(8000u,91),{1,8,8000,0,8000,8000}};
    GainWave voice;
    CHECK(voice.open({&cue},10000,false));
    {std::lock_guard<std::mutex> l(driver);rejectWrite=true;}
    complete(false); // Missing callback still must not strand the voice.
    waitFor([&]{return voice.done();});
    {std::lock_guard<std::mutex> l(driver);rejectWrite=false;}
}
}
int main() {
    try {
        callbackWhilePaused();
        endWhilePaused();
        unsupportedPausedCursor();
        formatAndNotifyFallbacks();
        lostWrite();
        std::cout<<"WINMM_TRANSPORT_OK late_done=1 natural_end=1 unsupported_cursor=1 native_format=1 pcm_fallback=1 null_callback=1 missed_event=1 write_loss=1\n";
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
