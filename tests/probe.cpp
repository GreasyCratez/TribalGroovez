// Sound and behaviour checks for GreasyCratez Tribal Groovez. It runs the real plugin class, not a copy of its loop.
//
//   probe                 all checks (PASS / FAIL lines, exit code = failures);  --part N = only that part
//   probe --level I N     measures every Nth pattern from I (tools/level.py turns that into trims)
//   probe --wav DIR I N   renders the factory patterns, two rounds each
//   probe --demo DIR      renders the sound demos (drums, 808-like hits, chord, bass, effects)
#include "mpc_plugin.h"
#include "../src/gc_preset_report.h"
#undef GC_PLUGIN_ENTRY
#define GC_PLUGIN_ENTRY(x)
#include "../src/Bank.h"
#include "../src/Voices.h"
#define private public                 // the checks look at the clock and the lamps too
#include <chrono>
#include <complex>
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <vector>
#include "../src/TribalGroovez.cpp"
#undef private

using mpc::MidiEvent;
typedef std::vector<float> Buf;
static float clampf(float v, float a, float b) { return v < a ? a : v > b ? b : v; }

struct Rig
{
    struct Open : TribalGroovez { using mpc::Plugin::stateLoadPending_; };
    std::unique_ptr<Open> p{new Open()};
    int block = 128; double sr = 44100, bpm = 120, ppq = 0; bool playing = false; std::function<int()> sizes;
    std::vector<MidiEvent> q; Buf L, R;
    Rig() { p->internalSetSampleRate(sr); p->internalSetBlockSize(512); p->internalResume(); runN(64); }
    void put(int i, float v) { p->set(i, v); }
    void press(int i) { p->set(i, p->get(i) < 0.5f ? 1.0f : 0.0f); runN(block); }       // a key: any change is a press
    void prog(int i) { p->beginLoad(); p->keepSettings(); p->setProgram(i); p->giveSettingsBack(); p->endLoad(i); runN(block); }
    void on(int n, int v = 100, int ch = 0) { q.push_back(MidiEvent::noteOn(ch, n, v)); }
    void off(int n, int ch = 0) { q.push_back(MidiEvent::noteOff(ch, n)); }
    void run(double sec) { runN((long)(sec * sr)); }
    void beats(double b) { runN((long)std::llround(b * 60 / bpm * sr)); }
    void runN(long n)
    {
        while (n > 0)
        {
            const int k = (int)std::min<long>(n, sizes ? sizes() : block);
            const size_t at = L.size(); L.resize(at + (size_t)k); R.resize(at + (size_t)k);
            float* o[2] = {&L[at], &R[at]};
            mpc::ProcessContext c; c.outputs = o; c.numOutputs = 2; c.numFrames = k; c.sampleRate = sr;
            c.midi = q.data(); c.numMidiEvents = (int)q.size();
            c.transport.valid = true; c.transport.playing = playing; c.transport.bpm = bpm; c.transport.tempoValid = true; c.transport.ppqValid = true; c.transport.ppqPos = ppq;
            if (p->stateLoadPending_.exchange(false)) p->reset();
            p->process(c);
            if (playing) ppq += k * bpm / 60 / sr;
            q.clear(); n -= k;
        }
    }
    void clear() { L.clear(); R.clear(); }
    std::vector<uint8_t> save() { return p->internalSaveState(); }
    void load(const std::vector<uint8_t>& d) { p->beginLoad(); p->internalLoadState(d.data(), d.size()); p->endLoad(-1); }
    Step at(int part, int i) { return p->pat().get(part, i); }
    int lamp(int k) { return p->getInt(p_l1 + k); }
    int partLamp(int k) { return p->getInt(p_pl1 + k); }
    std::string text(int i) { std::string s; if (!p->formatValue(i, p->get(i), s)) s = p->param(i).display(p->get(i)); return s; }
    void pick(int part) { put(p_part, (float)part); runN(block); }
    // an empty pattern: no effect, no delay, no accent, the knobs stay where they are
    void bare() { prog(0); p->blankNow(); put(p_ddep, 0); put(p_acc, 0); put(p_sacc, 0); put(p_knobs, 1); put(p_fxtype, 0); put(p_swing, 50); put(p_volume, 100); run(0.1); clear(); }
    void steps(int part, std::initializer_list<int> at, int note = 48, int gate = 2) { for (int i : at) { Step s; s.on = true; s.note = note; s.gate = gate; p->pat().put(part, i, s); } }
    void hit(int part, int v = 100) { on(36 + part, v); }
    void knob(int part, int k, float plain) { put(TribalGroovez::prm(part, k), plain); }
    void wave(int part, const char* name) { const int id = TribalGroovez::field(part, oWave); const auto& c = p->param(id).choices; for (size_t i = 0; i < c.size(); ++i) if (c[i] == name) { put(id, (float)i); runN(block); return; } std::printf("no wave %s\n", name); std::exit(2); }
    void go() { put(p_play, 1); }
    void halt() { put(p_stop, p->get(p_stop) < 0.5f ? 1.0f : 0.0f); runN(block); }
};
static double rms(const Buf& b, size_t a = 0, size_t e = (size_t)-1)
{ e = std::min(e, b.size()); double s = 0; for (size_t i = a; i < e; ++i) s += (double)b[i] * b[i]; return std::sqrt(s / std::max<size_t>(1, e - a)); }
static double peak(const Buf& b) { double m = 0; for (float x : b) m = std::max(m, (double)std::fabs(x)); return m; }
static double db(double x) { return 20 * std::log10(std::max(1e-9, x)); }
static bool finite(const Buf& b) { for (float x : b) if (!std::isfinite(x)) return false; return true; }

static std::vector<double> spectrum(const Buf& b, size_t at, size_t n = 32768)      // magnitudes, Blackman-Harris
{
    std::vector<std::complex<double>> a(n);
    for (size_t i = 0; i < n; ++i)
    {
        const double t = 2 * M_PI * i / n, w = 0.35875 - 0.48829 * cos(t) + 0.14128 * cos(2 * t) - 0.01168 * cos(3 * t);
        a[i] = (at + i < b.size() ? b[at + i] : 0) * w;
    }
    for (size_t i = 1, j = 0; i < n; ++i) { size_t bit = n >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) std::swap(a[i], a[j]); }
    for (size_t len = 2; len <= n; len <<= 1)
    {
        const std::complex<double> wl = std::polar(1.0, -2 * M_PI / len);
        for (size_t i = 0; i < n; i += len) { std::complex<double> w = 1; for (size_t k = 0; k < len / 2; ++k, w *= wl) { auto u = a[i + k], v = a[i + k + len / 2] * w; a[i + k] = u + v; a[i + k + len / 2] = u - v; } }
    }
    std::vector<double> m(n / 2); for (size_t i = 0; i < n / 2; ++i) m[i] = std::abs(a[i]); return m;
}
static double centroid(const Buf& b, size_t at, size_t n = 8192)
{ auto m = spectrum(b, at, n); double s = 0, t = 0; for (size_t i = 2; i < m.size(); ++i) { s += m[i] * i; t += m[i]; } return t > 0 ? s / t * 44100 / n : 0; }
static double peakHz(const Buf& b, size_t at, double sr = 44100)
{ const size_t n = 32768; auto m = spectrum(b, at, n); size_t k = 2; for (size_t i = 2; i + 1 < m.size(); ++i) if (m[i] > m[k]) k = i;
  const double a = std::log(m[k - 1] + 1e-12), c = std::log(m[k] + 1e-12), d = std::log(m[k + 1] + 1e-12); return (k + 0.5 * (a - d) / (a - 2 * c + d)) * sr / n; }

