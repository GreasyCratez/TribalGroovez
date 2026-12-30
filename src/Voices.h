// Voices.h - the sound of Tribal Groovez.
//
//   eight drum parts, each: drum wave (varispeed, band-limited) --> envelope (EG Time, Amp EG) --> level, pan --+--> dry ---------------+
//   two synth parts (Synth.h) --------------------------------------------------------------------> level, pan --+                       +--> delay
//   (5A and 5B cut each other, and so do 6A and 6B)                                                             +--> Effects.h (one) ---+   (left feeds right, right feeds left)
//
// A part has one sounding voice and one that fades away, so a new hit never clicks. No allocation after size().
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 GreasyCratez
#pragma once
#include "Effects.h"
#include "Synth.h"
#include "tg_params.h"
#include <cstring>

namespace tg {

constexpr float kTau = 6.28318531f;
constexpr int kChunk = 16;
enum KnobIndex { Pitch, EgTime, Level, Pan, AmpEg, Fx, Cutoff, Reso, EgInt, Drive };
enum PartIndex { P1, P2, P3, P4, P5A, P5B, P6A, P6B, S1, S2 };

inline float lim(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

struct Rng
{
    uint32_t s = 0x9e3779b9u;
    uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    float uni() { return (float)(next() >> 8) * (1.0f / 16777216.0f); }
};

// The Pitch knob, -64..63, in semitones: about three steps a semitone in the first octave and two in the second.
// 0 = 0, +6 = +1, +39 = +12, +63 = +24, -7 = -1, -40 = -12, -64 = -24.
inline float semisOf(float k)
{
    static const float at[] = {-64, -40, -7, 0, 6, 39, 63}, to[] = {-24, -12, -1, 0, 1, 12, 24};
    k = lim(k, -64.0f, 63.0f);
    int i = 0; while (i < 5 && k > at[i + 1]) ++i;
    return to[i] + (to[i + 1] - to[i]) * (k - at[i]) / (at[i + 1] - at[i]);
}

struct Tone { float semis = 0, egt = 1, level = 100 / 127.0f, pan = 0; bool held = false, fx = false; };      // a drum part, for the next few samples
inline float drumSeconds(float x) { return 0.012f * std::pow(400.0f, x); }                             // 12 ms to 4.8 s; at the top the wave is as it is

struct Voice
{
    const Sample* s = nullptr;
    double pos = 0, to = 0, age = 0;                          // pos in samples of the wave, age in samples of the output
    bool on = false, fresh = true;
    float vel = 1, kill = 1, killStep = 0, gl = 0, gr = 0, send = 0, offset = 0, env = 1;
    void stop(float ms, float fs) { if (on) killStep = std::max(killStep, 1.0f / (ms * 0.001f * fs)); }
};

struct Echo                                                           // each side feeds the other
{
    std::vector<float> b[2]; int mask = 0, w = 0; long filled = 0; float now = 0, to = 0, fade = 1, damp[2] = {}, wet = 0, fb = 0;
    void size(double sr) { int n = 1024; while (n < sr * 4.2) n *= 2; for (auto& v : b) v.assign((size_t)n, 0.0f); mask = n - 1; clear(); }
    void clear() { damp[0] = damp[1] = 0; now = to; fade = 1; filled = 0; }      // nothing is wiped: what was written before is not read again
    float at(int c, float d) const
    {
        const int i = (int)d; const float f = d - (float)i;
        if (i + 1 > filled) return 0;
        const float p = b[c][(size_t)((w - i) & mask)], q = b[c][(size_t)((w - i - 1) & mask)];
        return p + (q - p) * f;
    }
    // delay in samples. glide: the time slides like tape; without it, it changes by a cross-fade
    void run(float* l, float* r, int n, float depth, float delay, bool glide, float fs)
    {
        const float ease = 1 - std::exp(-(float)n / (0.015f * fs)), one = 1.0f / (float)n, wet0 = wet, fb0 = fb;
        wet += ((depth < 0.004f ? 0 : 0.9f * std::pow(depth, 1.3f)) - wet) * ease; fb += (0.85f * depth - fb) * ease;
        if (wet < 1e-5f && depth < 0.004f) wet = 0;
        while (delay > (float)(mask - 8)) delay *= 0.5f;                // slow tempos: the same place, half the time
        const float want = std::max(32.0f, delay);
        if (now < 1) now = to = want;
        const float step = 1.0f / (0.03f * fs), lp = 1 - std::exp(-kTau * 6800.0f / fs), pull = 1 - std::exp(-1 / (0.045f * fs));
        for (int i = 0; i < n; ++i)
        {
            if (glide) { if (fade < 1) { now = to; fade = 1; } now += (want - now) * pull; to = now; }
            else if (fade >= 1) { now = to; if (std::fabs(want - to) > 0.5f) { to = want; fade = 0; } }
            const float k = (float)(i + 1) * one, wv = wet0 + (wet - wet0) * k, f = fb0 + (fb - fb0) * k;
            float a = at(0, now), c = at(1, now);
            if (fade < 1) { a += (at(0, to) - a) * fade; c += (at(1, to) - c) * fade; fade += step; }
            damp[0] += (a - damp[0]) * lp; damp[1] += (c - damp[1]) * lp;
            b[0][(size_t)w] = l[i] + gcfx::soft(f * damp[1]) + 1e-18f;
            b[1][(size_t)w] = r[i] + gcfx::soft(f * damp[0]) + 1e-18f;
            w = (w + 1) & mask; if (filled < mask) ++filled;
            l[i] += wv * a; r[i] += wv * c;
        }
    }
};

struct Mix { int fxType = 0; float e1 = 0.5f, e2 = 0.5f, depth = 0, delay = 10000, step = 0.125f; bool glide = false; };

struct Kit
{
    Voice v[kDrums][2]; SynthVoice synth[kSounds - kDrums]; const Waves* waves = nullptr;
    gcfx::Rack rack; gcfx::Sinc<32> sinc; Echo echo; double sr = 44100; float panic = 1; bool stopping = false;
    float sl[kSounds - kDrums] = {}, sr_[kSounds - kDrums] = {}, ss[kSounds - kDrums] = {};

    void size(double rate, const Waves* w) { sr = rate; waves = w; for (SynthVoice& x : synth) x.waves = w; sinc.build(); rack.size(rate); echo.size(rate); hush(); }
    void hush() { for (auto& p : v) for (Voice& x : p) { x.on = false; x.s = nullptr; } for (SynthVoice& x : synth) x.clear(); rack.reset(); echo.clear(); panic = 1; stopping = false; }
    // everything ends: a few milliseconds of fade, then the effect and the delay forget what they hold
    void stopAll() { for (auto& p : v) for (Voice& x : p) x.stop(5, (float)sr); for (SynthVoice& x : synth) x.stop(5, (float)sr); stopping = true; }
    void choke(int part) { if (part < kDrums) { for (Voice& x : v[part]) x.stop(3, (float)sr); } else synth[part - kDrums].stop(5, (float)sr); }
    void wake() { if (stopping) hush(); }

    // a new hit: semitones on top of the knob
    void strike(int part, int wave, float vel, float offset)
    {
        wake();
        v[part][1] = v[part][0]; v[part][1].stop(3, (float)sr);
        Voice& x = v[part][0];
        x = Voice();
        if (!waves || wave < 0 || wave >= (int)waves->drum.size()) return;
        x.s = waves->drum[(size_t)wave].get(); x.on = true; x.vel = vel; x.offset = offset; x.to = x.s->frames;
    }

    // n <= kChunk samples
    void run(float* l, float* r, int n, const Tone* t, const SynthTone* st, const Mix& m)
    {
        float bl[kChunk] = {}, br[kChunk] = {};
        for (int i = 0; i < n; ++i) l[i] = r[i] = 0;
        const float fs = (float)sr, ease = 1 - std::exp(-(float)n / (0.004f * fs));
        for (int p = 0; p < kDrums; ++p)
            for (int k = 0; k < 2; ++k)
                if (v[p][k].on) voice(v[p][k], t[p], l, r, bl, br, n, ease, fs);
        for (int q = 0; q < kSounds - kDrums; ++q)
        {
            float mono[kChunk];
            const bool was = synth[q].on || synth[q].tail != 0;
            synth[q].run(mono, n, st[q], fs);
            const float pan = st[q].pan, tl = pan > 0 ? std::sqrt(1 - pan) : 1.0f, tr = pan < 0 ? std::sqrt(1 + pan) : 1.0f, ts = st[q].fx ? 1.0f : 0.0f;
            if (!was) { sl[q] = tl; sr_[q] = tr; ss[q] = ts; continue; }
            const float l0 = sl[q], r0 = sr_[q], s0 = ss[q], one = 1.0f / (float)n;
            sl[q] += (tl - sl[q]) * ease; sr_[q] += (tr - sr_[q]) * ease; ss[q] += (ts - ss[q]) * ease;
            if (std::fabs(ss[q] - ts) < 0.001f) ss[q] = ts;
            for (int i = 0; i < n; ++i)
            {
                const float k = (float)(i + 1) * one, send = s0 + (ss[q] - s0) * k, a = mono[i] * (l0 + (sl[q] - l0) * k), b = mono[i] * (r0 + (sr_[q] - r0) * k);
                l[i] += a * (1 - send); r[i] += b * (1 - send); bl[i] += a * send; br[i] += b * send;
            }
        }
        rack.set(m.fxType, m.e1, m.e2);
        rack.tempo(m.step);
        rack.run(bl, br, n);
        for (int i = 0; i < n; ++i) { l[i] += bl[i]; r[i] += br[i]; }
        echo.run(l, r, n, m.depth, m.delay, m.glide, fs);
        if (stopping)
        {
            const float step = 1.0f / (0.012f * fs);
            for (int i = 0; i < n; ++i) { panic = std::max(0.0f, panic - step); l[i] *= panic; r[i] *= panic; }
            if (panic <= 0) hush();
        }
    }

private:
    void voice(Voice& x, const Tone& t, float* l, float* r, float* bl, float* br, int n, float ease, float fs)
    {
        const Sample& s = *x.s;
        const float semis = t.semis + x.offset;
        double step = (double)s.rate / sr * std::pow(2.0, semis / 12.0);
        step = std::min(8.0, std::max(0.01, step));
        const int level = step > 4.0 ? 2 : step > 2.0 ? 1 : 0;
        const double rel = step / (1 << level), down = 1.0 / (1 << level);
        const bool exact = std::fabs(rel - 1.0) < 1e-7;
        const int cls = rel <= 1 ? 0 : std::min(48, (int)std::ceil(std::log2(rel) * 24 - 0.01));
        const float* data = s.at(0, level);
        const float g = t.level * (127.0f / 100.0f), gain = g * g * x.vel, pan = t.pan;
        const float tl = gain * (pan > 0 ? std::sqrt(1 - pan) : 1.0f), tr = gain * (pan < 0 ? std::sqrt(1 + pan) : 1.0f), ts = t.fx ? 1.0f : 0.0f;
        // EG Time and Amp EG: a fall over EG Time, or full level for that long
        const float T = drumSeconds(t.egt);
        const bool shaped = t.egt < 0.995f;
        const float next = !shaped ? 1.0f : t.held ? (x.age + n < T * fs ? 1.0f : (float)std::max(0.0, 1.0 - (x.age + n - T * fs) / (0.004 * fs)))
                                                    : (float)std::exp(-6.9 * (x.age + n) / (T * fs));
        if (x.fresh) { x.fresh = false; x.gl = tl; x.gr = tr; x.send = ts; x.env = 1; }
        const float gl0 = x.gl, gr0 = x.gr, s0 = x.send, e0 = x.env;
        x.gl += (tl - x.gl) * ease; x.gr += (tr - x.gr) * ease; x.send += (ts - x.send) * ease;
        if (std::fabs(x.send - ts) < 0.001f) x.send = ts;
        x.env += (next - x.env) * std::min(1.0f, ease * 3);
        const float outLen = 0.002f * s.rate, one = 1.0f / (float)n;
        for (int i = 0; i < n && x.on; ++i)
        {
            const double q = x.pos * down;
            const int at = (int)q;
            const float y = exact && q == (double)at ? data[at] : sinc.readLine(data, q, cls);
            const double left = x.to - x.pos;
            const float k = (float)(i + 1) * one;
            float e = e0 + (x.env - e0) * k;
            if (left < outLen) e *= (float)std::max(0.0, left / outLen);
            if (x.killStep > 0) { x.kill -= x.killStep; if (x.kill <= 0) { x.on = false; x.kill = 0; } e *= x.kill; }
            const float send = s0 + (x.send - s0) * k, z = y * e;
            const float a = z * (gl0 + (x.gl - gl0) * k), b = z * (gr0 + (x.gr - gr0) * k);
            l[i] += a * (1 - send); r[i] += b * (1 - send); bl[i] += a * send; br[i] += b * send;
            x.pos += step;
            if (x.pos >= x.to) x.on = false;
        }
        x.age += n;
        if (shaped && x.env < 2e-4f && x.age > 0.01 * fs) x.on = false;
    }
};

}  // namespace tg
