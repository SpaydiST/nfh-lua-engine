#include "text.hpp"
#include <algorithm>

namespace nfh::android {
namespace {
using nfh::rebuild::utf::wide;
using nfh::rebuild::utf::narrow;
constexpr auto systemFace="";
jstring javaText(JNIEnv* env,std::wstring_view s) {
    // NewStringUTF takes "modified" UTF-8, so build UTF-16 here.
    std::u16string out;
    out.reserve(s.size());
    for(const auto wc:s){
        const auto c=static_cast<std::uint32_t>(wc);
        if(c<0x10000)out.push_back(static_cast<char16_t>(c));
        else{
            out.push_back(static_cast<char16_t>(0xd800+((c-0x10000)>>10)));
            out.push_back(static_cast<char16_t>(0xdc00+((c-0x10000)&0x3ff)));
        }
    }
    return env->NewString(reinterpret_cast<const jchar*>(out.data()),static_cast<jsize>(out.size()));
}
}
void Glyphs::bind(JNIEnv* env,jobject painter) {
    env_=env;
    painter_=painter;
    const auto type=env->GetObjectClass(painter);
    draw_=env->GetMethodID(type,"draw","(Ljava/lang/String;IZZLjava/lang/String;[I)[B");
    env->DeleteLocalRef(type);
}
const Line& Glyphs::get(const std::string& family,int size,bool bold,bool italic,std::wstring_view text) {
    auto key=family+'\n'+std::to_string(size)+(bold?'b':'-')+(italic?'i':'-')+narrow(text);
    if(const auto hit=index_.find(key);hit!=index_.end()){
        order_.splice(order_.begin(),order_,hit->second);
        return hit->second->line;
    }
    Line line;
    const auto face=javaText(env_,wide(family)),content=javaText(env_,text);
    const auto box=env_->NewIntArray(7);
    if(face && content && box){
        const auto bytes=static_cast<jbyteArray>(env_->CallObjectMethod(painter_,draw_,face,size,
            static_cast<jboolean>(bold),static_cast<jboolean>(italic),content,box));
        if(env_->ExceptionCheck())env_->ExceptionClear();
        else{
            jint v[7]{};
            env_->GetIntArrayRegion(box,0,7,v);
            line.advance=v[0];line.height=v[1];line.left=v[2];line.top=v[3];line.w=v[4];line.h=v[5];line.authored=v[6]!=0;
            const auto want=static_cast<std::size_t>(std::max(0,line.w))*static_cast<std::size_t>(std::max(0,line.h));
            if(bytes && static_cast<std::size_t>(env_->GetArrayLength(bytes))>=want){
                line.alpha.resize(want);
                env_->GetByteArrayRegion(bytes,0,static_cast<jsize>(want),reinterpret_cast<jbyte*>(line.alpha.data()));
            }else line.w=line.h=0;
        }
        if(bytes)env_->DeleteLocalRef(bytes);
    }
    if(env_->ExceptionCheck())env_->ExceptionClear();
    if(face)env_->DeleteLocalRef(face);
    if(content)env_->DeleteLocalRef(content);
    if(box)env_->DeleteLocalRef(box);
    const auto cost=[](const Entry& e){return e.line.alpha.size()+2*e.key.size()+160;};
    order_.push_front({key,std::move(line)});
    index_.emplace(std::move(key),order_.begin());
    bytes_+=cost(order_.front());
    while(bytes_>limit && order_.size()>1){
        bytes_-=cost(order_.back());
        index_.erase(order_.back().key);
        order_.pop_back();
    }
    return order_.front().line;
}

void Canvas::begin(const std::vector<std::uint8_t>& pixels) {
    buffer_.assign(pixels.begin(),pixels.end());
    target_=&buffer_;
    unclip();
}
void Canvas::put(const Line& line,int x,int y,unsigned rgb,const ui::Box& box) {
    x+=line.left;y+=line.top;
    const int rows=static_cast<int>(target_->size()/(ui::width*4u));
    const int x0=std::max({x,box.x,clip_.x,0}),y0=std::max({y,box.y,clip_.y,0});
    const int x1=std::min({x+line.w,box.x+box.w,clip_.x+clip_.w,ui::width});
    const int y1=std::min({y+line.h,box.y+box.h,clip_.y+clip_.h,rows});
    const int color[3]={static_cast<int>(rgb&255),static_cast<int>((rgb>>8)&255),static_cast<int>((rgb>>16)&255)};
    for(int row=y0;row<y1;++row){
        auto* out=target_->data()+(static_cast<std::size_t>(row)*ui::width+static_cast<std::size_t>(std::max(x0,0)))*4;
        const auto* a=line.alpha.data()+static_cast<std::size_t>(row-y)*static_cast<std::size_t>(line.w)+(x0-x);
        for(int col=x0;col<x1;++col,out+=4,++a){
            if(!*a || (hole_ && hole_->contains({col,row})))continue;
            for(int c=0;c<3;++c)out[c]=static_cast<std::uint8_t>(out[c]+(color[c]-out[c])*(*a)/255);
        }
    }
}
namespace {
const ui::Box everywhere{-100000,-100000,200000,200000};
// DrawText's word wrap: greedy, a word longer than the box is not split.
std::vector<std::wstring> words(std::wstring_view in,int width,const std::function<int(std::wstring_view)>& measure) {
    std::vector<std::wstring> out;
    std::size_t start=0;
    while(start<=in.size()){
        auto hard=std::min(in.find(L'\n',start),in.size());
        auto line=in.substr(start,hard-start);
        if(!line.empty() && line.back()==L'\r')line.remove_suffix(1);
        while(measure(line)>width){
            auto cut=std::wstring_view::npos;
            for(std::size_t p=line.find(L' ');p!=std::wstring_view::npos;p=line.find(L' ',p+1)){
                if(cut!=std::wstring_view::npos && measure(line.substr(0,p))>width)break;
                cut=p;
            }
            if(cut==std::wstring_view::npos)break;
            out.emplace_back(line.substr(0,cut));
            line.remove_prefix(std::min(line.find_first_not_of(L' ',cut),line.size()));
        }
        out.emplace_back(line);
        if(hard==in.size())break;
        start=hard+1;
    }
    return out;
}
}
// The authored dialog blocks; see textBlock in HostWin32.cpp.
int Canvas::block(const ui::Label& l,bool paint) {
    using A=ui::Label;
    const auto text=wide(l.text);
    const auto& b=l.bounds;
    for(int size=l.size;;--size){
        bool authored=true;
        const auto extent=[&](std::wstring_view s){
            const auto& line=glyphs_.get(l.family,size,l.bold,l.italic,s.empty()?std::wstring_view{L" "}:s);
            authored=line.authored;
            return nfh::rebuild::text::Size{s.empty()?0:line.advance,line.height};
        };
        const auto rows=nfh::rebuild::text::layout(text,b.w,l.flow==A::Flow::wrap,extent);
        const bool fit=size<=10 || authored || (rows.w<=b.w && (rows.lines.size()==1 || rows.h<=b.h || !paint));
        if(!fit)continue;
        if(paint){
            const auto a=l.align;
            const bool right=a==A::right||a==A::topRight||a==A::bottomRight;
            const bool center=a==A::center||a==A::topCenter||a==A::bottomCenter;
            const bool top=a==A::topLeft||a==A::topCenter||a==A::topRight;
            const bool bottom=a==A::bottomLeft||a==A::bottomCenter||a==A::bottomRight;
            const int y=b.y+(top?0:bottom?b.h-rows.h:(b.h-rows.h)/2);
            for(const auto& row:rows.lines)if(!row.text.empty())
                put(glyphs_.get(l.family,size,l.bold,l.italic,row.text),
                    b.x+(right?b.w-row.w:center?(b.w-row.w)/2:0),y+row.y,l.rgb,everywhere);
        }
        return rows.h;
    }
}
int Canvas::speechGlyphs(const ui::Label& l,bool paint) {
    const auto measure=[&](std::wstring_view s){return glyphs_.get(l.family,l.size,l.bold,l.italic,s).advance;};
    const auto rows=words(wide(l.text),l.bounds.w,measure);
    const int height=glyphs_.get(l.family,l.size,l.bold,l.italic,L" ").height;
    if(paint){
        const ui::Box box{0,std::max(0,l.bounds.y),ui::width,
            std::min(l.bounds.y+l.bounds.h,l.hudBubble?ui::height:ui::worldHeight)-std::max(0,l.bounds.y)};
        int y=l.bounds.y;
        for(const auto& row:rows){
            const auto& line=glyphs_.get(l.family,l.size,l.bold,l.italic,row);
            put(line,l.bounds.x+(l.bounds.w-line.advance)/2,y,0,box);
            y+=height;
        }
    }
    return static_cast<int>(rows.size())*height;
}
void Canvas::flat(const ui::Label& l) {
    using A=ui::Label;
    const auto& b=l.bounds;
    const auto text=wide(l.text);
    if(text.empty())return;
    const bool bold=l.family.empty()?l.size>=17:l.bold;
    if(l.fitCell){
        for(const auto& face:{l.family,std::string(systemFace)})for(int cell=std::min(l.size,b.h-2);cell>=10;--cell){
            const auto& line=glyphs_.get(face,-cell,bold,l.italic,text);
            const int leftInk=std::max(0,-line.left),rightInk=std::max(0,line.left+line.w-line.advance);
            const auto at=l.cellOrigin(line.advance,line.height,leftInk,rightInk);
            if(!at)continue;
            if(l.rgb)for(const auto d:{ui::Point{-1,0},ui::Point{1,0},ui::Point{0,-1},ui::Point{0,1}})
                put(line,at->x+d.x,at->y+d.y,0x0c1508,b); // dark edge against the TV glare
            put(line,at->x,at->y,l.rgb,b);
            return;
        }
    }
    const bool wrap=l.align==A::wrap || l.align==A::wrapCenter;
    for(int size=l.size;size>=10;--size){
        const auto measure=[&](std::wstring_view s){return glyphs_.get(l.family,size,bold,l.italic,s).advance;};
        auto rows=wrap?words(text,b.w,measure):std::vector<std::wstring>{text};
        const int height=glyphs_.get(l.family,size,bold,l.italic,L" ").height;
        int widest=0;
        for(const auto& row:rows)widest=std::max(widest,measure(row));
        const int total=static_cast<int>(rows.size())*height;
        if((widest>b.w || total>b.h) && size>10)continue;
        const auto a=l.align;
        const bool right=a==A::right||a==A::topRight||a==A::bottomRight;
        const bool center=a==A::center||a==A::topCenter||a==A::bottomCenter||a==A::wrapCenter;
        const bool top=wrap||a==A::topLeft||a==A::topCenter||a==A::topRight;
        const bool bottom=a==A::bottomLeft||a==A::bottomCenter||a==A::bottomRight;
        int y=b.y+(top?0:bottom?b.h-total:(b.h-total)/2);
        for(auto& row:rows){
            if(measure(row)>b.w){
                while(row.size()>1 && measure(row+L"\x2026")>b.w)row.pop_back();
                row+=L"\x2026";
            }
            const auto& line=glyphs_.get(l.family,size,bold,l.italic,row);
            put(line,b.x+(right?b.w-line.advance:center?(b.w-line.advance)/2:0),y,l.rgb,b);
            y+=height;
        }
        return;
    }
}
void Canvas::label(const ui::Label& l) {
    if(l.flow!=ui::Label::Flow::none)(void)block(l,true);
    else flat(l);
}
void Canvas::speech(std::vector<std::uint8_t>& world,const ui::Label& l) {
    target_=&world;
    (void)speechGlyphs(l,true);
    target_=&buffer_;
}
void Canvas::bakeHud(std::vector<std::uint8_t>& pixels,const std::vector<ui::Label>& labels) {
    target_=&pixels;
    for(const auto& l:labels)label(l);
    target_=&buffer_;
}
} // namespace nfh::android