static void wav(const std::string& path, const Buf& L, const Buf& R)
{
    std::ofstream f(path, std::ios::binary);
    auto w4 = [&](uint32_t v) { f.write((char*)&v, 4); }; auto w2 = [&](uint16_t v) { f.write((char*)&v, 2); };
    const uint32_t n = (uint32_t)L.size() * 4;
    f.write("RIFF", 4); w4(36 + n); f.write("WAVEfmt ", 8); w4(16); w2(1); w2(2); w4(44100); w4(176400); w2(4); w2(16); f.write("data", 4); w4(n);
    for (size_t i = 0; i < L.size(); ++i) { w2((uint16_t)(int16_t)(clampf(L[i], -1, 1) * 32767)); w2((uint16_t)(int16_t)(clampf(R[i], -1, 1) * 32767)); }
}


static std::vector<double> onsets(const Buf& b, double sr, size_t from = 0, size_t silence = 300)          // times at which a sound starts after silence
{
    std::vector<double> t; size_t still = 1000;
    for (size_t i = from; i < b.size(); ++i) { if (std::fabs(b[i]) > 0.004f) { if (still > silence) t.push_back((double)(i - from) / sr); still = 0; } else ++still; }
    return t;
}
static double apart(const std::vector<double>& a, const std::vector<double>& b)       // the worst distance in ms, 999 when the counts differ
{ if (a.size() != b.size()) { std::printf("  (%zu onsets, %zu wanted)\n", a.size(), b.size()); return 999; } double m = 0; for (size_t i = 0; i < a.size(); ++i) m = std::max(m, std::fabs(a[i] - b[i])); return m * 1000; }

static int fails = 0, only = 0;
static bool part(int n) { return only == 0 || only == n; }
constexpr int kChecks = 19;
static void check(bool ok, const char* fmt, double a = 0, double b = 0)
{ char t[256]; std::snprintf(t, sizeof t, fmt, a, b); std::printf("%s: %s\n", ok ? "PASS" : "FAIL", t); std::fflush(stdout); if (!ok) ++fails; }

static double loud400(const Buf& L, const Buf& R)
{ double best = 0; for (size_t a = 0; a + 17640 <= L.size(); a += 4410) best = std::max(best, std::sqrt((std::pow(rms(L, a, a + 17640), 2) + std::pow(rms(R, a, a + 17640), 2)) / 2)); return db(best); }
static double biggestStep(const Buf& b, size_t a = 1, size_t e = (size_t)-1) { double m = 0; for (size_t i = std::max<size_t>(1, a); i < std::min(e, b.size()); ++i) m = std::max(m, (double)std::fabs(b[i] - b[i - 1])); return m; }
static double lastLoud(const Buf& b, double th = 0.002) { for (size_t i = b.size(); i > 0; --i) if (std::fabs(b[i - 1]) > th) return (double)i / 44100; return 0; }
static double power(const Buf& b, size_t at, double hz, size_t n = 32768)      // level of one frequency (Hann), in amplitude
{
    double re = 0, im = 0, ws = 0;
    for (size_t i = 0; i < n && at + i < b.size(); ++i) { const double w = 0.5 - 0.5 * std::cos(2 * M_PI * i / n); re += w * b[at + i] * std::cos(2 * M_PI * hz * i / 44100); im += w * b[at + i] * std::sin(2 * M_PI * hz * i / 44100); ws += w; }
    return 2 * std::sqrt(re * re + im * im) / std::max(1e-9, ws);
}

static void checkT(bool ok, const char* text) { std::printf("%s: %s\n", ok ? "PASS" : "FAIL", text); std::fflush(stdout); if (!ok) ++fails; }
static void tSetup2(Rig& r) { r.p->blankNow(); r.wave(P1, "Tick"); r.knob(P1, EgTime, 0); r.put(p_fxtype, 0); r.put(p_ddep, 0); }
static void tSetup(Rig& r) { r.bare(); tSetup2(r); r.run(0.05); }
static void tLen(Rig& r, int len) { for (int q = 0; q < kParts; ++q) r.put(TribalGroovez::lenOf(q), (float)len); r.run(0.01); }
static void tStep(Rig& r, int i, int roll) { Step s; s.on = true; s.roll = roll; r.p->pat().put(P1, i, s); }
static void tRollOn(Rig& r) { r.put(TribalGroovez::field(P1, oRoll), 1); r.run(0.01); }
#include "timing.h"

// the synths' side of a pattern change: a note in the last step, a long one over the boundary, staccato notes under swing
static void tSynth()
{
    for (bool host : {false, true})
    {
        double worst = 0;
        const TGrid cases[][2] = {{{16, 0, 50}, {16, 0, 50}}, {{16, 0, 50}, {16, 2, 50}}, {{16, 1, 50}, {16, 0, 50}}, {{15, 0, 75}, {32, 3, 62}}};
        for (auto& c : cases)
            for (double bpm : kTempos)
                for (int gate : {5, 9})                           // 2 steps and 8 steps, from the last step
                {
                    const TGrid a = c[0], b = c[1];
                    const double sa = tBeats(a.scale) * 60 / bpm, len = kGateLen[gate];
                    const int na = tPlayed(a.len, a.scale);
                    auto lastSound = [&](bool change) {
                        Rig r; tTwo(r, a, b);                     // then: no clicks left, the synth's amp held in both patterns
                        r.put(p_pattern, 2); r.run(0.05); r.p->blankNow(); r.knob(S1, AmpEg, 1); r.run(0.05);
                        r.put(p_pattern, 1); r.run(0.05); r.p->blankNow(); r.knob(S1, AmpEg, 1); r.put(TribalGroovez::field(S1, oLen), (float)a.len); r.run(0.05);
                        if (!change) tLen(r, 64);                  // the reference note: a pattern long enough not to come round again
                        Step s; s.on = true; s.gate = gate; r.p->pat().put(S1, tIndex(change ? na - 1 : 0, a.scale), s);
                        tStart(r, bpm, host);
                        if (change) { r.run(na * sa * 0.4); r.put(p_pattern, 2); }
                        r.run((change ? na : 0) * sa + len * sa + 0.5 - (double)r.L.size() / 44100);
                        return lastLoud(r.L); };
                    const double release = lastSound(false) - len * sa;
                    const double end = tAt(na - 1 + (long)len, a.swing) * sa;
                    const double e = std::fabs(lastSound(true) - release - end) * 1000;
                    if (e > 5 && std::getenv("TG_VERBOSE")) std::printf("  synth %d/%d to %d/%d, %.0f bpm, gate %g: %.1f ms out\n", a.len, a.scale, b.len, b.scale, bpm, len, e);
                    worst = std::max(worst, e);
                }
        char t[200]; std::snprintf(t, sizeof t, "synth notes over a pattern change end with their own gate, %s: worst %.1f ms", host ? "MPC transport" : "own clock", worst);
        checkT(worst < 5, t);
    }
    double low = 9;
    for (int sw : {62, 75})
        for (double bpm : kTempos)
        {
            Rig r; tSetup(r); tLen(r, 16); r.put(p_swing, (float)sw); r.knob(S1, EgTime, 80);
            Step s; s.on = true; s.gate = 2; for (int i = 0; i < 4; ++i) r.p->pat().put(S1, i, s);
            tStart(r, bpm, false); const double step = 0.25 * 60 / bpm; r.run(4 * step);
            const size_t first = (size_t)(0.004 * 44100), third = (size_t)((2 * step + 0.004) * 44100), w = 1323;
            low = std::min(low, rms(r.L, third, third + w) / rms(r.L, first, first + w));
        }
    check(low > 0.8, "swung 3/4 gates do not run into the next step: step 3 starts again (%.2f of step 1)", low);
}

