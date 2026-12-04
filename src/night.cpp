#include "rybinsk/night.hpp"

#include "rybinsk/voice.hpp"

namespace rybinsk {

Night ringNight(const std::vector<Peal>& parts) {
    Night night;
    night.fates.reserve(parts.size());

    Peal previous;
    bool havePrevious = false;

    for (const Peal& sheet : parts) {
        if (sheet.size() == 0) {
            night.fates.push_back(SheetFate::Empty);
            continue;  // empty sheets do not erase the previous nonempty sheet
        }

        if (havePrevious && sheet == previous) {
            night.fates.push_back(SheetFate::Repeat);
            continue;
        }

        previous = sheet;  // remember it whether it is played or rejected
        havePrevious = true;

        Voice voice = voiceOf(sheet);
        if (!voice.accepted) {
            night.fates.push_back(SheetFate::Unfit);
        } else {
            night.fates.push_back(SheetFate::Played);
            night.played += voice.peal;
        }
    }
    return night;
}

}  // namespace rybinsk
