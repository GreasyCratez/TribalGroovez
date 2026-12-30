"""The plugin's own waves, all calculated (nothing is recorded or taken from a machine): the recipes of the drum waves and the make-up of the
synth waves. panel.py takes the names from here and writes src/tg_waves.h, which src/Waves.h renders when the plugin loads.
"""
# ---- drum waves: (name, kind, f Hz, decay s, a, b, c); what a, b, c mean depends on the kind (src/Waves.h) -------------------------
KICK, SNARE, CLAP, METAL, TOM, BAR, BLOCK, SHAKE, ZAP, FM, REV, SCRATCH = range(12)
CATS = [("Kick", -9.0), ("Snare", -12.0), ("Clap", -13.0), ("Hat", -18.0), ("Cymbal", -18.0), ("Tom", -11.0), ("Perc", -14.0),
        ("Zap", -13.0), ("Reverse", -14.0), ("Scratch", -14.0)]
DRUMS = []      # (name, category, kind, f, t, a, b, c)


def d(cat, name, kind, f, t, a=0.0, b=0.0, c=0.0):
    DRUMS.append((name, [x[0] for x in CATS].index(cat), kind, f, t, a, b, c))


# kick: a = start / end pitch, b = fall time s, c = click; drive follows from the name's place
for i, (n, f, t, a, b, c) in enumerate([
        ("Deep", 46, .70, 3.2, .030, .02), ("Punch", 55, .38, 4.5, .020, .10), ("Hard", 58, .34, 6.0, .012, .30), ("Soft", 50, .45, 2.2, .040, 0),
        ("Tight", 62, .18, 4.0, .014, .12), ("Long", 41, 1.10, 2.8, .035, .03), ("Click", 56, .26, 5.0, .008, .60), ("Boom", 37, 1.30, 2.0, .060, 0),
        ("Knock", 72, .20, 3.0, .016, .25), ("Thud", 48, .28, 1.8, .025, .06), ("Snap", 66, .24, 8.0, .007, .35), ("Round", 52, .55, 2.6, .050, .01),
        ("Drive", 54, .42, 5.0, .022, .15), ("Fall", 44, .80, 7.0, .070, .05)]):
    d("Kick", "Kick " + n, KICK, f, t, a, b, c)
# snare: a = share of the drum tone, b = noise from Hz, c = noise to Hz
for n, f, t, a, b, c in [
        ("Dry", 190, .16, .45, 1400, 9000), ("Wide", 175, .34, .35, 900, 11000), ("Snap", 230, .14, .30, 2500, 13000), ("Fat", 150, .28, .60, 700, 7000),
        ("Crisp", 210, .20, .20, 3500, 15000), ("Low", 130, .24, .65, 500, 5000), ("High", 300, .12, .50, 2000, 12000), ("Long", 185, .60, .30, 1200, 10000),
        ("Brush", 170, .30, .08, 2500, 8000), ("Ring", 330, .22, .70, 3000, 9000), ("Paper", 200, .11, .15, 900, 6000), ("Gate", 195, .40, .40, 800, 9500),
        ("Buzz", 160, .18, .25, 300, 3500), ("Air", 205, .36, .15, 4500, 16000)]:
    d("Snare", "Snr " + n, SNARE, f, t, a, b, c)
d("Snare", "Rim Tick", BLOCK, 1750, .045, 1.47, .5)
d("Snare", "Rim Deep", BLOCK, 820, .07, 2.31, .4)
# clap: a = bursts, b = gap s
for n, f, t, a, b in [("Room", 1150, .34, 4, .0105), ("Short", 1500, .14, 3, .0080), ("Wide", 900, .50, 5, .0120), ("Thin", 2300, .18, 2, .0065),
                      ("Crowd", 1250, .45, 9, .0075), ("Dark", 650, .26, 3, .0100)]:
    d("Clap", "Clap " + n, CLAP, f, t, a, b)
