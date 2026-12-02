#include "SavedKnob.h"

#include "Sysfs.h"

#include <android-base/logging.h>
#include <android-base/properties.h>

namespace pc::power {

void SavedKnob::apply(bool saving) {
    if (applied_ == saving || !exists(path_)) return;
    if (!original_) findOriginal();
    const std::string target = saving ? "0" : *original_;
    // Nothing to undo when the value was never changed, by this run or by one that died.
    if (!saving && !applied_ && !recorded_) {
        applied_ = saving;
        return;
    }
    // Recorded just before the first write of ours, so the record is never a value we wrote.
    if (saving && !recorded_) recordOriginal();
    LOG(INFO) << name_ << " " << target;
    writeValue(path_, target);
    applied_ = saving;
}

// The record of an earlier run wins; without one, the value read now is the one to give back, as
// nothing of ours has been written yet.
void SavedKnob::findOriginal() {
    const std::string recorded = android::base::GetProperty(originalProp_, "");
    recorded_ = !recorded.empty();
    original_ = recorded_ ? recorded : readValue(path_);
}

void SavedKnob::recordOriginal() {
    android::base::SetProperty(originalProp_, *original_);
    recorded_ = true;
}

}  // namespace pc::power
