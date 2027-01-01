"""Parameter table (D-020) and the MIDI-to-string allocation rule (D-018), as data for the golden fixtures.

The C++ table in src/core (parameterTable()) is the single source in the product; this file states the same
values for the frozen tests, and plan/DECISIONS.md D-020 reproduces it as a table for readers.
"""
import math

DRIVE_DEFAULT = 0.6
POS_LO, POS_HI = 0.10, 0.45
POS_DEFAULT_FRAC = 0.30   # of the open scale length (D-017)

# key, name, kind, min, max, default, unit, choices
PARAMS = [
    ("instrument", "Instrument", "choice", 0, 2, 0, "", ("Guitar (6)", "Bass (4)", "Bass (5)")),
    ("topology", "Exciter", "choice", 0, 3, 0, "", ("EBow", "Sustainer", "Polyphonic", "Lorentz")),
    ("mode", "Mode", "choice", 0, 3, 0, "", ("Normal", "Harmonic", "Raw normal", "Raw harmonic")),
    ("drive", "Drive", "continuous", 0.0, 1.0, DRIVE_DEFAULT, "", ()),
    ("position", "Exciter position", "continuous", 0.0, 1.0, (POS_DEFAULT_FRAC - POS_LO) / (POS_HI - POS_LO), "", ()),
    ("scale", "Scale length", "continuous", 0.85, 1.15, 1.0, "x", ()),
    ("pickup_type", "Pickup", "choice", 0, 2, 0, "", ("Single coil", "Humbucker", "Rail")),
    ("pickup_pos", "Pickup position", "continuous", 0.02, 0.25, 0.16, "m", ()),
    ("volume", "Volume", "continuous", 0.0, 1.0, 1.0, "", ()),
    ("tone", "Tone", "continuous", 0.0, 1.0, 1.0, "", ()),
    ("coil_l_scale", "Coil inductance", "continuous", 0.5, 2.0, 1.0, "x", ()),
    ("coil_c_scale", "Coil capacitance", "continuous", 0.5, 3.0, 1.0, "x", ()),
    ("driver_bw", "Driver bandwidth", "continuous", 300.0, 20000.0, 24.0 / (2 * math.pi * 2.5e-3), "Hz", ()),
    ("pluck", "Pluck", "continuous", 0.0, 1.0, 0.0, "", ()),
    ("sustain", "Sustain", "continuous", 1.0, 30.0, 8.0, "s", ()),
    ("brightness", "Brightness", "continuous", 0.1, 10.0, 1.0, "s", ()),
    ("output_gain", "Output gain", "continuous", -24.0, 24.0, 0.0, "dB", ()),
    ("bend_range", "Bend range", "continuous", 0.0, 12.0, 2.0, "st", ()),
    ("aperture", "Pickup aperture", "continuous", 0.002, 0.020, 0.008, "m", ()),
    ("pluck_angle", "Pluck angle", "continuous", 0.0, 90.0, 30.0, "deg", ()),
]


def drive_gain(d: float) -> float:
    """Electronics gain from the Drive parameter (D-018): 0 -> off; 0.6 -> 2000 (spike 03 default)."""
    return 0.0 if d <= 0.0 else 2000.0 * 10.0 ** (2.0 * (d - DRIVE_DEFAULT))


def position_frac(p: float) -> float:
    return POS_LO + (POS_HI - POS_LO) * p


OPEN_MIDI = {
    "guitar6": (40, 45, 50, 55, 59, 64),
    "bass4": (28, 33, 38, 43),
    "bass5": (23, 28, 33, 38, 43),
}
MAX_FRET = 24


def allocate(inst: str, note: int, busy: list[int]):
    """D-018: among strings that can play the note (0 <= fret <= 24), take the free one with the lowest fret;
    if none is free, steal the capable string whose note is oldest (smallest age rank). None if no string can."""
    opens = OPEN_MIDI[inst]
    capable = [i for i, o in enumerate(opens) if 0 <= note - o <= MAX_FRET]
    if not capable:
        return None
    free = [i for i in capable if busy[i] < 0]
    if free:
        i = min(free, key=lambda j: note - opens[j])
    else:
        i = min(capable, key=lambda j: busy[j])
    return (i, note - opens[i])
