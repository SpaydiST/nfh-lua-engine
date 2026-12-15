#include "host_session.hpp"
#include <iostream>

int main(int argc,char** argv){
    if(argc!=2){
        std::cerr<<"Usage: nfh84_inspect DATA_DIRECTORY\n";
        return 2;
    }
    try {
        nfh::rebuild::HostSession host{argv[1]};
        using nfh::rebuild::OpenStage;
        unsigned opened=0,locked=0,failed=0;
        for(const auto& l:host.catalog().levels){
            switch(host.openStage(l.name)){
                case OpenStage::opened:
                    ++opened;std::cout<<l.name<<" rooms="<<host.active()->layout.rooms.size()
                           <<" tricks="<<host.active()->tricks.size()
                           <<" first_observed_room="<<host.observedRoom()->name<<'\n';
                    break;
                case OpenStage::locked:++locked;break;
                default:++failed;std::cerr<<l.name<<": "<<host.lastError()<<'\n';break;
            }
        }
        std::cout<<"INSPECTOR_SUMMARY opened="<<opened<<" locked="<<locked<<" failed="<<failed
                 <<"\nData inspection only; no gameplay.\n";
        return failed?1:0;
    } catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 2;}
}
