#include "LayerTransform.h"
#include <cstdio>
#include <cstdlib>
using namespace LayerXf;
static int failed;
static void check(bool ok,const char* what) { if(!ok) { std::printf("FAIL %s\n",what);++failed; } }
static bool near(float a,float b,float e=0.001f) { return std::fabs(a-b)<=e; }
int main() {
    const Rect r{100,50,40,20};                       // centre 120, 60
    { Xf t;t.flipX=true;Chain c;c.xf[0]=t;c.count=1;
      const Pt p=forwardChain(c,r,{110,55});
      check(near(p.x,130)&&near(p.y,55),"flip about the picture centre"); }
    { Xf t;t.sx=2;t.sy=2;Chain c;c.xf[0]=t;c.count=1;
      const Box b=bounds(c,r);
      check(b.left==80&&b.right==160&&b.top==40&&b.bottom==80,"scale 2 doubles the box around the centre"); }
    { Xf t;t.rot=90;Chain c;c.xf[0]=t;c.count=1;
      const Pt p=forwardChain(c,r,{140,60});          // right of the centre -> below it (clockwise on screen)
      check(near(p.x,120)&&near(p.y,80),"rotation 90 degrees is clockwise on the screen"); }
    { Xf t;t.sx=1.5f;t.sy=0.5f;t.rot=33;t.flipY=true;Chain c;c.xf[0]=t;c.count=1;
      Pt back{};const Pt q=forwardChain(c,r,{131,57});
      check(inverseChain(c,r,q,back)&&near(back.x,131)&&near(back.y,57),"inverse undoes forward"); }
    { Xf a;a.sx=2;a.sy=2;Xf b;b.pivot=true;b.px=0;b.py=0;b.flipX=true;
      Chain c;c.xf[0]=a;c.xf[1]=b;c.count=2;
      const Pt p=forwardChain(c,r,{130,60});          // scaled about 120,60 -> 140,60, then mirrored about x = 0
      check(near(p.x,-140)&&near(p.y,60),"chain: inner scale, then an outer mirror about a screen point");
      Pt back{};check(inverseChain(c,r,p,back)&&near(back.x,130)&&near(back.y,60),"chain inverse"); }
    { Xf t;t.sx=0;Chain c;c.xf[0]=t;c.count=1;Pt out{};check(!inverseChain(c,r,{1,1},out),"a zero scale cannot be undone"); }
    { const uint32_t white=0xffffffff,clear=0;
      auto fetch=[&](int x,int y)->uint32_t { return (x==0&&y==0)?white:clear; };
      check(sample(0.5f,0.5f,2,2,fetch)==white,"sample at a pixel centre");
      const uint32_t half=sample(1.0f,0.5f,2,2,fetch);   // between pixel 0 and 1: half of white
      check((half>>24)>=127&&(half>>24)<=129,"sample halfway between two pixels");
      check(sample(5.0f,5.0f,2,2,fetch)==0,"outside is transparent"); }
    check(Chain{}.identity()&&!Xf{2,1,0,false,false,false,0,0}.identity(),"identity detection");
    if(failed) { std::printf("%d failed\n",failed);return 1; }
    std::printf("PASS layer transform\n");
    return 0;
}