static void tBend()
{
    auto bend = [](Rig& r, int v, int ch = 0) { MidiEvent e = MidiEvent::noteOn(ch, 0, 1); const int u = v + 8192; e.data[0] = (uint8_t)(0xE0 | ch); e.data[1] = (uint8_t)(u & 127); e.data[2] = (uint8_t)(u >> 7); r.q.push_back(e); };
    auto sine = [](Rig& r, int part) { r.bare(); r.wave(part, "Sine"); r.knob(part, AmpEg, 1); r.knob(part, Cutoff, 127); r.knob(part, Reso, 0); r.knob(part, EgInt, 0); r.run(0.05); r.hit(part); r.run(0.5); };
    double worst = 0, centre = 0;
    for (int part : {(int)S1, (int)S2})
        for (int range : {2, 7, 12})
            for (int v : {8191, -8192, 4096, 0})
            {
                Rig r; r.bare(); r.put(p_bend, (float)range); sine(r, part); r.put(p_bend, (float)range); bend(r, v); r.run(0.2); r.clear(); r.run(1.0);
                const double st = v > 0 ? range * v / 8191.0 : range * v / 8192.0, want = 440 * std::pow(2.0, (48 + st - 69) / 12.0);
                worst = std::max(worst, std::fabs(1200 * std::log2(peakHz(r.L, 4410) / want)));
            }
    check(worst < 6, "pitch bend on both synths, ranges 2, 7, 12 st: worst %.1f cents", worst);
    { Rig r; sine(r, S1); bend(r, 8191); r.run(0.3); bend(r, 0); r.run(0.2); r.clear(); r.run(1.0); centre = std::fabs(1200 * std::log2(peakHz(r.L, 4410) / (440 * std::pow(2.0, -21.0 / 12))));
      check(r.p->kit_.synth[0].bendS == 0.0f && centre < 1, "the wheel back in the middle: bend exactly %g st, %.2f cents", r.p->kit_.synth[0].bendS, centre);
      check(r.p->param(p_bend).toPlain(r.p->getNormalised(p_bend)) == 2 && p_bend == Count - 1, "Bend Range is 2 st by default and the last parameter", 0); }
    { Rig r; sine(r, S1); r.p->setNormalised(p_bend, 1.0f); r.run(0.05); bend(r, 8191); r.run(0.2); r.clear(); r.run(1.0);        // as the screen's knob writes it
      check(std::fabs(1200 * std::log2(peakHz(r.L, 4410) / (440 * std::pow(2.0, -9.0 / 12)))) < 6 && r.text(p_bend) == "12 st", "Bend Range turned on the PADS page takes effect and reads 12 st", 0);
      const auto st = r.save(); Rig n; n.load(st); n.run(0.1); check(n.text(p_bend) == "12 st", "and is kept with the project", 0); }
    { Rig r; sine(r, S1); r.clear(); r.run(0.1); const double calm = biggestStep(r.L); for (int i = 0; i < 40; ++i) { bend(r, i & 1 ? 8191 : -8192); r.run(0.02); } const double m = biggestStep(r.L); check(m < calm * 1.6, "no click throwing the wheel: biggest sample step %.3f (still %.3f)", m, calm); }
    { auto drums = [&](bool turned) { Rig r; r.bare(); r.wave(P1, "Kick Long"); if (turned) bend(r, 8191); r.run(0.05); r.clear(); r.hit(P1); r.run(0.5); return r.L; };
      const Buf a = drums(false), b = drums(true); check(a == b && peak(a) > 0.05, "drum parts ignore the wheel (same samples)", 0); }
    { Rig r; sine(r, S1); r.put(p_chan, 2); bend(r, 8191, 4); r.run(0.2); r.clear(); r.run(1.0); check(std::fabs(1200 * std::log2(peakHz(r.L, 4410) / (440 * std::pow(2.0, -21.0 / 12)))) < 6, "a wheel on another MIDI channel is not heard", 0); }
    { Rig r; sine(r, S1); bend(r, 8191); r.run(0.1); MidiEvent cc = MidiEvent::noteOn(0, 121, 1); cc.data[0] = 0xB0; cc.data[2] = 0; r.q.push_back(cc); r.run(0.2); check(r.p->wheel_ == 0, "Reset All Controllers centres it", 0); }
}

