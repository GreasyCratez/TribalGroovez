"""The one contract of Tribal Groovez: the parameter list (order and ids are permanent once released), the pages with their Q-Links, and
src/tg_params.h for the engine. tools/make_skin.py and tools/bank.py import it.

    python tools/panel.py        writes src/tg_params.h and refreshes plugin.json
"""
import json
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import waves  # noqa: E402

VERSION = "0.1.0"
UID = "TrGv"
DESCRIPTION = (
    "Groove box with eight drum parts and two mono synth parts in one 64-step pattern: 121 calculated drum waves, 50 synth waves, a resonant "
    "filter with drive and glide on each synth, two accent tracks, eleven insert effects, a cross-fed delay, motion sequences, 64 patterns and a song."
)
root = pathlib.Path(__file__).resolve().parents[1]

params = []     # dicts in order


def add(pid, name, lo, hi, val, kind="float", unit="", dec=0, choices=None, group="global", auto=True):
    params.append(dict(id=pid, name=name, lo=lo, hi=hi, val=val, kind=kind, unit=unit, dec=dec, choices=choices, group=group, auto=auto))


def choice(pid, name, opts, index=0, **k):
    add(pid, name, 0, len(opts) - 1, index, "choice", choices=opts, **k)


def tap(pid, name):
    """A key that acts once: any change of its value is a press."""
    add(pid, name, 0, 1, 0, "bool")


SCALES = ["16 x 1/16", "16 x 1/32", "12 x Triplet", "12 x 16T"]
GATES = ["1/4", "1/2", "3/4", "1", "1.5", "2", "3", "4", "6", "8", "12", "16", "24", "32", "48", "64"]
AEG = ["Decay", "Held"]
GLIDES = ["0", "1/4", "1/2", "1", "2", "4", "8", "16", "32", "64", "128"]
MODES = ["Pattern", "Song", "Global", "MIDI"]
NOTES = ["Pads", "Classic", "Chromatic", "Patterns", "Mutes", "Transpose"]
MOTION = ["Off", "Smooth", "Trig Hold"]
OFFON = ["Off", "On"]
FXTYPES = ["Reverb", "Fla/Chorus", "Phaser", "Ring Mod", "Pitch Shft", "Compressor", "Distortion", "Decimator", "Resonator", "Filter", "Mod Delay"]
TIMES = ["1/4", "1/3", "1/2", "2/3", "3/4", "1", "1.33", "1.5", "2", "2.5", "3", "4", "5", "6", "7", "8"]
ROLLS = ["1", "2", "3", "4", "6", "8"]
ROLLTYPES = ["2", "3", "4"]
# the ten parts that sound: prefix, name on the panel, short name, its own defaults
PARTS = [(pre, "Part " + n, n, dict(wave=waves.DRUM_NAMES.index(w), egt=egt)) for pre, n, w, egt in
         (("p1", "1", "Kick Punch", 127), ("p2", "2", "Snr Wide", 127), ("p3", "3", "Hat Closed", 127), ("p4", "4", "Hat Open", 127),
          ("p5a", "5A", "Clap Room", 127), ("p5b", "5B", "Rim Tick", 127), ("p6a", "6A", "Tom Low", 127), ("p6b", "6B", "Cowbell", 127))]
PARTS += [("s1", "Synth 1", "S1", dict(wave=waves.SYNTH_NAMES.index("Saw"), egt=64)), ("s2", "Synth 2", "S2", dict(wave=waves.SYNTH_NAMES.index("Square"), egt=80))]
DRUMS = 8
ACCENTS = ["Drum Acc", "Synth Acc"]
ALL = [q[1] for q in PARTS] + ACCENTS
# the knobs of a part, in the order of its motion lanes: the first six every part has, the other four only the synths
KNOBS = [("pitch", "Pitch", -64, 63, 0), ("egt", "EG Time", 0, 127, 127), ("level", "Level", 0, 127, 100), ("pan", "Pan", -64, 63, 0),
         ("aeg", "Amp EG", None, None, 0), ("fx", "Effect", None, None, 0),
         ("cut", "Cutoff", 0, 127, 100), ("res", "Resonance", 0, 127, 20), ("egi", "EG Int", -64, 63, 20), ("drv", "Drive", 0, 127, 0)]
