#include "rybinsk/voice.hpp"

namespace rybinsk {

Voice voiceOf(const Peal& sheet) {
    // First validate the entire sheet. One invalid stroke rejects everything.
    for (int i = 0; i < sheet.size(); ++i) {
        const Stroke stroke = sheet[i];
        const bool validBell = (stroke.bell >= 1 && stroke.bell <= 8);
        const bool validBreath = (stroke.bell == 0 && stroke.beats == 1);
        if (stroke.beats < 1 || (!validBell && !validBreath)) {
            return Voice{false, Peal()};
        }
    }

    // A bell can sound only once until a breath (0,1) resets the echo memory.
    bool heard[9] = {};
    Peal cleaned(sheet.size());
    int outputCount = 0;

    for (int i = 0; i < sheet.size(); ++i) {
        const Stroke stroke = sheet[i];
        if (stroke.bell == 0) {
            cleaned[outputCount++] = stroke;
            for (int bell = 1; bell <= 8; ++bell) heard[bell] = false;
        } else if (!heard[stroke.bell]) {
            cleaned[outputCount++] = stroke;
            heard[stroke.bell] = true;
        }
    }

    // Shrink to the number of strokes kept (using a temporary copy).
    Peal result(outputCount);
    for (int i = 0; i < outputCount; ++i) result[i] = cleaned[i];
    return Voice{true, std::move(result)};
}

}  // namespace rybinsk
