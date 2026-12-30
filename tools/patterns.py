# The factory patterns of Tribal Groovez, read by tools/bank.py. All our own.
pattern("Init", kit(s1=BASS), dict(p1=FOUR, p2=BACK, p3=EIGHTS, s1="x... ..x. ..x. ....", ac="x... .... x... ....", sa="x... .... .... ...."),
        tune=dict(s1=["C2", "C2", "D#2"]), gate=dict(s1=[2, 1, 1]), **fx(REV, 40, 60, "p2"))
pattern("Charcoal Line", kit(s1=dict(BASS, cut=50, res=62), s2=dict(w="Fat Saws", cut=78, egt=60, aeg=0)),
        dict(p1="x... x... x... x..o\nx... x... x..x x.o.", p2=BACK + " x2", p3="xoxo xoxo xoxo xox2 x2", p4=OFFS + " x2",
             s1="x.x. ..x. .x.x ..x. x2", s2=".... .... x... ....\n.... .... .... x.x.", ac="x... ..x. x... ..x. x2", sa="..x. .... ..x. .... x2"),
        tune=dict(s1=["A1", "A1", "A2", "G1", "C2", "E2"], s2=["A3", "C4", "G3"]), gate=dict(s1=[1, 1, "1/2", 1, "1/2", 2], s2=[6, 2, 2]),
        swing=55, ddep=18, dtime=42, **fx(REV, 45, 55, "p2", "s2"))
pattern("Night Kiln", kit(p1="Kick Deep", p2="Snr Gate", s1=dict(w="Sub Saw", cut=46, res=70, egi=44, egt=40, drv=30), s2=dict(w="Min Chord", cut=70, egt=74, aeg=0, pan=14)),
        dict(p1=FOUR + " x2", p2=BACK + " x2", p3="..x. ..x. ..x. ..xx x2", s1="xx.x x.xx .x.x x.x. x2", s2=".... ...x .... ....\n.... ...x .... ..x.",
             ac="x... x... x... x... x2", sa="x..x ..x. x..x ..x. x2"),
        tune=dict(s1=["D2", "D2", "F2", "D3", "C2", "D2", "A1"], s2=["D3", "C3", "D3"]), gate=dict(s1=["1/2", "1/4", "3/4"], s2=[4]),
        ddep=30, dtime=76, **fx(PHA, 30, 80, "s2"))
pattern("Paper Kite", kit(p1="Kick Soft", p2="Rim Deep", p6a="Wood Hi", p6b="Conga Hi", s1=dict(w="Sine", egt=70, aeg=0), s2=dict(w="FM Glass", cut=84, egt=46, aeg=0, pan=-20)),
        dict(p1="x..x ..x. x..x ....", p2="..x. .x.. ..x. .x.o", p3="o.o. o.o. o.o. o.oo", p6a="...x .... .x.. ....", p6b=".x.. x... ...x ..x.",
             s1="x... .... ..x. ....", s2="..x. .x.x ..x. x...", ac="x... .... x... ....", sa="x... .... x... ...."),
        tune=dict(p6a=[0, 5], p6b=[0, -3, 2], s1=["F2", "A#1"], s2=["C5", "A4", "F4", "G4", "A#4", "C5"]), gate=dict(s1=[6, 6], s2=[1]),
        swing=58, ddep=34, dtime=76, **fx(FLA, 30, 40, "p6a", "p6b"))
pattern("Copper Stairs", kit(p1="Kick Hard", p2="Snr Snap", p5a="Clap Short", s1=dict(w="Two Sqr", cut=62, res=50, egi=30, egt=36)),
        dict(p1="x.x. .... ..xx ....\nx.x. .... ..x. .x..", p2=".... x..x .x.. x..x\n.... x..x .x.. ..x.", p3="xxxx xxxx xxxx xxxx x2", p5a=BACK + " x2",
             s1="x.x. x.x. x.x. x.x. x2", ac="x... x... x... x... x2", sa="..x. ..x. ..x. ..x. x2"),
        tune=dict(s1=["C2", "D#2", "G2", "A#2", "C3", "A#2", "G2", "D#2"]), gate=dict(s1=["3/4"]), **fx(COMP, 80, 20, "p1", "p2", "p3", "p5a"))