COMMON = 6
STEP_LANES = ["Level", "Note", "Gate", "Roll", "Chance"]
LANES = STEP_LANES + ["P/Glide", "EG Time", "Level", "Pan", "Amp EG", "Effect", "Cutoff", "Reso", "EG Int", "Drive"] + ["Dly Depth", "Dly Time", "FX Edit 1", "FX Edit 2"]
SLANES = ["Pattern", "Repeats", "Tune Ofs"]

# ---- the whole machine ------------------------------------------------------------------------------------------------------
add("volume", "Volume", 0, 100, 80, unit="%")
add("pattern", "Pattern", 1, 64, 1, "int")
add("tempo", "Tempo", 19, 300, 19, "int")                                  # 19 = the MPC's tempo
add("swing", "Swing", 50, 75, 50, "int", "%", group="sound")
choice("scale", "Scale", SCALES, group="sound")
add("trans", "Transpose", -24, 24, 0, "int", "st", group="sound")
add("ddep", "Delay Depth", 0, 127, 0, "int", group="sound")
add("dtime", "Delay Time", 0, 127, 76, "int", group="sound")
add("dsync", "Delay Sync", 0, 1, 1, "bool", group="sound")
add("dmot", "Delay Motion", 0, 1, 0, "bool", group="sound")
choice("fxtype", "Effect Type", FXTYPES, group="sound")
add("edit1", "Effect Edit 1", 0, 127, 64, "int", group="sound")
add("edit2", "Effect Edit 2", 0, 127, 64, "int", group="sound")
add("fxmot", "Effect Motion", 0, 1, 0, "bool", group="sound")
add("acc", "Drum Accent", 0, 127, 64, "int", group="sound")
add("acclen", "D Accent Last Step", 1, 64, 16, "int", group="sound")
add("sacc", "Synth Accent", 0, 127, 64, "int", group="sound")
add("sacclen", "S Accent Last Step", 1, 64, 16, "int", group="sound")
choice("rtype", "Roll Type", ROLLTYPES, group="sound")
add("dial", "Dial", 0, 1, 0)
choice("mode", "Mode", MODES)
add("row", "Row", 1, 5, 1, "int")
for k, n in (("play", "Play"), ("rec", "Record"), ("stop", "Stop"), ("tap", "Tap / Rest"), ("roll", "Roll"), ("up", "Row Up"),
             ("down", "Row Down"), ("write", "Write"), ("patset", "Pattern Set"), ("keyb", "Keyboard"), ("shift", "Shift"), ("left", "Select Left"),
             ("right", "Select Right")):
    tap(k, n)
choice("metro", "Metronome", ["Off", "Recording", "On"])
choice("start", "Start", ["With MPC", "By Hand"])
add("protect", "Protect", 0, 1, 0, "bool")
add("follow", "Follow", 0, 1, 0, "bool")
choice("notes", "MIDI Notes", NOTES)
add("chan", "MIDI Channel", 0, 16, 0, "int")                               # 0 = all
add("velo", "Velocity", 0, 100, 70, unit="%")
choice("knobs", "Knobs", ["Follow Pads", "Stay"])
add("base", "First Pad", 0, 96, 36, "int")
add("view", "Bar", 1, 4, 1, "int")
add("bank", "Pattern Bank", 1, 4, 1, "int")
add("octave", "Keyboard Octave", -2, 2, 0, "int")
add("song", "Song", 0, 1, 0, "bool")
add("songpos", "Song Position", 1, 64, 1, "int")
add("sview", "Song Page", 1, 4, 1, "int")
choice("slane", "Song Lane", SLANES)
for n in range(1, 17):
    add("sf%d" % n, "Song Fader %d" % n, 0, 1, 0)
