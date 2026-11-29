#include "rybinsk/night.hpp"
#include "rybinsk/voice.hpp"

namespace rybinsk {

Night ringNight(const std::vector<Peal>& parts) {
    Night result;

    bool hasLast = false;
    Peal last;

    for (size_t i = 0; i < parts.size(); ++i) {
        if (parts[i].size() == 0) {
            result.fates.push_back(SheetFate::Empty);
        } else if (hasLast && parts[i] == last) {
            result.fates.push_back(SheetFate::Repeat);
        } else {
            hasLast = true;
            last = parts[i];

            Voice voice = voiceOf(parts[i]);
            if (!voice.accepted) {
                result.fates.push_back(SheetFate::Unfit);
            } else {
                result.played += voice.peal;
                result.fates.push_back(SheetFate::Played);
            }
        }
    }

    return result;
}

}  // namespace rybinsk