pattern("Low Tide", kit(p1="Kick Deep", p2="Snr Dry", p4="Hat Soft", p6a="Tom Mid", s1=dict(w="Oct Sqr", cut=44, egt=66), s2=dict(w="Vox Oh", cut=80, egt=104, aeg=1)),
        dict(p1="x... .... ..x. ....\nx... .... .x.. ..x.", p2=".... .... x... .... x2", p4="..x. ..x. ..x. ..xo x2", p6a="...x .... .x.. ..x. x2",
             s1="x... ...x ..x. .... x2", s2="x... .... .... ....\n.... .... .... ....", ac="x... x... .... x... x2"),
        tune=dict(p6a=[-5, -7, -2], s1=["G1", "A#1", "C2"], s2=["G3"]), gate=dict(s1=[3, 1, 4], s2=[32]), ddep=56, dtime=110, swing=53, **fx(PHA, 20, 90, "p4", "s2"))
pattern("Run Club", kit(p1="Kick Drive", p3="Hat Tight", s1=dict(w="Hot Saw", cut=55, res=78, egi=36, egt=30, drv=60)),
        dict(p1=FOUR, p5a=BACK, p3="x.xx x.xx x.xx x.xx", p4=OFFS, s1="xxxx xxxx xxxx xxxx", ac="..x. ..x. ..x. ..x.", sa="x..x ..x. .x.. x.x."),
        tune=dict(s1=["E2", "E2", "E3", "E2", "G2", "E2", "D2", "E2"]), gate=dict(s1=["1/2", "1/4"]),
        moves=dict(s1=(dict(cut=wave(34, 100, 64)), SMOOTH)), **fx(COMP, 60, 40, "p1", "p3"))
pattern("Glass Hours", kit(p1="Kick Soft", p2="Rim Tick", s1=dict(w="FM Reed", egt=60, aeg=0, cut=82), s2=dict(w="Soft Uni", cut=66, egt=100, egi=-24, aeg=1, level=80)),
        dict(p1="x... .... x... .... x2", p2=".... x... .... x... x2", s1="x..x ..x. ...x ..x.\n.x.. x... x..x .x..", p3=OFFS + " x2",
             s2="x... .... .... ....\n.... .... .... ....", ac="x... .... x... .... x2", sa="x... ...x .... ..x. x2"),
        tune=dict(s1=["C4", "D#4", "G4", "A#4", "C5", "G4", "F4", "D#4"], s2=["C3"]), gate=dict(s1=[1, 2], s2=[32]), ddep=50, dtime=110, **fx(REV, 90, 75, "s1", "s2"))
pattern("Triple Scoop", kit(p3="Shaker", p6b="Conga Lo", s1=dict(BASS, w="Triangle", cut=90)), dict(p1="x.....x..x..", p2="...x.....x..", p3="xoxxoxxoxxox", p6b=".xx...x..xx.",
             s1="x..x.x...x..", ac="x..x..x..x..", sa="x.....x....."),
        tune=dict(s1=["C2", "G2", "A#1", "C2"]), gate=dict(s1=[2]), scale=2, ddep=14, dtime=42, **fx(COMP, 60, 40, "p1", "p2"))
pattern("Robot Parade", kit(p1="Kick Hard", p2="Clap Short", p6b="FM Metal", s1=dict(w="Sync 2", cut=70, res=30, egi=36, egt=34), s2=dict(w="Ring", egt=36, aeg=0, pan=22)),
        dict(p1=FOUR, p2=BACK, p3="xxx. xxx. xxx. xx3.", p6b="..x. ..x. ...x .x..", s1="x.x. x..x .x.. x.x.", s2=".... ..x. .... .x..", ac="..x. .... ..x. ....", sa="x... .... x... ...."),
        tune=dict(p6b=[0, 0, -12, 7], s1=["C2", "C2", "C3", "F#2", "C2", "A#1"], s2=["C4", "F#4"]), gate=dict(s1=["1/2"], s2=[1]), **fx(RING, 56, 80, "p6b", "s2"))
