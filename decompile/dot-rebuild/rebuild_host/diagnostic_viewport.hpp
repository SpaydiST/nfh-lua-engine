#pragma once
#include <cstdint>
#include <optional>

namespace nfh::rebuild {
struct DiagnosticViewport {
    struct Point { int x,y; };
    int left=0,top=0,right=0,bottom=0;
    int source_width=0,source_height=0;

    static DiagnosticViewport fit(int client_width,int client_height,int width,int height) noexcept {
        DiagnosticViewport out{354,196,354,196,width,height};
        if(client_width<=370 || client_height<=206 || width<=0 || height<=0)return out;
        const int room_width=client_width-370,room_height=client_height-206;
        const auto lhs=std::int64_t{room_width}*height;
        const auto rhs=std::int64_t{room_height}*width;
        out.right+=lhs<=rhs?room_width:static_cast<int>(rhs/height);
        out.bottom+=lhs<=rhs?static_cast<int>(lhs/width):room_height;
        return out;
    }
    std::optional<Point> map(int x,int y) const noexcept {
        if(x<left || x>=right || y<top || y>=bottom || source_width<=0 || source_height<=0)
            return std::nullopt;
        return Point{
            static_cast<int>((std::int64_t{x-left}*source_width)/(right-left)),
            static_cast<int>((std::int64_t{y-top}*source_height)/(bottom-top))
        };
    }
};
}
