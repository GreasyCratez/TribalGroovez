"""The factory patterns: python tools/bank.py [--no-level]   writes src/tg_factory.h

A part's steps are one letter each, "|" is only for the eye:

    .  rest      x  a hit      X  a hard one      o  a soft one      -  a ghost      2 3 4 6 8  a roll of so many      ?  a hit that comes half the time

"..x. x4" in a list of lines repeats a line four times. tune: a drum part -> semitones, a synth part -> note names, one for each hit in turn.
gate: a synth part -> gate lengths in steps, one for each hit in turn. Motion: part -> {knob: 0..127 or None, step by step}.
Every pattern here is our own (tools/patterns.py); none is taken from a record or from another machine's memory.
"""
import json
import math
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import panel  # noqa: E402

root = Path(__file__).resolve().parents[1]
LEVELS = root / "tools/bank_levels.json"
PART = [q[0] for q in panel.PARTS] + ["ac", "sa"]
W, GATES, DRUMS, KN, COMMON = panel.waves, panel.GATES, panel.DRUMS, len(panel.KNOBS), panel.COMMON
DLANE = len(panel.PARTS) * COMMON + (len(panel.PARTS) - DRUMS) * (KN - COMMON)
KNOB = [k[0] for k in panel.KNOBS]
SMOOTH, TRIG = 1, 2
REV, FLA, PHA, RING, PIT, COMP, DIST, DEC, RES, FIL, MOD = range(11)
LEVEL = {"x": 100, "X": 127, "o": 72, "-": 46, "?": 92}
ROLL = {"2": 1, "3": 2, "4": 3, "6": 4, "8": 5}
PATTERNS = []


def note(t):
    m = re.fullmatch(r"([A-G])(#?)(\d)", t)
    return 12 * (int(m[3]) + 1) + {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}[m[1]] + len(m[2])


def bits(c, pitch, gate, accent):
    if c == ".":
        return None
    level = {"x": 127, "o": 70}[c] if accent else LEVEL.get(c, 92)
    return 1 | level << 1 | pitch << 8 | gate << 15 | ROLL.get(c, 0) << 19 | (5 if c == "?" else 10) << 22


def track(text):
    out = ""
    for line in text.strip().splitlines():
        m = re.fullmatch(r"(.*?)(?:\s+x(\d))?", line.strip())
        s = re.sub(r"[ |]", "", m[1])
        assert len(s) % 16 == 0 or len(s) < 16, line
        out += s * int(m[2] or 1)
    assert len(out) <= 64, (len(out), text)
    return out


def lane(part, knob):
    return part * COMMON + knob if knob < COMMON else len(panel.PARTS) * COMMON + (part - DRUMS) * (KN - COMMON) + knob - COMMON


def ramp(a, b, n):
    return [int(round(a + (b - a) * i / (n - 1))) for i in range(n)]


def wave(a, b, n, turns=1.0):
    return [int(round((a + b) / 2 - (b - a) / 2 * math.cos(2 * math.pi * turns * i / n))) for i in range(n)]


def pattern(name, sounds, steps, tune=None, gate=None, moves=None, delay=None, effect=None, **both):
    """sounds: part -> its knobs ("w" = the wave's name); steps: part -> its letters; moves: part -> ({knob: values}, how);
    delay, effect: {ddep/dtime or edit1/edit2: values}"""
    sound, out, lanes = dict(both), [], []
    texts = {k: track(v) for k, v in steps.items()}
    assert set(texts) <= set(PART), (name, set(texts))
    longest = max(len(t) for t in texts.values())
    for i, pre in enumerate(PART):
        t = texts.get(pre, "")
        sound[{"ac": "acclen", "sa": "sacclen"}.get(pre, pre + "_len")] = len(t) or longest
        n = 0
        synth = DRUMS <= i < len(panel.PARTS)
        for at, c in enumerate(t):
            tt, gg = (tune or {}).get(pre), (gate or {}).get(pre)
            if synth:
                pitch = note(tt[n % len(tt)]) if tt else 48
            else:
                pitch = 48 + (tt[n % len(tt)] if tt else 0)
            b = bits(c, pitch, GATES.index(str(gg[n % len(gg)])) if gg else 2, pre in ("ac", "sa"))
            if b is not None:
                out.append((i, at, b))
                n += 1
        for k, v in sounds.get(pre, {}).items():
            if k == "w":
                sound[pre + "_wave"] = (W.SYNTH_NAMES if synth else W.DRUM_NAMES).index(v)
            else:
                sound[pre + "_" + k] = v
    for pre, (d, how) in (moves or {}).items():
        sound[pre + "_mot"] = how
        for k, v in d.items():
            lanes.append((lane(PART.index(pre), KNOB.index(k)), v))
    if delay:
        sound["dmot"] = 1
        lanes += [(DLANE + ("ddep", "dtime").index(k), v) for k, v in delay.items()]
    if effect:
        sound["fxmot"] = 1
        lanes += [(DLANE + 2 + ("edit1", "edit2").index(k), v) for k, v in effect.items()]
    for k, v in sound.items():
        q = panel.params[panel.ID[k]]
        assert q["group"] == "sound" and q["lo"] <= v <= q["hi"], (name, k, v)
    lanes = [(m, [0 if x is None else 1 + max(0, min(127, int(x))) for x in (list(v) * 64)[:64]]) for m, v in lanes]
    PATTERNS.append(dict(name=name, sound=sound, steps=out, moves=lanes))