# hats and cymbals: f = base of the six squares, a = high-pass Hz, b = band Hz, c = hiss
for n, f, t, a, b, c in [
        ("Closed", 320, .060, 7000, 9800, .25), ("Tight", 411, .035, 8500, 11000, .15), ("Open", 320, .50, 6500, 9500, .30), ("Soft", 260, .09, 5000, 7000, 1.2),
        ("Tin", 540, .070, 3000, 6200, .10), ("Dust", 230, .11, 5200, 8200, 1.8), ("Wire", 700, .050, 7600, 11500, .10), ("Half", 320, .20, 6800, 9600, .30),
        ("Loose", 290, .34, 4500, 8000, .60), ("Sharp", 480, .045, 9000, 12500, .40), ("Sizzle", 350, .70, 6000, 10500, .90), ("Chick", 205, .030, 2500, 4800, .50),
        ("Glass", 830, .13, 6000, 9000, .05), ("Grit", 150, .08, 3500, 6500, 2.5)]:
    d("Hat", "Hat " + n, METAL, f, t, a, b, c)
for n, f, t, a, b, c in [("Crash", 287, 1.8, 3400, 8600, .6), ("Dark", 173, 1.6, 1500, 5200, .4), ("Trash", 211, 1.0, 900, 6900, 1.3), ("Gong", 97, 2.2, 260, 2900, .1),
                         ("Ride", 480, 1.4, 2500, 5600, .12), ("Bell", 640, 1.1, 1200, 3200, .02), ("Splash", 393, .60, 4200, 10000, .9), ("Swell", 257, 1.5, 3000, 7800, 1.0)]:
    d("Cymbal", "Cym " + n, METAL, f, t, a, b, c)
# toms: a = noise, b = start / end pitch
for n, f, t, a, b in [("Floor", 72, .70, .05, 1.5), ("Low", 95, .55, .05, 1.6), ("Mid", 135, .45, .05, 1.6), ("High", 185, .38, .05, 1.6),
                      ("Top", 250, .28, .06, 1.5), ("Skin", 110, .35, .30, 1.3), ("Drop", 120, .60, .03, 3.0), ("Box", 160, .20, .18, 2.0),
                      ("Sub", 55, .90, .02, 1.4), ("Roto", 310, .30, .04, 2.2)]:
    d("Tom", "Tom " + n, TOM, f, t, a, b)
# struck bars, skins and blocks: BAR a = second partial's ratio, b = third's, c = click.  BLOCK a = ratio, b = noise
for n, f, t, a, b, c in [("Conga Lo", 165, .28, 1.59, 2.14, .08), ("Conga Hi", 248, .22, 1.59, 2.14, .08), ("Conga Slap", 290, .10, 1.41, 2.6, .5),
                         ("Bongo Lo", 310, .14, 1.50, 2.30, .15), ("Bongo Hi", 440, .11, 1.50, 2.30, .15), ("Timbale", 390, .30, 1.72, 2.92, .2),
                         ("Agogo Lo", 660, .34, 1.51, 2.77, .02), ("Agogo Hi", 890, .30, 1.51, 2.77, .02), ("Cowbell", 545, .26, 1.48, 2.62, .05),
                         ("Gamelan", 520, .90, 2.32, 3.86, .02), ("Marimba", 262, .40, 3.99, 9.2, .03), ("Vibe", 523, 1.0, 4.0, 10.0, .01),
                         ("Chime", 1320, 1.2, 2.76, 5.4, 0), ("Triangle", 2350, .90, 1.41, 2.27, 0), ("Kalimba", 392, .35, 5.4, 8.9, .1),
                         ("Steel", 330, .55, 2.0, 3.01, .02), ("Clay Pot", 205, .25, 2.7, 4.3, .1), ("Udu", 98, .40, 2.1, 3.4, .06),
                         ("Tabla Lo", 118, .50, 2.0, 3.0, .12), ("Tabla Hi", 355, .24, 2.0, 3.0, .2), ("Taiko", 64, .90, 1.6, 2.2, .3),
                         ("Frame", 140, .30, 1.6, 2.3, .4)]:
    d("Perc", n, BAR, f, t, a, b, c)