pattern("Rust Elevator", kit(p6b="Conga Slap", s1=dict(w="FM Growl", cut=60, res=35, egi=24, egt=50, drv=45)),
        dict(p1="x... ..x. x... x...", p2=BACK, p3=EIGHTS, s1="x..x ..x. .x.. x.x.", p6b="..x. .x.. ..x. ...x", ac="x... ...x .... x...", sa="x... ..x. .... x..."),
        tune=dict(s1=["F1", "F1", "G#1", "A#1", "F1", "D#1"]), gate=dict(s1=[2, 1, 2]), **fx(DIST, 70, 55, "s1"))
pattern("Eight Bit Rain", kit(p2="Snr Snap", p3="Hat Tight", p6a="Blip", s1=dict(w="Pulse 12", egt=30, aeg=0, cut=100)),
        dict(p1="x..x .... x.x. ....", p2=BACK, p3="x.xx x.xx x.xx x4xx", p6a="..x. .x.. ...x ..x.", s1="x.xx .x.x x.x. xxx.", ac="x... .... x... ....", sa="x... x... x... x..."),
        tune=dict(p6a=[12, 7, 15, 3], s1=["E5", "B4", "G4", "E4", "A4", "D5", "B4", "G5"]), gate=dict(s1=["1/2"]), swing=56,
        **fx(DEC, 70, 60, "p3", "p6a", "s1"), effect=dict(edit1=wave(40, 100, 64)))
pattern("Heavy Lorry", kit(p1="Kick Boom", p2="Snr Fat", s1=dict(w="Power", cut=52, res=25, drv=75, egt=60), s2=dict(w="Sub Saw", cut=36, egt=70)),
        dict(p1="X... .... X... .... x2", p2=".... .... x... .... x2", p3="x.x. x.x. x.x. x.x. x2", s1="x... ...x ..x. ...x x2", s2="x... .... .... .... x2",
             ac="x... x... x... x... x2", sa="x... .... ..x. .... x2"),
        tune=dict(s1=["E2", "E2", "G2", "A2"], s2=["E1", "D1"]), gate=dict(s1=[6, 1, 4, 1], s2=[12]), **fx(DIST, 50, 60, "p1", "s1"))
pattern("Skip Rope", kit(p3="Hat Soft", p5a="Clap Short", p6b="Bongo Hi", s1=dict(w="Organ", egt=40, aeg=0), s2=dict(w="Clav", cut=88, egt=34, aeg=0, pan=-24)),
        dict(p1="x.x. ...x .x.. ....\nx.x. ...x .x.. x...", p5a=BACK + " x2", p3="xxxx xxxx xxxx xxxx x2", p6b=".... ..x. .... ..x. x2",
             s1="x... ..x. .x.. .... x2", s2="..x. x.x. ..x. x.x. x2", ac="x.x. .x.. x.x. .x.. x2", sa="..x. .... ..x. .... x2"),
        tune=dict(s1=["G2", "C3", "D3"], s2=["B3", "D4", "E4", "G4", "F#4", "D4"]), gate=dict(s1=[2], s2=["1/2"]), swing=64, ddep=16, dtime=25, **fx(REV, 35, 50, "p5a", "s2"))
pattern("Half Moon", kit(p1="Kick Soft", p2="Snr Long", s1=dict(w="Three Oct", cut=40, res=30, egt=90, aeg=1), s2=dict(w="Maj 7", cut=68, egi=-30, egt=96, aeg=1, level=76)),
        dict(p1="x... .... .... .... x2", p2=".... .... x... .... x2", p4=OFFS + " x2", s1="x... .... ..x. .... x2", s2="x... .... .... ....\nx... .... .... ....",
             ac="x... .... x... .... x2"),
        tune=dict(s1=["A1", "G1", "F1", "E1"], s2=["A3", "F3"]), gate=dict(s1=[8, 6], s2=[16]), ddep=36, dtime=80, **fx(PIT, 39, 96, "s2"))
