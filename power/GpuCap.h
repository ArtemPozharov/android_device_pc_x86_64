// Caps the Intel GPU's top frequency while saving power. Ideas from the CapivaOS phase 1 policy
// package shared on Reddit.
#pragma once

#include <map>
#include <string>

namespace pc::power {

// Log tag, for `logcat -s PowerPcGpuCap`.
constexpr char kGpuCapTag[] = "PowerPcGpuCap";

class GpuCap {
  public:
    // Caps every Intel GPU's maximum frequency to percent of its factory maximum (RP0; the value found
    // when the GPU has none), 100 gives that maximum back, never below its minimum. Returns what is in effect as "card0:i915:75" for each
    // GPU, comma separated; empty without an Intel GPU whose frequency can be set.
    std::string apply(int percent);

    // Gives every maximum back.
    void restore();

  private:
    std::map<std::string, int> references_;  // maxPath -> RP0, or the first value seen without one
};

}  // namespace pc::power