KIT = dict(p1="Kick Punch", p2="Snr Wide", p3="Hat Closed", p4="Hat Open", p5a="Clap Room", p5b="Rim Tick", p6a="Tom Low", p6b="Cowbell",
           s1="Saw", s2="Square")


def kit(**more):
    """kit(p1="Kick Deep", s1=dict(w="Fat Saws", cut=60)): a wave's name, or the knobs of a part"""
    out = {k: {"w": v} for k, v in KIT.items()}
    for k, v in more.items():
        out[k].update(v if isinstance(v, dict) else {"w": v})
    return out


def fx(kind, e1, e2, *parts):
    d = dict(fxtype=kind, edit1=e1, edit2=e2)
    d.update({p + "_fx": 1 for p in parts})
    return d


FOUR = "x... x... x... x..."
BACK = ".... x... .... x..."
EIGHTS = "x.o. x.o. x.o. x.o."
OFFS = "..x. ..x. ..x. ..x."
BASS = dict(w="Saw", cut=58, res=40, egi=32, egt=52, aeg=1)

exec((root / "tools/patterns.py").read_text(encoding="utf-8"))          # the patterns themselves


def write(level=True):
    trims = json.loads(LEVELS.read_text()) if level and LEVELS.exists() else {}
    c = json.dumps
    out = ["// Written by tools/bank.py: do not edit.", "#pragma once", "#include <cstdint>", "namespace tg {",
           "struct FacSet { int sound; float value; }; struct FacStep { uint8_t part, at; uint32_t bits; }; struct FacMove { uint8_t lane, v[64]; };",
           "struct Factory { const char* name; const FacSet* set; int sets; const FacStep* step; int steps; const FacMove* move; int moves; };"]
    rows = []
    for i, p in enumerate(PATTERNS):
        s = dict(p["sound"])
        for k, t in trims.get(p["name"], {}).items():       # the Level knob is squared: 40 dB a decade
            s[k] = int(round(max(6.0, min(127.0, s.get(k, 100) * 10 ** (t / 40)))))
        out.append("inline constexpr FacSet kSet%d[] = {%s};" % (i, ", ".join("{%d, %d}" % (panel.SOUND.index(panel.ID[k]), v) for k, v in s.items())))
        out.append("inline constexpr FacStep kStep%d[] = {%s};" % (i, ", ".join("{%d, %d, 0x%x}" % q for q in p["steps"])))
        if p["moves"]:
            out.append("inline constexpr FacMove kMove%d[] = {%s};" % (i, ", ".join("{%d, {%s}}" % (m, ", ".join(map(str, v))) for m, v in p["moves"])))
        rows.append("    {%s, kSet%d, %d, kStep%d, %d, %s, %d}," % (c(p["name"]), i, len(s), i, len(p["steps"]), "kMove%d" % i if p["moves"] else "nullptr", len(p["moves"])))
    out += ["constexpr int kFactoryCount = %d;" % len(PATTERNS), "inline constexpr Factory kFactory[kFactoryCount] = {"] + rows + ["};", "}  // namespace tg"]
    (root / "src/tg_factory.h").write_text("\n".join(out) + "\n", encoding="utf-8")
    assert len({p["name"] for p in PATTERNS}) == len(PATTERNS) and max(len(p["name"]) for p in PATTERNS) <= 18
    print("bank: %d patterns, %d steps, %d motion lanes%s" % (len(PATTERNS), sum(len(p["steps"]) for p in PATTERNS), sum(len(p["moves"]) for p in PATTERNS),
                                                            ", levelled" if trims else ""))


if __name__ == "__main__":
    write("--no-level" not in sys.argv)
