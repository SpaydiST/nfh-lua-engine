#define UNICODE
#define NOMINMAX
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mferror.h>
#include <wrl/client.h>
#include <cstdio>
#include <vector>
using Microsoft::WRL::ComPtr;
static void need(HRESULT hr){if(FAILED(hr))throw hr;}
int wmain(int count,wchar_t** args) {
    if(count!=5)return 2;
    need(CoInitializeEx(nullptr,COINIT_MULTITHREADED));need(MFStartup(MF_VERSION));
    try {
        const UINT32 width=wcstoul(args[2],nullptr,10),height=wcstoul(args[3],nullptr,10),seconds=wcstoul(args[4],nullptr,10);
        if(!width||!height||width>1920||height>1080||!seconds||seconds>60)return 2;
        ComPtr<IMFSinkWriter> writer;need(MFCreateSinkWriterFromURL(args[1],nullptr,nullptr,&writer));
        ComPtr<IMFMediaType> video;need(MFCreateMediaType(&video));
        need(video->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Video));need(video->SetGUID(MF_MT_SUBTYPE,MFVideoFormat_H264));
        need(video->SetUINT32(MF_MT_AVG_BITRATE,1500000));need(video->SetUINT32(MF_MT_INTERLACE_MODE,MFVideoInterlace_Progressive));
        need(MFSetAttributeSize(video.Get(),MF_MT_FRAME_SIZE,width,height));need(MFSetAttributeRatio(video.Get(),MF_MT_FRAME_RATE,30,1));
        need(MFSetAttributeRatio(video.Get(),MF_MT_PIXEL_ASPECT_RATIO,1,1));DWORD stream=0;need(writer->AddStream(video.Get(),&stream));
        ComPtr<IMFMediaType> input;need(MFCreateMediaType(&input));
        need(input->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Video));need(input->SetGUID(MF_MT_SUBTYPE,MFVideoFormat_RGB32));
        need(input->SetUINT32(MF_MT_INTERLACE_MODE,MFVideoInterlace_Progressive));
        need(MFSetAttributeSize(input.Get(),MF_MT_FRAME_SIZE,width,height));need(MFSetAttributeRatio(input.Get(),MF_MT_FRAME_RATE,30,1));
        need(MFSetAttributeRatio(input.Get(),MF_MT_PIXEL_ASPECT_RATIO,1,1));need(writer->SetInputMediaType(stream,input.Get(),nullptr));
        ComPtr<IMFMediaType> audio;need(MFCreateMediaType(&audio));need(audio->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Audio));
        need(audio->SetGUID(MF_MT_SUBTYPE,MFAudioFormat_AAC));need(audio->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS,2));
        need(audio->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND,48000));need(audio->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE,16));
        need(audio->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND,16000));need(audio->SetUINT32(MF_MT_AAC_PAYLOAD_TYPE,0));
        DWORD sound=0;need(writer->AddStream(audio.Get(),&sound));
        ComPtr<IMFMediaType> audioInput;need(MFCreateMediaType(&audioInput));need(audio->CopyAllItems(audioInput.Get()));
        need(audioInput->SetGUID(MF_MT_SUBTYPE,MFAudioFormat_PCM));need(audioInput->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT,4));
        need(audioInput->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND,48000*4));need(writer->SetInputMediaType(sound,audioInput.Get(),nullptr));
        need(writer->BeginWriting());
        for(UINT32 frame=0;frame<seconds*30;++frame) {
            ComPtr<IMFMediaBuffer> buffer;need(MFCreateMemoryBuffer(width*height*4,&buffer));BYTE* pixels=nullptr;need(buffer->Lock(&pixels,nullptr,nullptr));
            for(UINT32 y=0;y<height;++y)for(UINT32 x=0;x<width;++x) {
                BYTE* pixel=pixels+(y*width+x)*4;
                pixel[0]=static_cast<BYTE>((x+frame*3)%256);pixel[1]=static_cast<BYTE>((y+frame*2)%256);pixel[2]=128;pixel[3]=255;
            }
            need(buffer->Unlock());need(buffer->SetCurrentLength(width*height*4));
            ComPtr<IMFSample> sample;need(MFCreateSample(&sample));need(sample->AddBuffer(buffer.Get()));
            const LONGLONG start=static_cast<LONGLONG>(frame)*10000000/30,end=static_cast<LONGLONG>(frame+1)*10000000/30;
            need(sample->SetSampleTime(start));need(sample->SetSampleDuration(end-start));need(writer->WriteSample(stream,sample.Get()));
            ComPtr<IMFMediaBuffer> silence;need(MFCreateMemoryBuffer(1600*4,&silence));BYTE* bytes=nullptr;need(silence->Lock(&bytes,nullptr,nullptr));
            ZeroMemory(bytes,1600*4);need(silence->Unlock());need(silence->SetCurrentLength(1600*4));
            ComPtr<IMFSample> pcm;need(MFCreateSample(&pcm));need(pcm->AddBuffer(silence.Get()));
            need(pcm->SetSampleTime(start));need(pcm->SetSampleDuration(end-start));need(writer->WriteSample(sound,pcm.Get()));
        }
        need(writer->Finalize());printf("PASS H.264 + silent AAC: %ux%u, %u seconds\n",width,height,seconds);
    } catch(HRESULT hr) {printf("FAIL fixture %08lx\n",static_cast<unsigned long>(hr));return 1;}
    MFShutdown();CoUninitialize();return 0;
}
