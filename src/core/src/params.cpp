// Parameter table, control mappings and state text (D-018, D-020). The table is the single source of every
// parameter key, name, range and default; keys are never renamed. Tested by T-CORE-050..054.
#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <limits>
#include <string>

#include "mxg/engine.h"

namespace mxg {
namespace {
constexpr std::string_view kInstrumentChoices[] = {"Guitar (6)", "Bass (4)", "Bass (5)"};
constexpr std::string_view kTopologyChoices[] = {"EBow", "Sustainer", "Polyphonic", "Lorentz"};
constexpr std::string_view kModeChoices[] = {"Normal", "Harmonic", "Raw normal", "Raw harmonic"};
constexpr std::string_view kPickupChoices[] = {"Single coil", "Humbucker", "Rail"};

constexpr ParamSpec kTable[] = {
    {ParamId::Instrument, "instrument", "Instrument", ParamKind::Choice, 0.f, 2.f, 0.f, "", kInstrumentChoices},
    {ParamId::Topology, "topology", "Exciter", ParamKind::Choice, 0.f, 3.f, 0.f, "", kTopologyChoices},
    {ParamId::Mode, "mode", "Mode", ParamKind::Choice, 0.f, 3.f, 0.f, "", kModeChoices},
    {ParamId::Drive, "drive", "Drive", ParamKind::Continuous, 0.f, 1.f, 0.6f, "", {}},
    // default maps to an EBow centre of 0.30 of the open scale length: (0.30 - 0.10) / (0.45 - 0.10)
    {ParamId::Position, "position", "Exciter position", ParamKind::Continuous, 0.f, 1.f,
     static_cast<float>(0.5714285714285714), "", {}},
    {ParamId::ScaleFactor, "scale", "Scale length", ParamKind::Continuous, 0.85f, 1.15f, 1.0f, "x", {}},
    {ParamId::PickupType, "pickup_type", "Pickup", ParamKind::Choice, 0.f, 2.f, 0.f, "", kPickupChoices},
    {ParamId::PickupPosition, "pickup_pos", "Pickup position", ParamKind::Continuous, 0.02f, 0.25f, 0.16f, "m", {}},
    {ParamId::Volume, "volume", "Volume", ParamKind::Continuous, 0.f, 1.f, 1.f, "", {}},
    {ParamId::Tone, "tone", "Tone", ParamKind::Continuous, 0.f, 1.f, 1.f, "", {}},
    {ParamId::CoilInductanceScale, "coil_l_scale", "Coil inductance", ParamKind::Continuous, 0.5f, 2.0f, 1.0f, "x", {}},
    {ParamId::CoilCapacitanceScale, "coil_c_scale", "Coil capacitance", ParamKind::Continuous, 0.5f, 3.0f, 1.0f, "x", {}},
    // drive coil R / (2 pi L) with R = 24 ohm and L = 2.5 mH
    {ParamId::DriverBandwidth, "driver_bw", "Driver bandwidth", ParamKind::Continuous, 300.f, 20000.f,
     static_cast<float>(1527.8874536821952), "Hz", {}},
    {ParamId::PluckAmount, "pluck", "Pluck", ParamKind::Continuous, 0.f, 1.f, 0.f, "", {}},
    {ParamId::Sustain, "sustain", "Sustain", ParamKind::Continuous, 1.f, 30.f, 8.f, "s", {}},
    {ParamId::Brightness, "brightness", "Brightness", ParamKind::Continuous, 0.1f, 10.f, 1.f, "s", {}},
    {ParamId::OutputGain, "output_gain", "Output gain", ParamKind::Continuous, -24.f, 24.f, 0.f, "dB", {}},
    {ParamId::BendRange, "bend_range", "Bend range", ParamKind::Continuous, 0.f, 12.f, 2.f, "st", {}},
    {ParamId::Aperture, "aperture", "Pickup aperture", ParamKind::Continuous, 0.002f, 0.020f, 0.008f, "m", {}},
    {ParamId::PluckAngle, "pluck_angle", "Pluck angle", ParamKind::Continuous, 0.f, 90.f, 30.f, "deg", {}},
};
static_assert(std::size(kTable) == static_cast<std::size_t>(ParamId::Count));

constexpr std::size_t kMaxStateBytes = 64 * 1024;
constexpr std::string_view kStateHeader = "mxg-state 1\n";

// Locale-free decimal parser: optional sign, digits, optional '.' and digits, optional exponent. Returns false for
// anything else (including nan, inf, hex, leading '.', trailing characters) and for a value outside float range.
// The value is formed as (digits as integer) x 10^e in double, where both factors are exact for the numbers the
// writer produces (at most 9 significant digits, |e| <= 22), then rounded once to float.
bool parseFloat(std::string_view s, float& out) {
    std::size_t i = 0;
    bool neg = false;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) neg = s[i++] == '-';
    std::uint64_t mant = 0;
    int digits = 0, dropped = 0, scale10 = 0;
    bool any = false;
    auto isDigit = [&](std::size_t k) { return k < s.size() && s[k] >= '0' && s[k] <= '9'; };
    while (isDigit(i)) {
        any = true;
        if (digits < 18) { mant = mant * 10 + static_cast<std::uint64_t>(s[i] - '0'); if (mant != 0) ++digits; }
        else ++dropped;
        ++i;
    }
    if (!any) return false;
    if (i < s.size() && s[i] == '.') {
        ++i;
        while (isDigit(i)) {
            if (digits < 18) { mant = mant * 10 + static_cast<std::uint64_t>(s[i] - '0'); if (mant != 0) ++digits; --scale10; }
            ++i;
        }
    }
    int exp10 = 0;
    if (i < s.size() && (s[i] == 'e' || s[i] == 'E')) {
        ++i;
        bool eneg = false;
        if (i < s.size() && (s[i] == '+' || s[i] == '-')) eneg = s[i++] == '-';
        if (!isDigit(i)) return false;
        int ed = 0;
        while (isDigit(i)) { if (ed < 5) exp10 = exp10 * 10 + (s[i] - '0'); ++ed; ++i; }
        if (ed > 4) return false;
        if (eneg) exp10 = -exp10;
    }
    if (i != s.size()) return false;
    const int e = exp10 + scale10 + dropped;
    double v = static_cast<double>(mant);
    if (mant != 0) {
        static constexpr double kPow10[] = {1e0,  1e1,  1e2,  1e3,  1e4,  1e5,  1e6,  1e7,  1e8,  1e9,  1e10, 1e11,
                                            1e12, 1e13, 1e14, 1e15, 1e16, 1e17, 1e18, 1e19, 1e20, 1e21, 1e22};
        const int a = e < 0 ? -e : e;
        const double p = a <= 22 ? kPow10[a] : std::pow(10.0, a);
        v = e < 0 ? v / p : v * p;
    }
    if (neg) v = -v;
    if (!std::isfinite(v) || std::fabs(v) > static_cast<double>(std::numeric_limits<float>::max())) return false;
    out = static_cast<float>(v);
    return true;
}
}  // namespace