pattern("Reso Alley", kit(s1=dict(w="Reso Saw", cut=48, res=92, egi=40, egt=38), s2=dict(w="Thin Saw", cut=60, egt=30, aeg=0, pan=26)),
        dict(p1="x... ..x. ..x. ....", p2=BACK, p3="xoxo xoxo xoxo xoxo", s1="..x. .x.. ..x. ..xx", s2="x... ...x .... x...", ac="x... ..x. x... ..x.", sa="..x. .... ..x. ...x"),
        tune=dict(s1=["D2", "F2", "A2", "D3", "C3"], s2=["D4", "A3", "F4"]), gate=dict(s1=[1], s2=["1/2"]), swing=56, **fx(RES, 64, 70, "s2"))
pattern("Tin Orchard", kit(p6a="Wood Hi", p6b="Conga Hi", p5b="Claves", p3="Shaker", s1=dict(w="Sine", egt=44, aeg=0), s2=dict(w="FM Hollow", egt=40, aeg=0, cut=86)),
        dict(p1="x... .... x... ....", p6a="x.x. .xx. x.x. .x..", p6b=".x.x x..x .x.x x..x", p5b="...x ...x ...x ..x.", p3="xxxx xxxx xxxx xxxx",
             s1="x... ..x. .... x...", s2="..x. .... .x.x ....", ac="x..x ..x. x..x ..x.", sa="x... .... x... ...."),
        tune=dict(p6a=[0, -4, 3], p6b=[0, 2, -5], s1=["C2", "G1", "A#1"], s2=["G4", "C5", "D#5"]), gate=dict(s1=[2], s2=[1]), swing=54, **fx(REV, 30, 45, "p6a", "p6b", "s2"))
pattern("Midnight Bakery", kit(p1="Kick Deep", s1=dict(BASS, w="Pulse 25", cut=54), s2=dict(w="Min 7", cut=72, egt=56, aeg=0)),
        dict(p1="x... x... x... x... x2", p2=BACK + " x2", p3="..xx ..xx ..xx ..xx x2", p4=OFFS + " x2", s1="x..x ..x. x.x. ..x. x2",
             s2="..x. .... ..x. ....\n..x. .... ..x. .x..", ac="x... ..x. x... ..x. x2", sa="x... .... ..x. .... x2"),
        tune=dict(s1=["F2", "F2", "G#2", "A#2", "C3", "D#2"], s2=["F3", "D#3", "C#3", "D#3", "F3"]), gate=dict(s1=[1, "1/2"], s2=[3]),
        ddep=26, dtime=42, **fx(MOD, 70, 50, "s2"))
pattern("Cold Start", kit(p1="Kick Hard", p3="Hat Tight", p6b="Zap", s1=dict(w="Swarm", cut=30, res=45, egt=80, aeg=1)),
        dict(p1="x... x... x... x... x2", p3="..x. ..x. ..x. ..x. x2", p2=".... .... .... ....\n.... .... .... x4x4", p6b=".... .... ..x. .... x2",
             s1="x... .... .... ....\nx... .... .... ....", ac="x... x... x... x... x2"),
        tune=dict(s1=["D2", "D2"]), gate=dict(s1=[16]), moves=dict(s1=(dict(cut=ramp(20, 118, 64), res=ramp(30, 90, 64)), SMOOTH)), **fx(REV, 55, 55, "p6b"))
