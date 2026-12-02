// A sysfs switch the HAL turns off to save power and gives back as it found it. The value found is
// also kept in a property, which outlives the HAL until reboot (as the kernel's state does): a HAL
// that died while saving finds the real original there instead of reading the 0 it wrote.
#pragma once

#include <optional>
#include <string>
#include <utility>

namespace pc::power {

class SavedKnob {
  public:
    SavedKnob(std::string name, std::string path, std::string originalProp)
        : name_(std::move(name)), path_(std::move(path)), originalProp_(std::move(originalProp)) {}

    // saving: writes 0. Otherwise writes the value found the first time, so a switch that was off
    // stays off. A first call that finds a record of a previous run puts that value back even without
    // saving, since the previous HAL may have died with the knob off. Does nothing when the file is missing, and when the state did not change.
    void apply(bool saving);

  private:
    void findOriginal();
    void recordOriginal();

    std::string name_;
    std::string path_;
    std::string originalProp_;
    std::optional<std::string> original_;
    bool recorded_ = false;  // the property holds the original
    std::optional<bool> applied_;
};

}  // namespace pc::power
