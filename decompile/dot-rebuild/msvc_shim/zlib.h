#pragma once
// The rebuilt loader needs only raw inflate and crc32. MSVC builds take both
// from the miniz copy that the mods already vendor, so no external zlib is used.
#include "../../../source/mod/vendor/miniz/miniz.h"