pattern("Slow Ferry", kit(p1="Kick Soft", p2="Snr Dry", s1=dict(w="Two Saws", cut=42, res=30, egt=66, aeg=1, pitch=50), s2=dict(w="Vox Ah", cut=76, egt=88, aeg=0, pan=18)),
        dict(p1="x..o .... ..x. .o..\nx... ...x ..xo ....", p2=".... X... .-.. X..-\n.... X..- .-.. X.-.", p3="x.xo x.xo x.xo x.x2 x2",
             s1="x... ..x. x... .x.. x2", s2=".... .... x... ....\n.... .... .... x...", ac="x... x... ..x. x... x2", sa="x... .... x... .... x2"),
        tune=dict(s1=["C2", "D#2", "F2", "A#1"], s2=["C4", "A#3"]), gate=dict(s1=[8, 3, 6, 4], s2=[6]), swing=62, ddep=20, dtime=59, **fx(COMP, 55, 60, "p1", "p2", "p3"))
pattern("Pocket Storm", kit(p2="Snr Snap", p4="Hat Sizzle", s1=dict(w="Fat Pulse", cut=58, res=55, egi=34, egt=28)),
        dict(p1="x..x .... x... .x..", p2=BACK, p3="x2xx 4xx2 xx3x x846", p5a=".... .... .... x.x.", s1="x.xx .x.x ..xx .x.x", ac="x... x... x... x...", sa="x... ..x. .... x..."),
        tune=dict(s1=["G1", "G2", "G1", "A#1", "D2", "F2", "G2", "G1", "C2"]), gate=dict(s1=["1/2"]), scale=1, **fx(FLA, 64, 90, "p3"))
pattern("Radio Attic", kit(p1="Kick Knock", p6a="Scr Baby", s1=dict(w="Drawbar", egt=50, aeg=0), s2=dict(w="Tune Noise", cut=100, egt=30, aeg=0, level=70)),
        dict(p1="x... .... x... .... x2", p2=BACK + " x2", p3="x.x. xx.x .x.x x.x. x2", p6a="...x .... ..x. .... x2", s1="x..x ..x. ..x. x...\nx..x ..x. .... ....",
             s2="..x. .... .... .x..\n..x. .... .... x.x.", ac="x... .... x... .... x2", sa="x... .... x... .... x2"),
        tune=dict(s1=["A#2", "D3", "F3", "G3", "F3"], s2=["C4", "G4", "C5"]), gate=dict(s1=[2], s2=[1]), **fx(DEC, 40, 40, "s1", "p6a"), ddep=20, dtime=42)
pattern("Lantern Walk", kit(p1="Kick Soft", p6a="Tom Floor", p6b="Udu", s1=dict(w="Organ Oct", cut=70, egt=74), s2=dict(w="FM Glass", egt=66, aeg=0, pan=-18)),
        dict(p1="x... ..x. .... x...", p6a=".... x... ..x. ....", p6b="..x. .... .x.. ..x.", p4=OFFS + " x2", s1="x... .... ..x. ....\n.... x... .... ....",
             s2="..x. .x.. .... ..x.\n.x.. .... x... ....", ac="x... .... x... .... x2"),
        tune=dict(p6b=[0, -5], s1=["E2", "B1", "D2"], s2=["B4", "G4", "E4", "F#4", "A4"]), gate=dict(s1=[6], s2=[2]), ddep=44, dtime=93, **fx(REV, 80, 60, "s2", "p6a"))
pattern("Gutter Funk", kit(p2="Snr Dry", s1=dict(w="Square", cut=50, res=66, egi=48, egt=34, drv=25)),
        dict(p1="x.x. .... ..x. .x..", p2=".... x..o .o.. x..o", p3="xoxx xoxx xoxx xox3", s1="x..x ..x. ..x. x.x.", ac="x... x... ..x. x...", sa="x... ..x. .... x..."),
        tune=dict(s1=["E2", "E3", "E2", "D3", "B2", "E2"]), gate=dict(s1=["3/4", "1/2"]), swing=59, **fx(FIL, 80, 40, "s1"), effect=dict(edit1=wave(56, 110, 64, 4)))