for n in range(1, 17):
    tap("sk%d" % n, "Song Key %d" % n)

# ---- the chosen part: the panel's knobs stand for it, whichever it is ----------------------------------------------------------
choice("part", "Part", ALL)
add("solo", "Solo", 0, 1, 0, "bool")
add("mutek", "Mute Keys", 0, 1, 0, "bool")
def knob(pid, name, lo, hi, val, **k):
    if lo is None:
        choice(pid, name, AEG if pid.endswith("aeg") else OFFON, val, **k)
    else:
        add(pid, name, lo, hi, val, "int", **k)


for pid, name, lo, hi, val in KNOBS:
    knob("e_" + pid, "Part " + name, lo, hi, val)
add("e_wave", "Part Wave", 0, len(waves.DRUM_NAMES) - 1, 0, "int")
add("e_len", "Part Last Step", 1, 64, 16, "int")
add("e_mute", "Part Mute", 0, 1, 0, "bool")
choice("lane", "Lane", LANES)
for k, n in (("kw", "Wave Key"), ("km", "Motion Key"), ("kfx", "Effect Type Key"), ("ka", "Amp EG Key"), ("prev", "Part Before"), ("next", "Part After")):
    tap(k, n)
for n in range(1, 17):
    tap("st%d" % n, "Step %d" % n)
for n in range(1, 17):
    add("f%d" % n, "Fader %d" % n, 0, 1, 0)
for n in range(1, 17):
    tap("pk%d" % n, "Part Key %d" % n)

# ---- the ten parts ----------------------------------------------------------------------------------------------------------
# every part has the same eleven (a synth's Pitch is its Glide); the synths' four own knobs follow after all ten
for n, (pre, long, short, own) in enumerate(PARTS):
    synth = n >= DRUMS
    for pid, name, lo, hi, val in KNOBS[:COMMON]:
        if pid == "pitch" and synth:
            add(pre + "_pitch", short + " Glide", 0, 127, 0, "int", group="sound")
        else:
            knob(pre + "_" + pid, short + " " + name, lo, hi, own.get(pid, val), group="sound")
    choice(pre + "_wave", short + " Wave", waves.SYNTH_NAMES if synth else waves.DRUM_NAMES, own["wave"], group="sound")
    choice(pre + "_mot", short + " Motion Seq", MOTION, group="sound")
    add(pre + "_len", short + " Last Step", 1, 64, 16, "int", group="sound")
    add(pre + "_roll", short + " Roll", 0, 1, 0, "bool", group="sound")
    add(pre + "_mute", short + " Mute", 0, 1, 0, "bool")
for pre, long, short, own in PARTS[DRUMS:]:
    for pid, name, lo, hi, val in KNOBS[COMMON:]:
        knob(pre + "_" + pid, short + " " + name, lo, hi, val, group="sound")
add("ac_mute", "Drum Accent Mute", 0, 1, 0, "bool")
add("sa_mute", "Synth Accent Mute", 0, 1, 0, "bool")
# the grid: a cell is on or off, and shows the bar that Select shows
SHORT = [q[2] for q in PARTS] + ["DA", "SA"]
for r, short in enumerate(SHORT):
    for n in range(1, 17):
        add("g%d_%d" % (r + 1, n), "%s Grid %d" % (short, n), 0, 1, 0, "bool")

# ---- lamps and read-outs: set by the engine, never by a hand ----------------------------------------------------------------
LAMP_FRAMES = 4                      # dark, lit, playing, soft (selected, or the playhead on an empty step)
SEG_CHARS = " 0123456789AbCdEFGHiJLnoPrStUuy-="
SEG_DOTS = "AbCdPSFG01"              # the ones that also come with a point: A.08, S.01, 1.5
SEG_FRAMES = len(SEG_CHARS) + len(SEG_DOTS)


