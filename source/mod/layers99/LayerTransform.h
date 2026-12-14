#pragma once
// Flip, scale and rotation of one painted picture (a level sprite or a menu element).
// Pure math, no game types: the drawing code calls fetch() through a callback, so the
// tests can run it on small arrays.
//
// One Xf turns a point p (screen pixels) into  c + R(rot) * S * (p - c),  where c is the
// pivot (absolute screen point) or, when none is given, the centre of the picture, S has
// the scale with a negative sign for a flip. A chain is applied first to last (inner to
// outer: a button's own transform first, then its page's).
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace LayerXf {
struct Xf {
    float sx=1.0f,sy=1.0f;     // scale, > 0
    float rot=0.0f;            // degrees, clockwise on the screen
    bool flipX=false,flipY=false;
    bool pivot=false;float px=0.0f,py=0.0f;
    bool identity() const { return sx==1.0f&&sy==1.0f&&rot==0.0f&&!flipX&&!flipY; }
};
constexpr int maxChain=8;
struct Chain { Xf xf[maxChain];int count=0;bool identity() const { for(int i=0;i<count;++i)if(!xf[i].identity())return false;return true; } };
struct Pt { float x,y; };
struct Rect { float left,top,width,height; };      // the picture on the screen
inline float radians(float d) { return d*3.14159265358979f/180.0f; }
inline Pt centre(const Xf& t,const Rect& r) { return t.pivot?Pt{t.px,t.py}:Pt{r.left+r.width*0.5f,r.top+r.height*0.5f}; }
inline Pt forward(const Xf& t,const Rect& r,Pt p) {
    const Pt c=centre(t,r);
    const float x=(p.x-c.x)*t.sx*(t.flipX?-1.0f:1.0f),y=(p.y-c.y)*t.sy*(t.flipY?-1.0f:1.0f);
    const float cs=std::cos(radians(t.rot)),sn=std::sin(radians(t.rot));
    return {c.x+x*cs-y*sn,c.y+x*sn+y*cs};
}
// false when a scale is too small to undo (the picture is a point).
inline bool inverse(const Xf& t,const Rect& r,Pt q,Pt& out) {
    const float ax=t.sx*(t.flipX?-1.0f:1.0f),ay=t.sy*(t.flipY?-1.0f:1.0f);
    if(std::fabs(ax)<1e-4f||std::fabs(ay)<1e-4f)return false;
    const Pt c=centre(t,r);
    const float dx=q.x-c.x,dy=q.y-c.y;
    const float cs=std::cos(radians(t.rot)),sn=std::sin(radians(t.rot));
    out={c.x+(dx*cs+dy*sn)/ax,c.y+(-dx*sn+dy*cs)/ay};
    return true;
}
inline Pt forwardChain(const Chain& c,const Rect& r,Pt p) { for(int i=0;i<c.count;++i)p=forward(c.xf[i],r,p);return p; }
inline bool inverseChain(const Chain& c,const Rect& r,Pt q,Pt& out) {
    for(int i=c.count;i-->0;) { if(!inverse(c.xf[i],r,q,out))return false;q=out; }
    out=q;return true;
}
struct Box { int left,top,right,bottom; };         // pixels, right/bottom exclusive
inline Box bounds(const Chain& c,const Rect& r) {
    const Pt corners[4]={{r.left,r.top},{r.left+r.width,r.top},{r.left,r.top+r.height},{r.left+r.width,r.top+r.height}};
    float x0=1e30f,y0=1e30f,x1=-1e30f,y1=-1e30f;
    for(const Pt& p:corners) { const Pt q=forwardChain(c,r,p);x0=std::min(x0,q.x);y0=std::min(y0,q.y);x1=std::max(x1,q.x);y1=std::max(y1,q.y); }
    return {static_cast<int>(std::floor(x0)),static_cast<int>(std::floor(y0)),static_cast<int>(std::ceil(x1)),static_cast<int>(std::ceil(y1))};
}
// Bilinear sample of a premultiplied ARGB picture of w x h at picture coordinates (u, v), where the
// centre of the pixel (0,0) is (0.5, 0.5). fetch(ix, iy) gives a pixel inside the picture. Pixels outside
// count as transparent. Returns the premultiplied result.
template<class Fetch> inline uint32_t sample(float u,float v,int w,int h,Fetch fetch) {
    const float fu=u-0.5f,fv=v-0.5f;
    const int x0=static_cast<int>(std::floor(fu)),y0=static_cast<int>(std::floor(fv));
    const float tx=fu-x0,ty=fv-y0;
    float acc[4]={0,0,0,0};
    for(int j=0;j<2;++j)for(int i=0;i<2;++i) {
        const int ix=x0+i,iy=y0+j;
        const float weight=(i?tx:1.0f-tx)*(j?ty:1.0f-ty);
        if(weight<=0.0f||ix<0||iy<0||ix>=w||iy>=h)continue;
        const uint32_t p=fetch(ix,iy);
        for(int k=0;k<4;++k)acc[k]+=weight*float((p>>(24-8*k))&255);
    }
    uint32_t out=0;
    for(int k=0;k<4;++k) { const int c=static_cast<int>(acc[k]+0.5f);out|=static_cast<uint32_t>(c>255?255:c)<<(24-8*k); }
    const unsigned a=out>>24;                       // keep it a valid premultiplied pixel
    for(int s=0;s<24;s+=8)if(((out>>s)&255)>a)out=(out&~(255u<<s))|(a<<s);
    return out;
}
}
