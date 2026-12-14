#pragma once
// Per-object effects drawn inside the game's own layer pass (Render::renderLayers):
// alpha, colour multiply / add (tint) and a blend mode for one named object.
// Included inside namespace Layers99, before LayerRenderer.h.
//
// Identity: the painter of a frame does not know which scene object it draws
// (its field [1] is the drawing context), so the layer loop marks the object
// before each drawObject call (Effects::current) and the painter hook applies
// the effect to every paint of that object. Objects are found by name in the
// scene registry (engine+4, GFX lookup 0x2b980 [78: 0x2b4e0]) with a game string
// made once per effect (game 0x413f70 [78: 0x412db0]); the pointer is only
// compared, never kept alive, and is looked up again after the engine clears.
namespace Effects {
// A crop shows only part of a picture. Coordinates are in the picture's own pixels, (0,0) = its
// top-left. kind: 0 none; 1 rectangle p = x y w h; 2 circle p = cx cy radius inner (cx<-1e8 or
// radius<=0 = the picture's centre / half its short side; inner > 0 leaves a ring);
// 3 reveal p = side(0 bottom,1 top,2 left,3 right) fraction (a liquid level rising from that side);
// 4 sweep p = fraction startDegrees clockwise(1/0) (a clock hand wiping round the centre).
// invert keeps what the crop would have hidden (kinds 1 and 2).
struct Crop {
    int kind=0; float p[4]={0,0,0,0}; bool invert=false;
    bool inside(int lx,int ly,int w,int h) const {
        switch(kind) {
        case 1: { const bool in=lx>=p[0]&&ly>=p[1]&&lx<p[0]+p[2]&&ly<p[1]+p[3]; return in!=invert; }
        case 2: {
            const float cx=p[0]<-1e8f?w*0.5f:p[0],cy=p[1]<-1e8f?h*0.5f:p[1];
            const float r=p[2]<=0.0f?(w<h?w:h)*0.5f:p[2];
            const float dx=lx+0.5f-cx,dy=ly+0.5f-cy,d2=dx*dx+dy*dy;
            const bool in=d2<=r*r&&(p[3]<=0.0f||d2>=p[3]*p[3]);
            return in!=invert;
        }
        case 3: {
            const float f=p[1]<0.0f?0.0f:p[1]>1.0f?1.0f:p[1];
            switch(int(p[0])) {
            case 0: return ly>=h-h*f;            // rises from the bottom
            case 1: return ly<h*f;
            case 2: return lx<w*f;
            default: return lx>=w-w*f;
            }
        }
        case 4: {
            const float f=p[0]<0.0f?0.0f:p[0]>1.0f?1.0f:p[0];
            if(f>=1.0f)return true;
            if(f<=0.0f)return false;
            const float dx=lx+0.5f-w*0.5f,dy=ly+0.5f-h*0.5f;
            float a=std::atan2(dx,-dy)*(180.0f/3.14159265f);        // 0 = up, clockwise
            if(!(p[2]>0.5f))a=-a;
            a-=p[1];
            a=std::fmod(a,360.0f); if(a<0.0f)a+=360.0f;
            return a<f*360.0f;
        }
        default: return true;
        }
    }
};
struct Effect {
    float alpha=1.0f;
    float mul[4]={1.0f,1.0f,1.0f,1.0f};      // r g b a, 0..1 (multiply)
    float add[3]={0.0f,0.0f,0.0f};           // r g b, 0..1 (added, then clamped)
    LayerBlend::Mode blend=LayerBlend::Mode::Normal;
    // integer forms used per pixel
    unsigned m[3]={256,256,256}, k=256, plus[3]={0,0,0};
    bool identity=true;
    Crop crop;
    LayerXf::Chain xf;                        // flip / scale / rotation, applied in effectDraw
    void prepare() {
        auto clamp=[](float v,float lo,float hi){ return v<lo?lo:v>hi?hi:v; };
        alpha=clamp(alpha,0.0f,1.0f);
        for(auto& v:mul)v=clamp(v,0.0f,4.0f);
        for(auto& v:add)v=clamp(v,0.0f,1.0f);
        for(int i=0;i<3;++i) { m[i]=unsigned(mul[i]*256.0f+0.5f); plus[i]=unsigned(add[i]*255.0f+0.5f); }
        k=unsigned(clamp(mul[3],0.0f,1.0f)*alpha*256.0f+0.5f);
        identity=crop.kind==0&&xf.identity()&&k==256&&m[0]==256&&m[1]==256&&m[2]==256&&!plus[0]&&!plus[1]&&!plus[2];
    }
    // Premultiplied ARGB in, premultiplied ARGB out (rgb never above alpha).
    uint32_t apply(uint32_t p) const {
        unsigned a=p>>24;
        if(!a)return 0;
        unsigned c[3];
        for(int i=0;i<3;++i) {
            unsigned v=(((p>>(16-8*i))&255)*m[i]+128)>>8;
            v+=(plus[i]*a+127)/255;
            c[i]=v>a?a:v;
        }
        const unsigned na=(a*k+128)>>8;
        if(!na)return 0;
        uint32_t out=na<<24;
        for(int i=0;i<3;++i) { unsigned v=(c[i]*k+128)>>8; out|=(v>na?na:v)<<(16-8*i); }
        return out;
    }
};
struct Entry { std::wstring name; Effect fx; void* nameString=nullptr; void* object=nullptr; void* engine=nullptr; int reported=0; bool drawn=false; };
static std::vector<Entry> table;
static thread_local const Effect* current;
static thread_local void* currentObject;
static bool any() { return !table.empty(); }
using MakeString=void** (__cdecl*)(void**,const wchar_t*);
static BYTE* gameImage;                      // set when the painter hooks install
static void dropString(Entry& e) {
    if(e.nameString) { reinterpret_cast<Unary>((*static_cast<void***>(e.nameString))[1])(e.nameString); e.nameString=nullptr; }
}
static bool set(const std::wstring& name,const Effect& fx) {
    if(name.empty()||name.size()>128)return false;
    for(auto& e:table)if(e.name==name) { const Crop keep=e.fx.crop;const LayerXf::Chain keepXf=e.fx.xf;e.fx=fx;if(!fx.crop.kind)e.fx.crop=keep;if(!fx.xf.count)e.fx.xf=keepXf;e.fx.prepare();return true; }   // a crop and a transform survive effect changes
    if(table.size()>=64||!gameImage)return false;
    Entry e;e.name=name;e.fx=fx;e.fx.prepare();
    reinterpret_cast<MakeString>(gameImage+A->gameString)(&e.nameString,name.c_str());
    if(!e.nameString)return false;
    table.push_back(std::move(e));
    return true;
}
static bool clear(const wchar_t* name) {
    bool found=false;
    for(size_t i=table.size();i--;)
        if(!name||table[i].name==name) { dropString(table[i]);table.erase(table.begin()+i);found=true; }
    return found;
}
// The engine dropped its objects (clear/release): find them again next frame.
static void forget(void* engine) { for(auto& e:table)if(!engine||e.engine==engine) { e.object=nullptr;e.engine=nullptr; } }
// Once per frame, before the layer pass.
static void resolve(void* engine) {
    for(auto& e:table) {
        if(e.engine==engine&&e.object)continue;
        void* found=nullptr;
        reinterpret_cast<Lookup>(base+A->lookup)(static_cast<void**>(engine)[1],&found,e.nameString);
        if(found) reinterpret_cast<Unary>((*static_cast<void***>(found))[1])(found);   // compared only
        if(found!=e.object||e.reported<1) {
            if(e.reported<4) {
                ++e.reported;
                char line[200];std::string n;for(wchar_t c:e.name)n+=c<128?char(c):'?';
                sprintf_s(line,"EFFECT OBJECT %s: %s (%p).",n.c_str(),found?"found in the scene":"not in the scene registry",found);
                log(line);
            }
        }
        e.object=found;e.engine=found?engine:nullptr;
    }
}
static const Effect* forObject(void* object) {
    for(const auto& e:table)if(e.object==object)return &e.fx;
    return nullptr;
}
// Once per effect: the layer pass met its object.
static void noteDrawn(void* object,int bucket) {
    for(auto& e:table)if(e.object==object&&!e.drawn) {
        e.drawn=true;
        char line[200];std::string n;for(wchar_t c:e.name)n+=c<128?char(c):'?';
        sprintf_s(line,"EFFECT DRAW %s: met in layer bucket %d (alpha %.2f).",n.c_str(),bucket,e.fx.alpha);
        log(line);
    }
}
}
// Script camera. The scene's scroll offset is engine+0x6c/+0x70 (ints, <= 0; screen =
// world + offset), clamped to [800-W,0] x [512-H,0] with the level size at +0xa0/+0xa4.
// The scene's own stepper (in update) moves it by edge scrolling, keys and slides; the
// layer pass runs after that and before any drawing, so a held offset written there
// wins on every frame. Shake only shifts the drawing and is undone after the pass.
namespace Camera {
static void* scene;                  // the level scene this applies to (from ScriptEngine)
static bool held;
static int x,y;                      // held offset
static int shake;                    // amplitude in pixels
static DWORD shakeStart,shakeLength;
static void clampTo(void* engine,int& cx,int& cy) {
    const int w=*reinterpret_cast<int*>(static_cast<BYTE*>(engine)+0xa0),h=*reinterpret_cast<int*>(static_cast<BYTE*>(engine)+0xa4);
    const int minX=w>800?800-w:0,minY=h>512?512-h:0;
    cx=cx>0?0:cx<minX?minX:cx; cy=cy>0?0:cy<minY?minY:cy;
}
static int* offset(void* engine) { return reinterpret_cast<int*>(static_cast<BYTE*>(engine)+0x6c); }
// Before the layer pass: apply the hold; returns the draw-only shake to add.
static POINT beforePass(void* engine) {
    POINT jolt{0,0};
    if(!scene||engine!=scene)return jolt;
    if(held) {
        int cx=x,cy=y;clampTo(engine,cx,cy);
        offset(engine)[0]=cx;offset(engine)[1]=cy;
        int* target=reinterpret_cast<int*>(static_cast<BYTE*>(engine)+0x64);
        target[0]=target[1]=1;                                     // no native slide
        int* velocity=reinterpret_cast<int*>(static_cast<BYTE*>(engine)+0x7c);
        velocity[0]=velocity[1]=0;
    }
    if(shake>0) {
        const DWORD gone=GetTickCount()-shakeStart;
        if(gone>=shakeLength) shake=0;
        else {
            const float left=1.0f-float(gone)/float(shakeLength);   // fades out
            const int a=int(shake*left+0.5f);
            if(a>0) { const DWORD r=GetTickCount()*2654435761u; jolt.x=int(r>>16)%(2*a+1)-a; jolt.y=int(r>>8&0xffff)%(2*a+1)-a; }
        }
    }
    return jolt;
}
}
namespace Effects {
struct NodeScope {
    NodeScope(void* object) { current=object?forObject(object):nullptr; currentObject=object; }
    ~NodeScope() { current=nullptr; currentObject=nullptr; }
};
}
