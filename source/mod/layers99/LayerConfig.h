#pragma once

#include "BlendModes.h"

#include <array>
#include <string>

namespace LayerConfig {

struct Setting {
    LayerBlend::Mode mode;
    float opacity;
};

using Settings = std::array<Setting, 100>;

// A missing file is optional and succeeds with defaults. Any invalid file
// fails atomically and leaves every layer at the defaults.
bool load(const wchar_t* path, Settings& settings, std::string& error);

} // namespace LayerConfig

