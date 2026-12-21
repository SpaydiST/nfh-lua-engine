#pragma once
#include "../rebuild_jobs/generic_noise.hpp"

namespace nfh::b84::rebuild::sofa {
inline bool attachNoiseWatches(ScriptQueue& queue,std::string_view xml) {
    return attachGenericNoiseWatches(queue,xml);
}
}