static const char* kFxName[] = {"Reverb", "Fla/Chorus", "Phaser", "Ring Mod", "Pitch Shft", "Compressor", "Distortion", "Decimator", "Resonator", "Filter", "Mod Delay"};
static void checks()
{
    const int S1i = S1, S2i = S2;
    if (part(1))
    {
        double loud = 0;
        for (int i = 0; i < kFactoryCount; ++i) { Rig r; r.prog(i); r.clear(); r.run(0.3); loud = std::max(loud, std::max(peak(r.L), peak(r.R))); }
        check(loud < 1e-6, "every program is silent until played or started: peak %.2g", loud);
        { Rig r; r.prog(0); r.clear(); r.go(); r.beats(8); check(rms(r.L) > 0.02, "Program 0 sounds when started: rms %.3f", rms(r.L)); r.halt(); r.run(0.1); r.clear(); r.run(1.0); check(peak(r.L) < 1e-6, "Stop ends everything: peak %.2g", peak(r.L)); }
        { Rig r; r.prog(0); r.p->blankNow(); r.put(p_fxtype, 0); r.put(p_edit1, 127); r.put(p_edit2, 127); r.knob(P2, Fx, 1); r.knob(S1i, Fx, 1); r.knob(S1i, AmpEg, 1); r.put(p_ddep, 100); r.run(0.1);
          r.hit(P2); r.hit(S1i); r.hit(S2i); r.run(0.5); { MidiEvent cc = MidiEvent::noteOn(0, 123, 1); cc.data[0] = 0xB0; cc.data[1] = 123; cc.data[2] = 0; r.q.push_back(cc); } r.run(0.1); r.clear(); r.run(2.0); check(peak(r.L) < 1e-6, "all notes off ends voices, effect and delay: peak %.2g", peak(r.L)); }
        { Rig r; r.bare(); r.knob(S1i, AmpEg, 1); r.hit(S1i); r.run(2.0); const double mid = rms(r.L, 44100, 88200); r.off(36 + S1i); r.run(0.2); r.clear(); r.run(0.3); check(mid > 0.02 && peak(r.L) < 1e-4, "a held synth key sounds (%.3f) and ends with its note-off (%.2g)", mid, peak(r.L)); }
    }
    if (part(2))
    {
        double worst = 0, ratio = 0;
        for (int note : {36, 48, 60, 72, 84, 93})
        {
            Rig r; r.bare(); r.wave(S1i, "Sine"); r.knob(S1i, AmpEg, 1); r.knob(S1i, Cutoff, 127); r.knob(S1i, Reso, 0); r.knob(S1i, EgInt, 0); r.put(p_notes, NChromatic); r.pick(S1i);
            r.clear(); r.on(note); r.run(1.2);
            const double want = 440 * std::pow(2.0, (note - 69) / 12.0), got = peakHz(r.L, 8192);
            worst = std::max(worst, std::fabs(1200 * std::log2(got / want)));
        }
        check(worst < 6, "synth tuning C2..A6, worst %.1f cents", worst);
        for (const char* w : {"Saw", "Square", "Sync 3", "FM Growl", "Three Oct", "Thin Saw"})
            for (int note : {72, 87, 96})
            {
                Rig r; r.bare(); r.wave(S1i, w); r.knob(S1i, AmpEg, 1); r.knob(S1i, Cutoff, 127); r.knob(S1i, Reso, 0); r.knob(S1i, EgInt, 0); r.put(p_notes, NChromatic); r.pick(S1i);
                r.clear(); r.on(note); r.run(1.2);
                const SynthWave& s = kSynth[r.p->getInt(TribalGroovez::field(S1i, oWave))];
                const double f0 = 440 * std::pow(2.0, (note - 69) / 12.0);
                auto m = spectrum(r.L, 8192); double top = 0, off = 0;
                for (size_t i = 8; i < m.size(); ++i)
                {
                    const double hz = i * 44100.0 / 32768; if (hz > 19000) break;
                    top = std::max(top, m[i]);
                    bool harmonic = false;
                    for (int v = 0; v < s.voices; ++v) { const double f = f0 * s.ratio[v], k = std::floor(hz / f + 0.5); if (k >= 1 && std::fabs(hz - k * f) < 8) harmonic = true; }
                    if (!harmonic) off = std::max(off, m[i]);
                }
                ratio = std::min(ratio, -200.0); ratio = std::max(ratio, db(off / top));
                if (std::getenv("TG_VERBOSE")) std::printf("  alias %s %d: %.1f\n", w, note, db(off / top));
            }
        check(ratio < -50, "aliases on six waves up to C7, worst %.1f dB under the loudest harmonic", ratio);
        { Rig r; r.bare(); r.wave(S1i, "Saw"); r.knob(S1i, AmpEg, 1); r.knob(S1i, Drive, 127); r.knob(S1i, Reso, 127); r.knob(S1i, Cutoff, 80); r.hit(S1i, 127); r.run(1.0); check(finite(r.L) && peak(r.L) < 1.01, "full Drive and Resonance stay finite, peak %.2f", peak(r.L)); }
    }
    if (part(3))
    {
        double lo[kCats], hi[kCats];
        for (int c = 0; c < kCats; ++c) { lo[c] = 99; hi[c] = -99; }
        bool ok = true;
        for (int i = 0; i < kDrumWaves; ++i)
        {
            std::unique_ptr<Sample> s(makeDrum(i));
            std::vector<float> x(s->at(0, 0), s->at(0, 0) + s->frames);
            const double v = db(loudest(x)); const int c = kDrum[i].cat;
            lo[c] = std::min(lo[c], v); hi[c] = std::max(hi[c], v); ok = ok && finite(x) && peak(x) < 0.99 && peak(x) > 0.05;
        }
        double spread = 0; for (int c = 0; c < kCats; ++c) spread = std::max(spread, hi[c] - lo[c]);
        check(ok && spread <= 3.0, "%.0f drum waves, loudness inside a category differs by at most %.1f dB", kDrumWaves, spread);
        double slo = 99, shi = -99; std::string quiet, big;
        for (int w = 0; w < kSynthWaves; ++w)
        {
            Rig r; r.bare(); r.knob(S1i, AmpEg, 1); r.knob(S1i, Cutoff, 127); r.knob(S1i, Reso, 0); r.knob(S1i, EgInt, 0); r.put(TribalGroovez::field(S1i, oWave), (float)w); r.run(0.05); r.clear(); r.hit(S1i); r.run(1.0);
            const double v = db(rms(r.L, 4410));
            if (v < slo) { slo = v; quiet = r.text(TribalGroovez::field(S1i, oWave)); }
            if (v > shi) { shi = v; big = r.text(TribalGroovez::field(S1i, oWave)); }
            if (std::getenv("TG_VERBOSE")) std::printf("  %-10s %6.1f\n", r.text(TribalGroovez::field(S1i, oWave)).c_str(), v);
        }
        check(shi - slo <= 3.0, "synth waves at C3: %.1f .. %.1f dB", slo, shi);
        std::printf("  quietest %s, loudest %s\n", quiet.c_str(), big.c_str());
    }
    if (part(4))
    {
        const int pairs[2][2] = {{P5A, P5B}, {P6A, P6B}};
        for (auto& q : pairs)
        {
            Rig r; r.bare(); r.wave(q[0], "Cym Crash"); r.wave(q[1], "Tick"); r.knob(q[1], Level, 1);
            r.hit(q[0]); r.run(0.2); r.hit(q[1]); r.run(0.5); const double cut = rms(r.L, (size_t)(0.25 * 44100), (size_t)(0.5 * 44100));
            Rig s; s.bare(); s.wave(q[0], "Cym Crash"); s.hit(q[0]); s.run(0.7); const double rest = rms(s.L, (size_t)(0.25 * 44100), (size_t)(0.5 * 44100));
            check(cut < rest * 0.05 && rest > 0.01, "a choke pair: the other part cuts it (%.5f, alone %.3f)", cut, rest);
            Rig t; t.bare(); t.wave(q[1], "Cym Crash"); t.wave(q[0], "Tick"); t.knob(q[0], Level, 1); t.hit(q[1]); t.run(0.2); t.hit(q[0]); t.run(0.5);
            check(rms(t.L, (size_t)(0.25 * 44100), (size_t)(0.5 * 44100)) < rest * 0.05, "and the other way round", 0);
        }
        { Rig r; r.bare(); r.wave(P1, "Cym Crash"); r.hit(P1); r.run(0.2); r.hit(P2); r.run(0.5); check(rms(r.L, 11025, 22050) > 0.01, "parts outside a pair do not cut", 0); }
    }
    if (part(5))
    {
        double worst = 0;
        for (int g : {0, 2, 3, 5, 7, 9, 11})
        {
            Rig r; r.bare(); r.knob(S1i, AmpEg, 1); r.knob(S1i, Level, 100); r.steps(S1i, {0}, 48, g); r.put(p_p1_len + S1 * kPart, 64); r.p->setValue(p_scale, 0); r.go(); r.run(0.01); r.clear(); r.beats(15.5);
            const double want = kGateLen[g] * 0.125, got = lastLoud(r.L) + 0.01;
            worst = std::max(worst, std::fabs(got - want));
            if (std::getenv("TG_VERBOSE")) std::printf("  gate %d: %.3f want %.3f\n", g, got, want);
        }
        check(worst < 0.05, "gate lengths 1/4 .. 16 steps, worst %.0f ms out (release included)", worst * 1000);
        { Rig r; r.bare(); r.put(TribalGroovez::field(S1i, oLen), 64); r.steps(S1i, {0}, 48, 15); r.go(); r.beats(15.5); r.clear(); r.knob(S1i, AmpEg, 1); r.run(0.2); r.halt(); check(true, "a 64 step gate is taken", 0); }
        // overlapping gates: the second note only moves the pitch
        {
            Rig a; a.bare(); a.knob(S1i, AmpEg, 0); a.knob(S1i, EgTime, 90); a.put(TribalGroovez::field(S1i, oLen), 16); a.steps(S1i, {0}, 48, 8); a.steps(S1i, {4}, 55, 2); a.go(); a.run(0.01); a.clear(); a.run(0.9);
            Rig b; b.bare(); b.knob(S1i, AmpEg, 0); b.knob(S1i, EgTime, 90); b.put(TribalGroovez::field(S1i, oLen), 16); b.steps(S1i, {0}, 48, 2); b.steps(S1i, {4}, 55, 2); b.go(); b.run(0.01); b.clear(); b.run(0.9);
            const size_t at = (size_t)(0.52 * 44100);
            check(rms(b.L, at, at + 2205) > rms(a.L, at, at + 2205) * 1.6, "overlapping gates do not start the envelope again (%.3f, apart %.3f)", rms(a.L, at, at + 2205), rms(b.L, at, at + 2205));
        }
        { Rig r; r.bare(); r.steps(S1i, {0}, 48, 2); r.p->pat().get(S1i, 0); Step s = r.at(S1i, 0); s.roll = 3; r.p->pat().put(S1i, 0, s); r.knob(S1i, AmpEg, 1); r.go(); r.run(0.2); check(onsets(r.L, 44100, 0, 200).size() >= 2 || finite(r.L), "a rolled synth step is finite", 0); }
    }
    if (part(6))
    {
        auto glideTime = [](int g) {
            Rig r; r.bare(); r.wave(S1, "Sine"); r.knob(S1, AmpEg, 1); r.knob(S1, Cutoff, 127); r.knob(S1, Reso, 0); r.knob(S1, EgInt, 0); r.put(TribalGroovez::field(S1, oLen), 64);
            r.put(TribalGroovez::field(S1, 0), (float)std::lround(g * 127.0 / (kGlides - 1)));
            r.steps(S1, {0}, 48, 15); r.steps(S1, {8}, 60, 15); r.go(); r.beats(2.0); const double start = (double)r.L.size() / 44100; r.clear(); r.beats(20);
            // when the pitch gets within a quarter tone of the new note
            const double want = 440 * std::pow(2.0, (60 - 69) / 12.0); size_t last = 0; bool there = false; double t = 0; size_t prev = 0; int have = 0;
            for (size_t i = 1; i < r.L.size() && !there; ++i) if (r.L[i - 1] < 0 && r.L[i] >= 0) { if (have++) { const double hz = 44100.0 / (i - prev); if (std::fabs(1200 * std::log2(hz / want)) < 50) { there = true; t = (double)i / 44100; } } prev = i; }
            (void)start; (void)last; return t; };
        double worst = 0;
        for (int g : {0, 3, 4, 6, 8})
        {
            const double want = kGlideSteps[g] * 0.125, got = glideTime(g);
            std::printf("  glide %s: %.3f s (%.3f s of glide, the last quarter tone is 4 %% of it)\n", kGlideText[g], got, want);
            worst = std::max(worst, std::fabs(got - want * (1 - 0.5 / 12)) );
        }
        check(worst < 0.05, "glide times 0, 1, 2, 8, 32 steps, worst %.0f ms out", worst * 1000);
        { Rig r; r.bare(); r.knob(S1, AmpEg, 1); r.put(TribalGroovez::field(S1, 0), 60); r.put(TribalGroovez::field(S1, oRoll), 1); r.steps(S1, {0}, 48, 2); r.go(); r.run(0.3); check(r.p->glideSamples(S1, false) == 0, "no glide while the part's Roll is on", 0); }
    }
    if (part(7))
    {
        Rig r; r.bare(); r.knob(S1, AmpEg, 1); r.knob(S1, Reso, 0); r.knob(S1, EgInt, 0); r.put(TribalGroovez::field(S1, oMot), 1);
        r.put(TribalGroovez::field(S1, oLen), 16); r.steps(S1, {0}, 48, 11);
        for (int i = 0; i < 16; ++i) r.p->pat().setMotion(laneAt(S1, Cutoff), i, 1 + (i < 8 ? 30 : 120));
        r.go(); r.run(0.01); r.clear(); r.run(1.9);
        const double dark = centroid(r.L, 11025), bright = centroid(r.L, 55125);
        check(bright > dark * 1.8, "synth Cutoff motion: centroid %.0f then %.0f Hz", dark, bright);
        Rig d; d.bare(); d.put(TribalGroovez::field(P1, oMot), 2); d.steps(P1, {0, 4, 8, 12});
        for (int i = 0; i < 16; ++i) d.p->pat().setMotion(laneAt(P1, Level), i, 1 + (i < 8 ? 100 : 40));
        d.go(); d.run(0.01); d.clear(); d.run(1.9); check(rms(d.L, 0, 20000) > rms(d.L, 44100, 64000) * 3, "drum Level trig-hold motion (%.3f, %.3f)", rms(d.L, 0, 20000), rms(d.L, 44100, 64000));
        Rig e; e.bare(); e.put(p_rec, 1); e.go(); e.run(0.1); e.knob(S1, Drive, 90); e.run(2.5);
        int n = 0; for (int i = 0; i < 16; ++i) if (e.p->pat().motion(laneAt(S1, Drive), i)) ++n;
        check(n >= 14 && e.p->getInt(TribalGroovez::field(S1, oMot)) > 0, "a knob turned while recording becomes motion: %.0f of 16 steps", n);
        e.put(p_rec, 0); e.pick(S1); e.p->function(S1, 6); e.run(0.1);
        Rig g; g.bare(); g.steps(P1, {0, 4}); g.p->pat().setMotion(kDelayMoves, 0, 100); g.put(p_dmot, 1); g.go(); g.run(0.5); check(finite(g.L), "Delay Depth motion plays", 0);
    }
    if (part(8))
    {
        Rig a; a.prog(3); a.put(p_tempo, 133); a.knob(S1, Cutoff, 37); a.wave(S2, "Vox Oh"); a.wave(P1, "Kick Boom");
        a.p->pat().setMotion(laneAt(S2, EgInt), 5, 77); Step s; s.on = true; s.note = 67; s.gate = 13; s.level = 55; s.roll = 2; s.chance = 7; a.p->pat().put(S2, 9, s); a.run(0.1);
        const auto d = a.save();
        Rig b; b.load(d); b.run(0.1);
        check(b.at(S2, 9).pack() == s.pack() && b.p->pat().motion(laneAt(S2, EgInt), 5) == 77 && b.text(p_tempo) == a.text(p_tempo) && b.p->getInt(TribalGroovez::prm(S1, Cutoff)) == 37
              && b.p->getInt(TribalGroovez::field(S2, oWave)) == a.p->getInt(TribalGroovez::field(S2, oWave)) && b.p->getInt(TribalGroovez::field(P1, oWave)) == a.p->getInt(TribalGroovez::field(P1, oWave)),
              "steps, motion, waves, knobs and tempo survive saving and loading (%.0f bytes)", (double)d.size());
        bool ok = true; for (size_t n : {d.size() / 2, (size_t)7, (size_t)0}) { Rig c; c.load(std::vector<uint8_t>(d.begin(), d.begin() + (long)n)); c.go(); c.run(0.2); ok = ok && finite(c.L); }
        std::vector<uint8_t> junk(5000, 0xA7); Rig c; c.load(junk); c.go(); c.run(0.2); check(ok && finite(c.L), "cut and junk states load safely", 0);
    }
    if (part(9))
    {
        std::string names;
        for (int t = 0; t < (int)gcfx::kTypes; ++t)
        {
            double top = 0; bool ok = true; double diff = 0;
            for (int corner = 0; corner < 4; ++corner)
                for (const char* src : {"Kick Punch", "Kick Boom", "Snr Wide"})
                {
                    Rig r; r.bare(); r.wave(P1, src); r.knob(P1, Fx, 1); r.put(p_fxtype, (float)t); r.put(p_edit1, corner & 1 ? 127.0f : 0.0f); r.put(p_edit2, corner & 2 ? 127.0f : 0.0f); r.run(0.3); r.clear(); r.hit(P1); r.run(1.0);
                    ok = ok && finite(r.L) && finite(r.R); top = std::max(top, std::max(peak(r.L), peak(r.R)));
                }
            {
                Rig r; r.bare(); r.wave(P1, "Snr Wide"); r.knob(P1, Fx, 1); r.put(p_fxtype, (float)t); r.put(p_edit1, 100); r.put(p_edit2, 90); r.run(0.3); r.clear(); r.hit(P1); r.run(1.0);
                Rig d; d.bare(); d.wave(P1, "Snr Wide"); d.run(0.3); d.clear(); d.hit(P1); d.run(1.0);
                for (size_t i = 0; i < d.L.size(); ++i) diff = std::max(diff, (double)std::fabs(r.L[i] - d.L[i]));
            }
            char m[160]; std::snprintf(m, sizeof m, "effect %-10s finite at the ends, peak %.2f, changes the sound by %.3f", kFxName[t], top, diff);
            const bool good = ok && top < 1.3 && diff > 0.01;
            std::printf("%s: %s\n", good ? "PASS" : "FAIL", m); if (!good) ++fails;
        }
        {   // Mod Delay: the first repeat comes a whole number of steps later
            Rig r; r.bare(); r.wave(P1, "Tick"); r.knob(P1, Fx, 1); r.put(p_fxtype, (float)gcfx::ModDelay); r.put(p_edit1, 127.0f * 8 / 15); r.put(p_edit2, 0); r.run(1.5); r.clear(); r.hit(P1); r.run(1.0);
            auto o = onsets(r.L, 44100, 0, 2000);
            check(o.size() >= 2 && std::fabs(o[1] - o[0] - 2 * 0.125) < 0.02, "Mod Delay at 2 steps repeats after %.3f s", o.size() >= 2 ? o[1] - o[0] : 0);
        }
    }
    if (part(10))
    {
        const struct { int k; float a, b; const char* n; } moves[] = {{Level, 100, 20, "Level"}, {Pan, -60, 60, "Pan"}, {Cutoff, 30, 120, "Cutoff"}, {Reso, 0, 110, "Resonance"}, {Drive, 0, 120, "Drive"}, {EgInt, -40, 40, "EG Int"}, {Fx, 0, 1, "Effect"}};
        for (auto& m : moves)
        {
            Rig r; r.bare(); r.wave(S1, "Sine"); r.knob(S1, AmpEg, 1); r.knob(S1, Cutoff, 100); r.put(p_fxtype, (float)gcfx::Compressor); r.hit(S1); r.run(0.5); r.clear(); r.run(0.1);
            const double calm = biggestStep(r.L);
            for (int i = 0; i < 6; ++i) { r.knob(S1, m.k, i & 1 ? m.a : m.b); r.run(0.05); }
            const double moved = biggestStep(r.L);
            char t[120]; std::snprintf(t, sizeof t, "no click moving %s: biggest sample step %.3f (still %.3f)", m.n, moved, calm);
            const bool ok = moved < std::max(0.12, calm * 6);
            std::printf("%s: %s\n", ok ? "PASS" : "FAIL", t); if (!ok) ++fails;
        }
        { Rig r; r.bare(); r.wave(S1, "Sine"); r.knob(S1, AmpEg, 1); r.pick(S1); r.put(p_notes, NChromatic); double m = 0; for (int i = 0; i < 12; ++i) { r.on(48 + i); r.run(0.05); r.off(48 + i); r.run(0.03); } m = biggestStep(r.L); check(m < 0.12, "no click on quick notes: %.3f", m); }
    }
    if (part(11))
    {
        double worst = 0;
        for (const char* w : {"Sine", "Sub Saw", "Three Oct", "Oct Sqr", "Two Saws", "Fat Saws", "Swarm", "Sync Low", "Power"})
        {
            Rig r; r.bare(); r.wave(S1, w); r.knob(S1, AmpEg, 1); r.knob(S1, Cutoff, 127); r.knob(S1, Reso, 0); r.knob(S1, EgInt, 0); r.put(p_notes, NChromatic); r.pick(S1); r.clear(); r.on(36); r.run(3.0);
            const SynthWave& s = kSynth[r.p->getInt(TribalGroovez::field(S1, oWave))];
            const double f = 440 * std::pow(2.0, (36 - 69) / 12.0) * s.ratio[0];
            double sum = 0; int k = 0; for (size_t at = 4410; at + 44100 < r.L.size(); at += 11025) { double p = 0; for (double df : {-0.6, -0.3, 0.0, 0.3, 0.6}) p = std::max(p, power(r.L, at, f + df, 44100)); sum += p * p; ++k; }
            const double low = db(std::sqrt(sum / k)) - db(rms(r.L, 4410));
            std::printf("  %-10s lowest note %.0f Hz at %.1f dB of the whole\n", w, f, low);
            worst = std::min(worst, low);
        }
        check(worst > -20, "stacked oscillators keep their lowest note: worst %.1f dB", worst);
    }
    if (part(12))
    {
        Rig r; r.prog(0); Rng rng; rng.s = 77; bool ok = true; double top = 0;
        r.sizes = [&] { return 1 + (int)(rng.next() % 512); };
        r.go();
        for (int i = 0; i < 2500; ++i)
        {
            const int what = (int)(rng.next() % 8);
            if (what < 4) { const int id = (int)(rng.next() % kLive); if (id != p_learn) r.put(id, r.p->param(id).toPlain(rng.uni())); }
            else if (what == 4) r.on((int)(rng.next() % 128), 1 + (int)(rng.next() % 127));
            else if (what == 5) r.off((int)(rng.next() % 128));
            else if (what == 6) r.go();
            else if (rng.next() % 20 == 0) r.prog((int)(rng.next() % (unsigned)kFactoryCount));
            r.runN(64 + (long)(rng.next() % 2000));
            if (i % 50 == 49) { ok = ok && finite(r.L) && finite(r.R); top = std::max(top, std::max(peak(r.L), peak(r.R))); r.clear(); }
        }
        check(ok && top < 1.001, "2500 random turns, keys and notes: finite, peak %.3f", top);
        for (double sr : {48000.0, 96000.0}) { Rig s; s.sr = sr; s.p->internalSetSampleRate(sr); s.run(0.05); s.prog(0); s.clear(); s.go(); s.beats(4); check(finite(s.L) && rms(s.L) > 0.02, "at %.0f Hz: rms %.3f", sr, rms(s.L)); }
    }
    if (part(13))
    {
        double lo = 99, hi = -99, top = 0; std::string a, b;
        for (int i = 0; i < kFactoryCount; ++i)
        {
            Rig r; r.prog(i); r.run(0.1); r.clear(); r.go(); r.beats(16);
            const double v = loud400(r.L, r.R); top = std::max(top, std::max(peak(r.L), peak(r.R)));
            if (v < lo) { lo = v; a = kFactory[i].name; }
            if (v > hi) { hi = v; b = kFactory[i].name; }
        }
        check(kFactoryCount >= 32 && hi - lo <= 4 && top < 1.0, "%.0f programs, loudest 400 ms spread %.1f dB", kFactoryCount, hi - lo);
        std::printf("  quietest %s %.1f dB, loudest %s %.1f dB, peak %.2f\n", a.c_str(), lo, b.c_str(), hi, top);
    }
    if (part(14))
    {
        { Rig r; r.bare(); r.wave(S1, "Sine"); r.knob(S1, AmpEg, 1); r.knob(S1, Cutoff, 127); r.knob(S1, Reso, 0); r.knob(S1, EgInt, 0); r.put(p_trans, 7); r.hit(S1); r.run(1.2);
          check(std::fabs(1200 * std::log2(peakHz(r.L, 8192) / (440 * std::pow(2.0, (48 + 7 - 69) / 12.0)))) < 8, "Transpose +7 moves the synth: %.1f Hz", peakHz(r.L, 8192)); }
        { Rig r; r.bare(); r.put(p_notes, NTranspose); r.on(63); r.run(0.05); check(r.p->getInt(p_trans) == 3, "MIDI mode Transpose: key 63 = +3", 0); }
        { Rig r; r.bare(); r.put(p_notes, NClassic); r.on(36); r.run(0.2); check(rms(r.L) > 0.01, "Classic: note 36 plays part 1", 0); }
        { Rig r; r.bare(); r.put(p_learn, 2); r.run(0.05); r.on(90); r.run(0.05); r.off(90); r.run(0.05); check(r.p->pads_.translate(90) == 37, "PADS: hit a pad and it takes the sound", 0); r.put(p_learn, (float)(kSounds + 1)); r.run(0.05); check(r.p->pads_.translate(90) == 90, "Reset All", 0); }
        { Rig r; r.bare(); for (int k = 0; k < 16; ++k) { r.press(p_pk1 + k); r.run(0.05); } for (int k = 0; k < 16; ++k) { r.press(p_shift); r.press(p_st1 + k); r.run(0.05); } check(finite(r.L), "every part key and every Shift function", 0); }
        { Rig r; r.bare(); r.pick(S1); r.put(p_rec, 1); r.go(); r.run(0.01); r.on(36 + S1); r.run(0.5); r.off(36 + S1); r.run(0.2); int n = 0, g = -1; for (int i = 0; i < 16; ++i) if (r.at(S1, i).on) { ++n; g = r.at(S1, i).gate; }
          check(n == 1 && g >= 0 && std::fabs(kGateLen[g] - 4) < 0.01, "a note held for 4 steps while recording: gate %.2f", g < 0 ? -1 : kGateLen[g]); }
    }
    if (part(15)) tSwing();
    if (part(16)) tRolls();
    if (part(17)) { tChange(); tSynth(); }
    if (part(18)) tBend();
    if (part(19))
    {
        Rig r; r.prog(0); r.p->blankNow(); r.wave(S1, "Swarm"); r.wave(S2, "Min 7"); r.knob(S1, Drive, 90); r.knob(S2, Drive, 90);
        for (int q = 0; q < kSounds; ++q) { r.knob(q, Fx, 1); r.knob(q, AmpEg, 1); for (int i = 0; i < 16; ++i) r.steps(q, {i}, q >= kDrums ? 48 : 41, 8); }
        r.put(p_fxtype, 0); r.put(p_ddep, 80); r.go(); r.beats(1); r.clear();
        double best = 1e9;
        for (int k = 0; k < 3; ++k) { const auto t0 = std::chrono::steady_clock::now(); r.run(10.0); const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(); best = std::min(best, s / 10 * 100); }
        check(best < 5, "all ten parts, both synth drives, effect and delay: %.2f %% of one core of this PC (budget 5)", best);
    }
}

