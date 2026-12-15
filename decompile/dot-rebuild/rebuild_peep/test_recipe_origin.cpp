#include "recipe_fingerprint.hpp"
#include "../rebuild_bnd/bnd.hpp"

#include <iostream>

namespace {
std::string_view view(const nfh::bnd::Bytes& bytes) {
    if (bytes.empty()) return {};
    return {reinterpret_cast<const char*>(bytes.data()), bytes.size()};
}
}

int main(int argc, char** argv) {
    using nfh84::peep::RecipeSet;
    using nfh84::peep::recognizeProvidedRecipeSet;
    if (argc != 2) {
        std::cerr << "usage: test_recipe_origin path/to/gamedata.bnd\n";
        return 2;
    }
    try {
        const auto archive = nfh::bnd::Archive::open(argv[1]);
        const auto combine = archive.read("level_peep/combine.xml");
        auto objects = archive.read("level_peep/objects.xml");
        const auto tricks = archive.read("level_peep/tricks.xml");
        const auto level = archive.read("level_peep/level.xml");
        if (recognizeProvidedRecipeSet(view(combine), view(objects), view(tricks), view(level))
              != RecipeSet::providedArchive) return 1;
        using nfh84::peep::providedRecipeMismatch;
        if(!providedRecipeMismatch(view(combine),view(objects),view(tricks),view(level)).empty())return 1;
        objects[0] ^= 1u; // Same-size mutation in a temporary in-memory copy.
        if (recognizeProvidedRecipeSet(view(combine), view(objects), view(tricks), view(level))
              != RecipeSet::none ||
            providedRecipeMismatch(view(combine),view(objects),view(tricks),view(level))!="level_peep/objects.xml")return 1;
        objects[0] ^= 1u;
        if(providedRecipeMismatch({},view(objects),view(tricks),view(level))!="level_peep/combine.xml" ||
           providedRecipeMismatch(view(combine),view(objects),{},view(level))!="level_peep/tricks.xml" ||
           providedRecipeMismatch(view(combine),view(objects),view(tricks),{})!="level_peep/level.xml")return 1;
        std::cout << "provided archive recognized; changed member rejected\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 2;
    }
}