for n, f, t, a, b in [("Claves", 2450, .07, 1.0, .02), ("Wood Hi", 1150, .08, 1.52, .08), ("Wood Lo", 690, .11, 1.52, .08), ("Tick", 3900, .02, 1.3, .6),
                      ("Stick", 1400, .035, 2.6, .9), ("Pipe", 470, .09, 2.71, .15)]:
    d("Perc", n, BLOCK, f, t, a, b)
for n, f, t, a, b in [("Shaker", 6200, .12, .025, 2.0), ("Cabasa", 4600, .09, .006, 1.2), ("Maraca", 8200, .07, .014, 3.0), ("Guiro", 2600, .22, .004, 3.5),
                      ("Tambour", 7400, .28, .004, 5.0), ("Sleigh", 5200, .45, .010, 8.0)]:
    d("Perc", n, SHAKE, f, t, a, b)
# synth percussion: ZAP a = start / end pitch, b = fall s, c = square share.  FM a = ratio, b = index
for n, f, t, a, b, c in [("Zap", 90, .22, 40, .018, 0), ("Laser", 300, .35, 16, .060, 0), ("Blip", 880, .07, 0.5, .020, 0), ("Drop", 60, .45, 14, .090, 0),
                         ("Square", 140, .18, 10, .030, 1), ("Rise", 900, .30, .12, .140, 0), ("Pew", 420, .16, 9, .035, 1)]:
    d("Zap", n, ZAP, f, t, a, b, c)
for n, f, t, a, b in [("FM Knock", 180, .14, 1.41, 3.0), ("FM Metal", 420, .40, 2.73, 4.5), ("FM Bell", 610, .80, 3.51, 2.2), ("FM Buzz", 92, .25, 7.0, 5.0),
                      ("FM Drip", 1250, .09, 0.5, 6.0)]:
    d("Zap", n, FM, f, t, a, b)
# reversed hits: f = which drum (by name) is turned round
for n in ("Kick Long", "Snr Long", "Cym Crash", "Clap Wide"):
    DRUMS.append(("Rev " + n.split()[0], 8, REV, float([q[0] for q in DRUMS].index(n)), 0.0, 0.0, 0.0, 0.0))
# scratches: a = strokes a second, b = how far the pitch swings (octaves)
for n, f, t, a, b in [("Scr Baby", 420, .42, 4.5, 1.6), ("Scr Quick", 640, .22, 11.0, 1.2), ("Scr Slow", 260, .65, 2.4, 2.2)]:
    d("Scratch", n, SCRATCH, f, t, a, b)

# ---- synth waves: one cycle each (table), read by up to four voices at their own pitch ratios ---------------------------------------
TABLES = ["saw", "hot", "square", "pulse25", "pulse12", "tri", "sine", "organ", "drawbar", "sync15", "sync23", "sync37", "syncsq",
          "fm1", "fm2", "fm3", "fm4", "fm5", "fm6", "vowela", "vowelo", "clav", "peak", "thin", "ring"]
PLAIN, KEYCHORD, NOISE, PITCHNOISE = range(4)
SYNTH = []      # (name, table, mode, [(ratio, gain)])


def s(name, table, *voices, mode=PLAIN):
    SYNTH.append((name, TABLES.index(table), mode, [v if isinstance(v, tuple) else (v, 1.0) for v in voices] or [(1.0, 1.0)]))