std::span<const ParamSpec> parameterTable() { return kTable; }

const ParamSpec& paramSpec(ParamId id) { return kTable[static_cast<std::size_t>(id)]; }

float sanitiseParam(ParamId id, float value) {
    const ParamSpec& s = paramSpec(id);
    if (std::isnan(value)) return s.def;
    value = std::clamp(value, s.min, s.max);
    return s.kind == ParamKind::Choice ? std::round(value) : value;
}

double driveGain(float drive) {
    return drive <= 0.f ? 0.0 : 2000.0 * std::pow(10.0, 2.0 * (static_cast<double>(drive) - 0.6));
}

double positionFraction(float position) { return 0.10 + 0.35 * static_cast<double>(position); }

ParamValues defaultParams() {
    ParamValues v{};
    for (const auto& s : kTable) v[static_cast<std::size_t>(s.id)] = s.def;
    return v;
}

std::string serialiseState(const ParamValues& v) {
    std::string out(kStateHeader);
    char buf[64];
    for (const auto& s : kTable) {
        // A-003: a non-finite or out-of-range value is written as its sanitised value (NaN -> default), so that the saved
        // text is always readable and the other parameters of a preset survive
        const auto r = std::to_chars(buf, buf + sizeof buf, sanitiseParam(s.id, v[static_cast<std::size_t>(s.id)]));
        out.append(s.key);
        out.push_back('=');
        out.append(buf, r.ptr);
        out.push_back('\n');
    }
    return out;
}

std::optional<ParamValues> parseState(std::string_view text) {
    if (text.size() > kMaxStateBytes || text.find('\0') != std::string_view::npos) return std::nullopt;
    if (text.substr(0, kStateHeader.size()) != kStateHeader) return std::nullopt;
    ParamValues values = defaultParams();
    text.remove_prefix(kStateHeader.size());
    while (!text.empty()) {
        const auto nl = text.find('\n');
        const std::string_view line = text.substr(0, nl);
        text = nl == std::string_view::npos ? std::string_view{} : text.substr(nl + 1);
        if (line.empty()) continue;
        const auto eq = line.find('=');
        if (eq == std::string_view::npos) return std::nullopt;
        float x = 0.f;
        if (!parseFloat(line.substr(eq + 1), x)) return std::nullopt;
        const std::string_view key = line.substr(0, eq);
        for (const auto& s : kTable)
            if (s.key == key) values[static_cast<std::size_t>(s.id)] = sanitiseParam(s.id, x);
    }
    return values;
}
}  // namespace mxg
