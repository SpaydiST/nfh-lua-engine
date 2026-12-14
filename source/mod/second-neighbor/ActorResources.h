#pragma once

// Standard XML is supplied only by the game Loader filesystem.
// No per-actor disk overlays or generated loose XML files.
static Kind resourceKind(const char* path) {
    if(!path)return Kind::Other;
    const char* name=path;
    for(const char* p=path;*p;++p)if(*p=='/'||*p=='\\')name=p+1;
    if(!_stricmp(name,"objects.xml"))return Kind::Objects;
    if(!_stricmp(name,"trigger.xml"))return Kind::Triggers;
    if(!_stricmp(name,"anims.xml"))return Kind::Animations;
    if(!_stricmp(name,"gfxdata.xml"))return Kind::Graphics;
    return Kind::Other;
}
