// Standalone parser check: does not load a game, install hooks or send input.
#include "wasd.cpp"
int wmain(int argc,wchar_t** argv){
    if(argc!=2)return 2;
    if(!loadRooms(argv[1]))return 1;
    printf("%zu edges\n",roomEdges.size());return 0;
}
