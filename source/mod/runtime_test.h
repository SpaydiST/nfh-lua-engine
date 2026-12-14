// Compiled only in an isolated test DLL. Drives the mod's own API on the game
// thread; no Windows key/mouse injection. Escape and menu controls stay usable.
static void testKey(void* self,DWORD vk,bool down){DWORD event[]={down?0u:1u,vk,1};testDispatch=true;key(self,nullptr,event,nullptr);testDispatch=false;}
static void testTap(void* self,DWORD vk){testKey(self,vk,true);testKey(self,vk,false);}
static void testTick(void* self){
    static int phase=0,startX=0,checks=0;
    static DWORD since=0;
    if(!testActive||!foreground()||text(at<void*>(self,0x4c))!=L"level_peep")return;
    DWORD now=GetTickCount();
    if(!since)since=now;
    DWORD elapsed=now-since;
    void* world=at<void*>(self,0x30);
    if(phase==8){ // Resume after allowing at least one paused control frame.
        if(elapsed>350){method<void(__thiscall*)(void*,bool)>(world,0x38)(world,false);phase=9;since=now;}
        return;
    }
    if(!ready(self))return;
    void* name=nullptr;method<void*(__thiscall*)(void*,void**)>(world,0x10)(world,&name);
    void* actor=gfxLookup(at<void*>(self,0x24),0x2b4e0,name);release(name);if(!actor)return;
    void* room=at<void*>(actor,0x2c);if(!room){release(actor);return;}
    auto roomName=text(at<void*>(room,0x1c));int x=at<int>(actor,4);
    auto next=[&](int target){phase=target;since=now;};
    auto check=[&](bool ok,const char* label){log("TEST %s %s room=%ls x=%d\n",ok?"PASS":"FAIL",label,roomName.c_str(),x);checks++;if(!ok){testActive=false;clear();log("TEST COMPLETE FAILED\n");}};
    if(elapsed>16000){check(false,"phase timeout");release(actor);return;}
    switch(phase){
    case 0:
        // Get away from the neighbor using normal navigation.
        if(elapsed>250){testTap(self,'S');next(1);}break;
    case 1:
        if(roomName==L"anc2"&&abs(x-310)<12&&at<int>(actor,8)==420){check(true,"S crosses lir to anc2");startX=x;testTap(self,'A');next(2);}break;
    case 2:
        if(elapsed>1000){check(x<startX-24,"A moves Woody left");if(testActive){startX=x;testTap(self,'D');next(3);}}break;
    case 3:
        if(elapsed>1000){check(x>startX+24,"D moves Woody right");if(testActive){testKey(self,'D',true);next(4);}}break;
    case 4:
        if(elapsed>800){startX=x;testTap(self,VK_F8);testKey(self,'D',false);next(5);}break;
    case 5:
        if(elapsed>750){check(abs(x-startX)<=16,"F8 stops held movement");if(testActive){startX=x;testTap(self,'D');next(6);}}break;
    case 6:
        if(elapsed>750){check(x==startX,"disabled WASD ignores D");if(testActive){testTap(self,VK_F8);testKey(self,'A',true);next(7);}}break;
    case 7:
        if(elapsed>800){startX=x;method<void(__thiscall*)(void*,bool)>(world,0x38)(world,true);testKey(self,'A',false);next(8);}break;
    case 9:
        if(elapsed>750){check(abs(x-startX)<=16,"pause and release stops held movement");if(testActive){testTap(self,'W');next(10);}}break;
    case 10:
        if(roomName!=L"anc2"&&at<int>(actor,8)==420&&elapsed>6500){check(roomName==L"kit"||roomName==L"lir","W crosses to upper room");if(testActive){testTap(self,'S');next(11);}}break;
    case 11:
        if(roomName==L"anc2"&&abs(x-310)<12&&at<int>(actor,8)==420){check(true,"S returns through door");testActive=false;clear();log("TEST COMPLETE PASSED checks=%d\n",checks);}break;
    }
    release(actor);
}