def lamp(pid, name, hi):
    add(pid, name, 0, hi, 0, "int", group="live", auto=False)


for n in (1, 2, 3):
    lamp("d%d" % n, "Digit %d" % n, SEG_FRAMES - 1)
lamp("info", "Read-out", 999)
lamp("peak", "Peak", 1)
lamp("beat", "Beat", 1)
lamp("bars", "Bar Lamps", 24)        # (playing bar 0-4) * 5 + (shown bar 0-4)
lamp("wlamp", "Write Lamp", 1)
lamp("orig", "Original Value", 1)
lamp("wl", "Wave Name", 999)         # the small glass on the panel: the chosen part's wave, two lines
lamp("wl2", "Wave Name 2", 999)
lamp("fxn", "Effect Name", len(FXTYPES) - 1)
lamp("ml", "Motion Lamps", 2)
for n in range(1, 17):
    lamp("l%d" % n, "Lamp %d" % n, LAMP_FRAMES - 1)
for n in range(1, 17):
    lamp("pl%d" % n, "Part Lamp %d" % n, LAMP_FRAMES - 1)
for n in range(1, 17):
    lamp("sl%d" % n, "Song Lamp %d" % n, LAMP_FRAMES - 1)
for r, short in enumerate(SHORT):
    lamp("at%d" % (r + 1), short + " Playhead", 16)

# ---- the PADS page: "learn": 0 nothing, 1..10 waiting for a pad for that sound, 11 reset all. "pad..": only shows which note plays a sound.
PAD_SOUNDS = [q[1] for q in PARTS]
choice("learn", "Learn", ["Off"] + PAD_SOUNDS + ["Reset All"], group="pads", auto=False)
for _n, _name in enumerate(PAD_SOUNDS):
    add("pad%d" % _n, "Pad " + _name, 0, 128, 36 + _n, "int", group="pads", auto=False)

# appended last: a parameter's place never changes
add("bend", "Bend Range", 0, 12, 2, "int", "st")

ID = {p["id"]: i for i, p in enumerate(params)}
SOUND = [i for i, p in enumerate(params) if p["group"] == "sound"]      # what a pattern keeps besides its steps
# (tab, function key, sub page)
TABS = [("PANEL", 0, 0), ("STEPS", 1, 0), ("GRID 1", 2, 0), ("GRID 2", 2, 1), ("SONG", 3, 0), ("MIX", 4, 0), ("PADS", 4, 1)]
PANEL_COLS = [["volume", "dial", "row", "mode"], ["e_pitch", "e_egt", "e_level", "e_pan"], ["e_cut", "e_res", "e_egi", "e_drv"],
              ["ddep", "dtime", "edit1", "edit2"]]
MIX_COLS = [["p1_level", "p2_level", "p3_level", "p4_level"], ["p5a_level", "p5b_level", "p6a_level", "p6b_level"],
            ["s1_level", "s2_level", "acc", "sacc"], ["volume", "swing", "trans", "ddep"]]
GRID_COLS = [["e_wave", "e_egt"], ["e_pitch", "e_aeg"], ["e_cut", "e_res"], ["e_egi", "e_drv"]]
QLINKS = {"PANEL": PANEL_COLS, "MIX": MIX_COLS, "GRID 1": GRID_COLS, "GRID 2": GRID_COLS}      # columns, top down
QROWS = {                             # rows of four faders, each read from the left
    "STEPS": [["f%d" % (4 * r + c) for c in range(1, 5)] for r in range(4)],
    "SONG": [["sf%d" % (4 * r + c) for c in range(1, 5)] for r in range(4)],
}
# the Part Select block, in the places of the MPC's pads: key 1 is bottom left
PART_KEYS = ["1", "2", "3", "4", "5A", "5B", "6A", "6B", "Synth 1", "Synth 2", "Drum Acc", "Synth Acc", "Solo", "Effect", "Roll", "Mute"]