pattern("Fairground", kit(p5a="Clap Short", s1=dict(w="Sync Sqr", cut=74, egt=32, aeg=0), s2=dict(w="Oct Saw", cut=50, egt=40)),
        dict(p1=FOUR, p5a=BACK, p3=OFFS, s1="x.x. x.x. x.x. x.x.", s2="x... x... x... x...", ac="x... x... x... x...", sa="x... .... x... ...."),
        tune=dict(s1=["C4", "E4", "G4", "C5", "F4", "A4", "G4", "E4"], s2=["C2", "G1", "F1", "G1"]), gate=dict(s1=["3/4"], s2=[2]), ddep=28, dtime=25, **fx(FLA, 40, 30, "s1"))
pattern("Iron Sleep", kit(p1="Kick Long", p2="Snr Wide", p4="Cym Dark", p6a="Tom Sub", s1=dict(w="Sus Chord", cut=56, egi=-40, egt=110, aeg=1), s2=dict(w="Sub Saw", cut=32, egt=90, aeg=1)),
        dict(p1="x... .... .... ..x.\n.... ..x. .... ....", p2=".... .... x... .... x2", p4="x... .... .... ....\n.... .... .... ....", p6a=".... .... .... .x.x x2",
             s1="x... .... .... ....\n.... .... .... ....", s2="x... .... .... ....\nx... .... .... ....", ac="x... .... x... .... x2"),
        tune=dict(s1=["C3"], s2=["C1", "A#0"]), gate=dict(s1=[32], s2=[16]), ddep=48, dtime=84, **fx(REV, 100, 80, "p2", "p4", "s1"))
pattern("Kettle On", kit(p3="Shaker", p5a="Guiro", p6b="Bongo Lo", s1=dict(w="Fifth Sqr", cut=60, egt=36)),
        dict(p1="x..x ..x. x..x ..x.", p2="..x. ..x. .x.. .x..", p3="xxxx xxxx xxxx xxxx", p6b="x.x. .x.x ..x. x..x", p5a=".... .... x... ....",
             s1="x... ..x. ..x. x...", ac="x... x... x... x...", sa="..x. .... ..x. ...."),
        tune=dict(p6b=[0, 0, 7, -2], s1=["D2", "F2", "G2", "A2"]), gate=dict(s1=[1]), moves=dict(p6b=(dict(pan=wave(10, 118, 64, 4)), SMOOTH)), **fx(FIL, 90, 30, "p3", "p6b"))
pattern("Door Knocker", kit(p1="Kick Hard", p6a="Wood Lo", s1=dict(w="Key Chord", cut=66, egt=42, aeg=0)),
        dict(p1="x..x ..x. x... .x..", p2=BACK, p3=EIGHTS, p6a="..xx .... .xx. ....", s1="x... .x.. ..x. ....", ac="x..x x... x... x...", sa="x... .... ..x. ...."),
        tune=dict(p6a=[-7, -5, 0, -2], s1=["C3", "A2", "F3"]), gate=dict(s1=[3, 2, 4]), swing=57, ddep=22, dtime=33, **fx(COMP, 75, 25, "p1", "p2", "p6a"))
pattern("Comet Tail", kit(p1="Kick Fall", p2="Snr Air", p4="Rev Cym", p6a="Laser", s1=dict(w="Sync Fat", cut=62, res=48, egi=50, egt=70), s2=dict(w="Noise", cut=40, res=60, egi=-50, egt=90, aeg=1, level=60)),
        dict(p1=FOUR + " x2", p2=BACK + " x2", p4=".... .... .... x...\n.... .... .... ....", p6a=".... .... .... ....\n.... .... ..x. ....", s1="x..x ..x. x..x ..x. x2",
             s2=".... .... .... ....\nx... .... .... ....", ac="x... x... x... x... x2", sa="x... .... x... .... x2"),
        tune=dict(s1=["B1", "B1", "D2", "F#2", "A1"]), gate=dict(s1=[2], s2=[16]), ddep=40, dtime=59, **fx(MOD, 40, 80, "s1"))
