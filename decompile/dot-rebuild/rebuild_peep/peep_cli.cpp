#include "peep_adapter.hpp"

#include <array>
#include <iostream>
#include <string_view>

namespace {
constexpr std::string_view spaces = " \t\r";

void print(const nfh84::peep::Result& r) {
    using nfh84::peep::name;
    std::cout << name(r.status) << '\t' << r.state.state << '\t' << r.state.resume
              << '\t' << r.state.sitIndex << '\t' << r.count << '\n';
    for (const auto& event : r) {
        std::cout << name(event.kind) << '\t' << event.target << '\t' << event.action << '\t'
                  << event.value << '\n';
    }
}
} // namespace

int main(int argc, char** argv) {
    using nfh84::peep::RecipeSet;
    auto recipes = RecipeSet::none;
    if (argc == 2 && std::string_view(argv[1]) == "--recipes=provided-archive")
        recipes = RecipeSet::providedArchive;
    else if (argc == 2 && std::string_view(argv[1]) == "--recipes=guide-projection")
        recipes = RecipeSet::guideProjection;
    else if (argc != 1) {
        std::cerr << "usage: nfh_peep [--recipes=provided-archive|--recipes=guide-projection]\n";
        return 2;
    }
    nfh84::peep::Adapter adapter({}, recipes);
    std::array<char, 256> buf{};
    while (std::cin.getline(buf.data(), static_cast<std::streamsize>(buf.size()))) {
        auto size = static_cast<std::size_t>(std::cin.gcount());
        if (!std::cin.eof()) --size; // getline counts a consumed line separator
        auto line = std::string_view(buf.data(), size);
        const auto first = line.find_first_not_of(spaces);
        if (first == std::string_view::npos || line[first] == '#') continue;
        line.remove_prefix(first);
        if (line.find('\0') != std::string_view::npos) {
            std::cerr << "unexpected NUL in event\n";
            return 2;
        }
        std::array<std::string_view, 3> parts{};
        std::size_t count = 0;
        while (!line.empty() && count < parts.size()) {
            const auto delim = line.find_first_of(spaces);
            parts[count++] = line.substr(0, delim);
            if (delim == std::string_view::npos) { line = {}; break; }
            const auto next = line.find_first_not_of(spaces, delim);
            if (next == std::string_view::npos) { line = {}; break; }
            line.remove_prefix(next);
        }
        if (count < 2 || !line.empty()) {
            std::cerr << "expected: target operation [value]\n";
            return 2;
        }
        print(adapter.handle({parts[0], parts[1], parts[2]}));
        std::cout.flush();
        if (!std::cout) return 2;
    }
    if (!std::cin.eof() || std::cin.bad()) {
        std::cerr << "line too long or input unavailable\n";
        return 2;
    }
}