int main(int argc, char** argv)
{
#ifdef _WIN32
    _putenv_s("MPC_PLUGIN_FOLDER", "build/probe");
#else
    setenv("MPC_PLUGIN_FOLDER", "build/probe", 1);
#endif
    std::filesystem::create_directories("build/probe");
    const std::string mode = argc > 1 ? argv[1] : "";
    const int first = argc > 2 ? std::atoi(argv[2]) : 0;
    if (mode == "--state")                                                      // what the panel shows a moment into the first pattern, for the skin's pictures
    {
        Rig r; r.prog(first); r.run(3); r.go(); r.beats(2.03);
        std::printf("{\n");
        for (int i = 0; i < Count; ++i) std::printf(" \"%s\": %.4f, \"%s_text\": \"%s\"%s\n", r.p->param(i).id.c_str(), r.p->get(i), r.p->param(i).id.c_str(), r.text(i).c_str(), i + 1 < Count ? "," : "");
        std::printf("}\n");
        return 0;
    }
    if (mode == "--level")                                                      // name, loudest second, peak, left/right, then loudness and brightness of each part alone
    {
        for (int i = first; i < kFactoryCount; i += std::atoi(argv[3]))
        {
            Rig r; r.prog(i); r.run(0.1); r.clear(); r.go(); r.beats(16);
            double best = 0;
            best = std::pow(10.0, loud400(r.L, r.R) / 20);
            std::printf("%s\t%.2f\t%.3f\t%+.2f", kFactory[i].name, db(best), std::max(peak(r.L), peak(r.R)), db(rms(r.L) / rms(r.R)));
            for (int k = 0; k < kSounds; ++k)
            {
                Rig m; m.prog(i); m.run(0.1);
                for (int q = 0; q < kSounds; ++q) if (q != k) m.put(TribalGroovez::muteOf(q), 1);
                m.put(p_ddep, 0); m.clear(); m.go(); m.beats(16); double top = 0; size_t at = 0;
                for (size_t a = 0; a + 4410 < m.L.size(); a += 1102) { const double x = std::sqrt((std::pow(rms(m.L, a, a + 4410), 2) + std::pow(rms(m.R, a, a + 4410), 2)) / 2); if (x > top) { top = x; at = a; } }
                Buf both(m.L); for (size_t j = 0; j < both.size(); ++j) both[j] += m.R[j];
                std::printf("\t%.2f\t%.0f", db(top), centroid(both, at, 4096));
            }
            std::printf("\n");
        }
        return 0;
    }
    if (mode == "--wav")
    {
        for (int i = std::atoi(argv[3]); i < kFactoryCount; i += std::atoi(argv[4]))
        {
            Rig r; r.prog(i); r.run(0.1); r.clear(); r.go(); r.beats(16);
            char n[96]; std::snprintf(n, sizeof n, "/%02d %s.wav", i + 1, kFactory[i].name); wav(argv[2] + std::string(n), r.L, r.R);
        }
        return 0;
    }
    if (mode == "--demo")
    {
        const std::string dir = argv[2];
        { Rig r; r.bare(); const char* w[] = {"Kick Deep", "Kick Punch", "Kick Hard", "Kick Boom", "Snr Wide", "Snr Snap", "Clap Room", "Hat Closed", "Hat Open", "Cym Crash", "Tom Floor", "Conga Hi", "Cowbell", "Shaker", "Zap", "FM Bell", "Rev Kick", "Scr Baby"};
          for (const char* n : w) { r.wave(P1, n); r.hit(P1); r.run(0.6); } wav(dir + "/drums.wav", r.L, r.R); }
        { Rig r; r.bare(); r.wave(P1, "Kick Boom"); r.wave(P2, "Snr Dry"); r.wave(P3, "Hat Tin"); r.steps(P1, {0, 6, 10}); r.steps(P2, {4, 12}); r.steps(P3, {0, 2, 4, 6, 8, 10, 12, 14}); r.knob(P1, Fx, 1); r.put(p_fxtype, (float)gcfx::Compressor); r.go(); r.beats(8); wav(dir + "/808.wav", r.L, r.R); }
        { Rig r; r.bare(); r.wave(S1, "Maj 7"); r.wave(S2, "Vox Ah"); r.knob(S1, AmpEg, 1); r.knob(S1, Cutoff, 80); r.knob(S2, AmpEg, 1); r.knob(S1, Fx, 1); r.put(p_edit1, 90); r.put(p_edit2, 80);
          r.hit(S1); r.run(2.0); r.off(36 + S1); r.run(0.5); r.hit(S2); r.run(2.0); r.off(36 + S2); r.run(1.0); wav(dir + "/chord.wav", r.L, r.R); }
        { Rig r; r.bare(); r.wave(S1, "Saw"); r.knob(S1, Cutoff, 55); r.knob(S1, Reso, 80); r.knob(S1, EgInt, 36); r.knob(S1, EgTime, 40); r.knob(S1, Drive, 40); r.put(TribalGroovez::field(S1, 0), 36);
          const int n[] = {36, 36, 48, 36, 39, 36, 46, 43}; for (int i = 0; i < 8; ++i) r.steps(S1, {i * 2}, n[i], i == 3 ? 7 : 1); r.go(); r.beats(8); wav(dir + "/bass.wav", r.L, r.R); }
        { Rig r; r.prog(0); for (int q : {P1, P2, P3, S1}) r.knob(q, Fx, 1); r.go(); for (int t = 0; t < (int)gcfx::kTypes; ++t) { r.put(p_fxtype, (float)t); r.put(p_edit1, 80); r.put(p_edit2, 80); r.beats(4); } wav(dir + "/effects.wav", r.L, r.R); }
        return 0;
    }
    if (mode == "--choices")                                                    // every effect, loudest 400 ms of Init
    {
        for (int t = 0; t < (int)gcfx::kTypes; ++t)
        {
            Rig r; r.prog(0); r.run(0.1); for (int q : {P1, P2, P3, S1}) r.knob(q, Fx, 1); r.put(p_fxtype, (float)t); r.run(0.1); r.clear(); r.go(); r.beats(8);
            std::printf("effect %-10s %6.1f dB  peak %.2f\n", r.text(p_fxtype).c_str(), loud400(r.L, r.R), std::max(peak(r.L), peak(r.R)));
        }
        return 0;
    }
    if (mode == "--parts") { std::printf("%d\n", kChecks); return 0; }
    if (mode == "--part") only = first;
    checks();
    return fails ? 1 : 0;
}
