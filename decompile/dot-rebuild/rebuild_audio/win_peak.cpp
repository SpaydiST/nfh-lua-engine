// Print what one process really sends to the default Windows sound device.
//   NFH84-AudioPeak PID SECONDS  ->  "<ms> <peak 0..1>" every 50 ms, "-" while it has no session
// Reads the public session meter only; it neither records sound nor changes a volume.
#include <windows.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <endpointvolume.h>
#include <wrl/client.h>
#include <cstdio>
#include <cstdlib>
using Microsoft::WRL::ComPtr;
int main(int argc,char** argv){
    if(argc!=3)return 2;
    const DWORD pid=std::strtoul(argv[1],nullptr,10),length=1000*std::strtoul(argv[2],nullptr,10);
    if(FAILED(CoInitializeEx(nullptr,COINIT_MULTITHREADED)))return 1;
    ComPtr<IMMDeviceEnumerator> all;ComPtr<IMMDevice> device;ComPtr<IAudioSessionManager2> manager;
    if(FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator),nullptr,CLSCTX_ALL,IID_PPV_ARGS(&all))) ||
       FAILED(all->GetDefaultAudioEndpoint(eRender,eConsole,&device)) ||
       FAILED(device->Activate(__uuidof(IAudioSessionManager2),CLSCTX_ALL,nullptr,&manager))){std::puts("no-device");return 3;}
    const auto begin=GetTickCount();
    for(DWORD now=0;now<length;now=GetTickCount()-begin){
        float peak=-1;int count=0;
        ComPtr<IAudioSessionEnumerator> sessions;
        if(SUCCEEDED(manager->GetSessionEnumerator(&sessions)))sessions->GetCount(&count);
        for(int i=0;i<count;++i){
            ComPtr<IAudioSessionControl> one;ComPtr<IAudioSessionControl2> two;ComPtr<IAudioMeterInformation> meter;
            DWORD owner=0;float value=0;
            if(FAILED(sessions->GetSession(i,&one)) || FAILED(one.As(&two)) || FAILED(two->GetProcessId(&owner)) || owner!=pid ||
               FAILED(one.As(&meter)) || FAILED(meter->GetPeakValue(&value)))continue;
            if(value>peak)peak=value;
        }
        if(peak<0)std::printf("%lu -\n",now);else std::printf("%lu %.4f\n",now,peak);
        std::fflush(stdout);
        Sleep(50);
    }
    return 0;
}
