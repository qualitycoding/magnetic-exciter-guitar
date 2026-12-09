// MIDI-to-string allocation (D-018, A-023): among the strings that can play the note (fret 0..24) the free string
// giving the lowest fret (first-position fingering); if every capable string is busy, the capable string with the
// oldest note is stolen. Tested by T-CORE-055.
#include <cmath>

#include "mxg/engine.h"

namespace mxg {
namespace {
int openNote(const StringSpec& s) { return static_cast<int>(std::lround(69.0 + 12.0 * std::log2(s.fOpen / 440.0))); }
}  // namespace

std::optional<StringFret> allocateString(Instrument inst, int midiNote, std::span<const int> busy) {
    const auto ss = strings(inst);
    int best = -1, bestFret = 1 << 20, steal = -1, stealAge = 1 << 30;
    for (std::size_t i = 0; i < ss.size(); ++i) {
        const int fret = midiNote - openNote(ss[i]);
        if (fret < 0 || fret > 24) continue;
        const int age = i < busy.size() ? busy[i] : -1;
        if (age < 0) {
            if (fret < bestFret) { bestFret = fret; best = static_cast<int>(i); }
        } else if (age < stealAge) {
            stealAge = age;
            steal = static_cast<int>(i);
        }
    }
    if (best >= 0) return StringFret{best, bestFret};
    if (steal >= 0) return StringFret{steal, midiNote - openNote(ss[static_cast<std::size_t>(steal)])};
    return std::nullopt;
}
}  // namespace mxg
