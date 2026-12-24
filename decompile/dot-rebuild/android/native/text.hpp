#pragma once
#include "../../rebuild_host/host_core.hpp"
#include "../../rebuild_host/text_layout.hpp"
#include <jni.h>
#include <list>
#include <unordered_map>

namespace nfh::android {
namespace ui=nfh::rebuild::ui;
// One line of text as coverage, drawn once by android.graphics and reused.
struct Line {
    int advance=0,height=0;      // GDI extent
    int left=0,top=0,w=0,h=0;    // ink box relative to the pen position
    bool authored=false;         // the face came from the game's own fonts
    std::vector<std::uint8_t> alpha;
};
class Glyphs {
    struct Entry {std::string key;Line line;};
    static constexpr std::size_t limit=3u<<20;
    JNIEnv* env_=nullptr;
    jobject painter_=nullptr;
    jmethodID draw_=nullptr;
    std::list<Entry> order_;
    std::unordered_map<std::string,std::list<Entry>::iterator> index_;
    std::size_t bytes_=0;
public:
    void bind(JNIEnv* env,jobject painter);
    // size>0: em height; size<0: full cell height.
    const Line& get(const std::string& family,int size,bool bold,bool italic,std::wstring_view text);
};
class Canvas final: public nfh::rebuild::host::Canvas {
    Glyphs& glyphs_;
    std::vector<std::uint8_t> buffer_;
    std::vector<std::uint8_t>* target_=&buffer_;
    ui::Box clip_{0,0,ui::width,ui::height};
    std::optional<ui::Box> hole_;
    void put(const Line& line,int x,int y,unsigned rgb,const ui::Box& clip);
    int block(const ui::Label& l,bool paint);
    int speechGlyphs(const ui::Label& l,bool paint);
    void flat(const ui::Label& l);
public:
    explicit Canvas(Glyphs& glyphs):glyphs_(glyphs){}
    std::vector<std::uint8_t>& pixels() noexcept {return buffer_;}
    int measure(const ui::Label& l) override {
        return l.flow==ui::Label::Flow::none?speechGlyphs(l,false):block(l,false);
    }
    void speech(std::vector<std::uint8_t>& world,const ui::Label& l) override;
    void bakeHud(std::vector<std::uint8_t>& pixels,const std::vector<ui::Label>& labels) override;
    void begin(const std::vector<std::uint8_t>& pixels) override;
    bool clipOut(const ui::Box& b) override {hole_=b;return true;}
    bool clipIn(const ui::Box& b) override {clip_=b;return true;}
    void unclip() override {hole_.reset();clip_={0,0,ui::width,ui::height};}
    void label(const ui::Label& l) override;
};
} // namespace nfh::android