pattern("Drum School", kit(p6a="Tom High", p6b="Tom Low", p4="Hat Open"),
        dict(p1="x... ..x. x.x. ....\nx... ..x. x.x. ..x.", p2=".... x..- .-.. x...\n.... x..- .-.. x.-x", p3="x.x. x.x. x.x. x... x2", p4=".... .... .... ..x. x2",
             p6a=".... .... .... ....\n.... .... ..x. xx..", p6b=".... .... .... ....\n.... .... .... ..xx", ac="x... x... x... x... x2"),
        swing=54, **fx(REV, 35, 55, "p2", "p6a", "p6b"))
pattern("Acid Gravel", kit(p1="Kick Tight", p3="Hat Grit", s1=dict(w="Saw", cut=38, res=104, egi=44, egt=36, drv=40, pitch=40)),
        dict(p1=FOUR, p3="..x. ..x. ..x. ..xx", p5a=BACK, s1="xxx. xx.x x.xx .xxx", ac="..x. ..x. ..x. ..x.", sa="x... ..x. .x.. ..x."),
        tune=dict(s1=["C2", "C2", "C3", "C2", "D#2", "C2", "A#2", "G2", "C2"]), gate=dict(s1=["1/2", "1.5", "1/2", "1/2"]), moves=dict(s1=(dict(cut=wave(20, 92, 64)), SMOOTH)), **fx(DIST, 40, 70, "s1"))
pattern("Brick Orchid", kit(p1="Kick Snap", p2="Snr Brush", p5b="Stick", s1=dict(w="Soft Uni", cut=58, egt=58, aeg=0), s2=dict(w="Maj Chord", cut=62, res=30, egt=62, aeg=0, pan=-12)),
        dict(p1="x... ...x ..x. ....", p2=".... x... .... x...", p3="x.ox .ox. x.ox .ox.", p5b="..x. .... .x.. ..x.", s1="x..x ...x ..x. ....", s2=".... ..x. .... x...", ac="x... ..x. x... ....", sa="x... .... ..x. ...."),
        tune=dict(s1=["G1", "A#1", "D2", "C2"], s2=["D#3", "F3"]), gate=dict(s1=[2, 1, 3, 1], s2=[3]), swing=60, ddep=20, dtime=42, **fx(REV, 50, 55, "p2", "s2"))
pattern("Signal Ditch", kit(p1="Kick Click", p2="Snr Buzz", p3="Hat Wire", p6a="FM Drip", p6b="Snr Ring", s1=dict(w="FM Brass", cut=66, res=20, egt=30, aeg=0)),
        dict(p1="x.x. .... x..x ....", p2=BACK, p3="xx.x xx.x xx.x xx8.", p6a="...x ..x. ...x .x..", p6b=".... .... .... ..x.", s1="..x. x..x .x.. x.x.", ac="x... x... x... x...", sa="..x. .... .x.. ...."),
        tune=dict(p6a=[0, 7, -5, 12], s1=["A2", "A2", "C3", "E3", "G2"]), gate=dict(s1=[1, "1/2"]), **fx(MOD, 26, 60, "p6a", "s1"))
pattern("Green Room", kit(p1="Kick Round", p2="Snr Paper", p5a="Clap Dark", p6a="Kalimba", s1=dict(w="Square", cut=36, res=25, egt=74, aeg=1), s2=dict(w="Vox Ah", cut=64, egt=100, egi=-20, aeg=1, level=72)),
        dict(p1="x... .... x.x. .... x2", p2=".... x... .... x... x2", p3="..o. ..o. ..o. ..o. x2", p6a="x..x ..x. .x.. x...\n..x. .x.. x..x ..x.", s1="x... ..x. x... ..x. x2",
             s2="x... .... .... ....\n.... .... .... ....", ac="x... .... x... .... x2"),
        tune=dict(p6a=[0, 3, 7, 10, 7, 3], s1=["D2", "D2", "A1", "C2"], s2=["F3"]), gate=dict(s1=[4, 2], s2=[32]), swing=56, ddep=38, dtime=76, **fx(REV, 70, 60, "p6a", "s2"))
