// mxg engine: strings + exciter loops + pickup + output stage. JUCE-free. See plan/DECISIONS.md.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>

#include "mxg/dsp.h"

namespace mxg {

// ---- Parameter table (D-020): the single source of every user-visible parameter -------------
enum class ParamId : int {
    Instrument = 0,      // choice: 0 guitar6, 1 bass4, 2 bass5
    Topology,            // choice: 0 ebow, 1 sustainer (mono capture), 2 poly, 3 lorentz
    Mode,                // choice: 0 normal, 1 harmonic, 2 raw-normal, 3 raw-harmonic
    Drive,               // 0..1, scales electronics gain (D-018)
    Position,            // 0..1 -> EBow centre 0.10..0.45 of the open scale length; mod wheel overrides (D-017, D-018)
    ScaleFactor,         // 0.85..1.15 x the instrument's standard scale; tension retuned to keep pitch (T ~ L^2)
    PickupType,          // choice: 0 single coil (SSL-5), 1 humbucker (SH-2N), 2 rail (STHR-1B)
    PickupPosition,      // m from bridge, 0.02..0.25
    Volume,              // 0..1 (volume pot rotation)
    Tone,                // 0..1 (tone pot rotation; 1 = fully open)
    CoilInductanceScale, // 0.5..2.0 x the pickup type's inductance (A-006)
    CoilCapacitanceScale,// 0.5..3.0 x the pickup type's coil capacitance (A-006)
    DriverBandwidth,     // Hz, 300..20000: drive-coil corner R/(2 pi L) (research document s.2)
    PluckAmount,         // 0..1: optional pick attack at note-on (0 = exciter only)
    Sustain,             // T60 at the fundamental, s, 1..30
    Brightness,          // T60 at 2 kHz, s, 0.1..10
    OutputGain,          // dB, -24..+24
    BendRange,           // semitones, 0..12
    Aperture,            // m, 0.002..0.020 pickup magnetic window width (A-006)
    PluckAngle,          // degrees, 0..90: pluck direction from z (towards the pickups) towards y (D-045)
    Count
};

enum class ParamKind { Continuous, Choice };

struct ParamSpec {
    ParamId id;
    std::string_view key;   // stable identifier used for host automation and state (never renamed)
    std::string_view name;  // display name
    ParamKind kind;
    float min, max, def;
    std::string_view unit;
    std::span<const std::string_view> choices;  // empty for Continuous
};

std::span<const ParamSpec> parameterTable();
const ParamSpec& paramSpec(ParamId id);
// Clamps to [min, max]; NaN -> default; Choice values rounded to the nearest index.
float sanitiseParam(ParamId id, float value);
// Control mappings (D-018): electronics gain from Drive (0 -> 0; 0.6 -> 2000; 2000 x 10^(2 (d - 0.6)) otherwise)
// and EBow centre as a fraction of the open scale length from Position (0.10 + 0.35 p).
double driveGain(float drive);
double positionFraction(float position);

// Parameter state as text: "mxg-state 1\n" then one "key=value" line per parameter in table order.
// parseState accepts only this format: unknown keys are ignored, missing keys keep their defaults,
// malformed lines, NaN/inf, oversize input (> 64 KiB) or a wrong header make it return std::nullopt.
using ParamValues = std::array<float, static_cast<std::size_t>(ParamId::Count)>;
ParamValues defaultParams();
std::string serialiseState(const ParamValues& v);
std::optional<ParamValues> parseState(std::string_view text);

// ---- MIDI-to-string allocation (D-018) --------------------------------------------------------
struct StringFret { int stringIndex; int fret; };
// Among strings that can play the note (fret 0..24), the free string giving the lowest fret (first-position
// fingering); if every capable string is busy, the capable string with the oldest note is stolen.
// Returns nullopt if no string can play the note.
// busy[i] >= 0 is the age rank of string i's note (0 = oldest), -1 = free.
std::optional<StringFret> allocateString(Instrument inst, int midiNote, std::span<const int> busy);

// ---- Engine ----------------------------------------------------------------------------------
struct VoiceView {               // for the editor (read on the message thread from a snapshot, D-021)
    bool sounding;               // the string holds a note (note-on until its release); a releasing string is false (D-021)
    int fret;
    float level;                 // pickup-signal RMS of this string, linear
};
struct EngineView {
    std::array<VoiceView, 6> strings{};
    float exciterFraction = 0.f; // EBow centre / open scale length (D-017)
    int excitedString = -1;
};

class Engine {
public:
    Engine();
    ~Engine();
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    // Not real-time safe. hostRate 22050..192000; internal rate = 2 x host up to 192 kHz, else host rate.
    void prepare(double hostRate, int maxBlock);
    double internalRate() const;
    int latencySamples() const;  // host samples; 16 when oversampling, else 0

    // Real-time safe from here on: no allocation, no locks, no I/O (D-021).
    void setParam(ParamId id, float value);          // sanitised; stored at once (D-021); coefficients of sounding
                                                      // strings recomputed at the next block boundary,
                                                      // at most once per 32 host samples (D-021)
    void noteOn(int midiNote, float velocity);       // velocity 0..1; 0 behaves as noteOff
    void noteOff(int midiNote);
    // Plays a given string at a given fret (bypasses allocation; used by tests and the editor). velocity 0..1.
    // The note is registered as MIDI (open-string note + fret), so noteOff of that number releases it.
    void noteOnString(int stringIndex, int fret, float velocity);
    void pitchBend(float normalised);                 // -1..1, scaled by BendRange
    void modWheel(float normalised);                  // 0..1, overrides Position
    void allNotesOff();
    // Renders n host samples (mono) into out, for any n >= 0: blocks longer than maxBlock are split internally into
    // chunks of at most maxBlock (D-021, pre-mortem R-001). With no sounding string the output is exactly 0
    // (the sense-coil noise floor is injected only into active exciter loops, D-013).
    void process(float* out, int n);
    EngineView view() const;
    void reset();

private:
    struct Impl;
    Impl* impl_;
};

}  // namespace mxg