ST = lambda n: 2 ** (n / 12.0)
s("Saw", "saw"); s("Hot Saw", "hot"); s("Square", "square"); s("Pulse 25", "pulse25"); s("Pulse 12", "pulse12"); s("Triangle", "tri"); s("Sine", "sine")
s("Organ", "organ"); s("Drawbar", "drawbar"); s("Clav", "clav"); s("Reso Saw", "peak"); s("Thin Saw", "thin")
s("Two Saws", "saw", 0.996, 1.004); s("Fat Saws", "saw", 0.991, 1.0, 1.009); s("Swarm", "saw", 0.983, 0.994, 1.006, 1.017)
s("Two Sqr", "square", 0.995, 1.005); s("Fat Pulse", "pulse25", 0.992, 1.0, 1.008); s("Soft Uni", "tri", 0.99, 1.0, 1.01)
s("Sync 1", "sync15"); s("Sync 2", "sync23"); s("Sync 3", "sync37"); s("Sync Sqr", "syncsq"); s("Sync Fat", "sync23", 0.995, 1.005); s("Sync Low", "sync15", 0.5, 1.0)
s("FM Soft", "fm1"); s("FM Hollow", "fm2"); s("FM Brass", "fm3"); s("FM Growl", "fm4"); s("FM Glass", "fm5"); s("FM Reed", "fm6")
s("FM Wide", "fm1", 0.994, 1.006); s("Ring", "ring")
s("Oct Saw", "saw", 1.0, (2.0, 0.7)); s("Oct Sqr", "square", (0.5, 0.8), 1.0); s("Sub Saw", "saw", (0.5, 0.9), 1.0); s("Fifth Saw", "saw", 1.0, (ST(7), 0.8))
s("Fifth Sqr", "square", 1.0, (ST(7), 0.8)); s("Three Oct", "saw", (0.5, 0.8), 1.0, (2.0, 0.6)); s("Organ Oct", "organ", 1.0, (2.0, 0.6))
s("Maj Chord", "saw", 1.0, ST(4), ST(7)); s("Min Chord", "saw", 1.0, ST(3), ST(7)); s("Sus Chord", "saw", 1.0, ST(5), ST(7))
s("Min 7", "square", 1.0, ST(3), ST(7), ST(10)); s("Maj 7", "tri", 1.0, ST(4), ST(7), ST(11)); s("Power", "hot", 1.0, ST(7), 2.0)
s("Key Chord", "saw", 1.0, ST(4), ST(7), mode=KEYCHORD)
s("Vox Ah", "vowela", 0.996, 1.004); s("Vox Oh", "vowelo", 0.996, 1.004)
s("Noise", "saw", mode=NOISE); s("Tune Noise", "saw", mode=PITCHNOISE)

DRUM_NAMES = [q[0] for q in DRUMS]
SYNTH_NAMES = [q[0] for q in SYNTH]
assert len(SYNTH) == 50 and len(set(DRUM_NAMES)) == len(DRUM_NAMES) and max(map(len, DRUM_NAMES + SYNTH_NAMES)) <= 10, (len(SYNTH), len(DRUMS), max(map(len, DRUM_NAMES + SYNTH_NAMES)))


def header():
    out = ["// Written by tools/panel.py from tools/waves.py: do not edit.", "#pragma once", "namespace tg {",
           "struct DrumWave { int cat, kind; float f, t, a, b, c; };", "struct SynthWave { int table, mode, voices; float ratio[4], gain[4]; };",
           "constexpr int kDrumWaves = %d, kSynthWaves = %d, kCats = %d, kTables = %d;" % (len(DRUMS), len(SYNTH), len(CATS), len(TABLES)),
           "constexpr float kCatDb[kCats] = {%s};" % ", ".join("%.1ff" % x[1] for x in CATS),
           "constexpr const char* kCatText[kCats] = {%s};" % ", ".join('"%s"' % x[0] for x in CATS),
           "constexpr DrumWave kDrum[kDrumWaves] = {"]
    out += ["    {%d, %d, %.5ff, %.5ff, %.5ff, %.5ff, %.5ff},   // %s" % (q[1], q[2], q[3], q[4], q[5], q[6], q[7], q[0]) for q in DRUMS] + ["};"]
    out += ["constexpr SynthWave kSynth[kSynthWaves] = {"]
    for n, tab, mode, v in SYNTH:
        out.append("    {%d, %d, %d, {%s}, {%s}},   // %s" % (tab, mode, len(v), ", ".join("%.6ff" % r for r, _ in v), ", ".join("%.3ff" % g for _, g in v), n))
    out += ["};", "}  // namespace tg"]
    return "\n".join(out) + "\n"


if __name__ == "__main__":
    print(len(DRUMS), "drum waves,", len(SYNTH), "synth waves")