def generate():
    path = root / "plugin.json"
    p = json.loads(path.read_text(encoding="utf-8")) if path.exists() else {"format": "vst2"}
    p.update(name="Tribal Groovez", manufacturer="GreasyCratez", version=VERSION, author="GreasyCratez", kind="instrument", uid=UID, numInputs=0, numOutputs=2,
             category="Drum", license="MIT", url="https://greasy.wtf/cratez", description=DESCRIPTION)
    path.write_text(json.dumps(p, indent=2) + "\n", encoding="utf-8")
    assert len(ID) == len(params) and len({q["name"] for q in params}) == len(params)
    c = lambda s: json.dumps(s)
    src = ["// Written by tools/panel.py: do not edit. The order and the ids are permanent.", "#pragma once",
           '#include "mpc_plugin.h"', "namespace tg {", "enum Param {"]
    ids = ["p_" + q["id"] for q in params] + ["Count"]
    src += ["    " + ", ".join(ids[i:i + 12]) + "," for i in range(0, len(ids), 12)] + ["};"]
    src += ["constexpr int kSounds = %d, kDrums = %d, kParts = kSounds + 2, kAccent = kSounds, kSynthAccent = kSounds + 1;" % (len(PARTS), DRUMS),
            "constexpr int kKnobs = %d, kCommon = %d, kStepLanes = %d, kPart = p_p2_pitch - p_p1_pitch;     // a part's parameter = Part 1's twin + part * kPart"
            % (len(KNOBS), COMMON, len(STEP_LANES)),
            "constexpr int kSynthKnobs = kKnobs - kCommon;",
            "constexpr int kSoundCount = %d;" % len(SOUND), "constexpr int kSound[kSoundCount] = {" + ", ".join(map(str, SOUND)) + "};",
            "constexpr const char* kSegChars = %s;" % c(SEG_CHARS), "constexpr const char* kSegDots = %s;" % c(SEG_DOTS),
            "constexpr int kTimes = %d, kRolls = %d, kLanes = %d, kGates = %d, kGlides = %d;" % (len(TIMES), len(ROLLS), len(LANES), len(GATES), len(GLIDES))]
    for nm, a in (("kTimeText", TIMES), ("kRollText", ROLLS), ("kGateText", GATES), ("kGlideText", GLIDES), ("kLaneText", LANES), ("kKnobText", [k[1] for k in KNOBS]), ("kPartText", ALL)):
        src.append("constexpr const char* %s[] = {%s};" % (nm, ", ".join(c(t) for t in a)))
    src.append("constexpr const char* kUnit[] = {%s};" % ", ".join(c(q["unit"]) for q in params))
    src.append("inline void declare(mpc::Plugin& p)\n{")
    for q in params:
        k = q["kind"]
        if k == "choice":
            a = "{%s}, %d" % (", ".join(c(t) for t in q["choices"]), q["val"])
        elif k == "bool":
            a = "true" if q["val"] else "false"
        elif k == "int":
            a = "%d, %d, %d" % (q["lo"], q["hi"], q["val"])
        else:
            a = "%s, %s, %s, \"\", %d" % (float(q["lo"]), float(q["hi"]), float(q["val"]), q["dec"])
        call = 'mpc::%sParam("%s", "%s", %s)' % (k, q["id"], q["name"], a)
        src.append("    p.addParam(%s);" % call if q["auto"] else "    { auto q = %s; q.automatable = false; p.addParam(q); }" % call)
    src += ["}", "}  // namespace tg"]
    (root / "src").mkdir(exist_ok=True)
    (root / "src/tg_waves.h").write_text(waves.header(), encoding="utf-8")
    (root / "src/tg_params.h").write_text("\n".join(src) + "\n", encoding="utf-8")
    print("panel: %d parameters (%d in a pattern, %d lamps), %d pages" %
          (len(params), len(SOUND), sum(q["group"] == "live" for q in params), len(TABS)))


if __name__ == "__main__":
    generate()
