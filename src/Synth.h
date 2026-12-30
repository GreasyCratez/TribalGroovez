// Synth.h - one of the two mono synth parts.
//
//   note --(glide)--> up to four readers of one band-limited cycle (Waves.h) --> 24 dB resonant low-pass --> drive --> amp --> out
//                                                                                 ^ envelope: EG Time, EG Int (negative = it rises)
//
// Oscillators, filter and drive run at twice the sample rate (the ladder and the halver follow plugins/Tribalz, our own).
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 GreasyCratez
#pragma once
#include "Waves.h"
#include <algorithm>
#include <cmath>

namespace tg {

inline float tanhish(float x) { x = x < -3 ? -3.0f : x > 3 ? 3.0f : x; const float q = x * x; return x * (27.0f + q) / (27.0f + 9.0f * q); }

struct Halver                        // half-band low-pass that halves the sample rate (the well known 12th order polyphase all-pass pair)
{
    float x[2][6] = {}, y[2][6] = {};
    static float chain(const float* a, float* xs, float* ys, float v) { for (int i = 0; i < 6; ++i) { const float o = xs[i] + a[i] * (v - ys[i]); xs[i] = v; ys[i] = o; v = o; } return v; }
    float operator()(float first, float second)
    {
        static const float a[6] = {0.036681502f, 0.274631759f, 0.561098970f, 0.769741834f, 0.892260818f, 0.962094548f};
        static const float b[6] = {0.136547625f, 0.423138617f, 0.677540050f, 0.839889625f, 0.931541960f, 0.987816371f};
        return 0.5f * (chain(a, x[0], y[0], second) + chain(b, x[1], y[1], first));
    }
};

struct Ladder                        // four low-pass stages with feedback, solved without a delay in the loop
{
    float s[4] = {}, g = 0.1f;
    float run(float in, float gTo, float step, float k)
    {
        g += (gTo - g) * step;
        const float r = 1.0f / (1.0f + g), G = g * r, G2 = G * G;
        const float S = r * (G2 * G * s[0] + G2 * s[1] + G * s[2] + s[3]);
        const float y4 = (G2 * G2 * in + S) / (1.0f + k * G2 * G2);
        float u = 2.0f * tanhish((in * (1.0f + 0.32f * k) - k * y4) * 0.5f);
        for (float& z : s) { const float v = (u - z) * G; u = v + z; z = u + v; }
        return u;
    }
};

struct SynthTone { int wave = 0; float cut = 0.8f, res = 0.15f, egi = 0, drive = 0, egt = 0.5f, level = 100 / 127.0f, pan = 0; bool held = false, fx = false; float bend = 0; };      // bend: the wheel, in semitones

inline float egSeconds(float x) { return 0.02f * std::pow(300.0f, x); }          // 20 ms to 6 s
inline float cutoffHz(float x) { return 30.0f * std::pow(2.0f, 9.4f * x); }      // 30 Hz to 20 kHz

struct SynthVoice
{
    const Waves* waves = nullptr;
    double ph[4] = {};
    float note_ = 48, goal = 48, rate = 0, vel = 1, env = 0, amp = 0, t = 0, wg = 0, wl = 0.7f, wr = 0.7f, send = 0, kill = 1, killStep = 0, last = 0, tail = 0;
    int key = 48;                                             // the note as it was asked for (Key Chord looks at it)
    bool gate = false, on = false, fresh = true;
    uint32_t noise = 0x12345678u;
    float cutS = 0.8f, resS = 0, drvS = 0, bendS = 0;                      // the knobs, eased
    Ladder lp; Halver half; float svf1 = 0, svf2 = 0, hx = 0, hy = 0;

    void clear() { const Waves* w = waves; *this = SynthVoice(); waves = w; }
    void stop(float ms, float fs) { if (on) killStep = std::max(killStep, 1.0f / (ms * 0.001f * fs)); gate = false; }
    // tied: the note before still sounds, so only the pitch moves, over glideSamples. Otherwise the envelopes start again.
    void note(int n, float v, bool tied, float glideSamples)
    {
        goal = (float)n; key = n;
        if (tied && on && killStep == 0)
        {
            if (glideSamples > 1) rate = (goal - note_) / glideSamples;
            else { note_ = goal; rate = 0; }
        }
        else { note_ = goal; rate = 0; vel = v; strike(); }
        gate = true;
    }
    void strike()                                             // the envelopes from the start (a new note, or a roll)
    {
        if (!on || killStep > 0) { for (double& p : ph) p = 0; lp = Ladder(); half = Halver(); svf1 = svf2 = hx = hy = 0; amp = 0; wg = 0; fresh = true; tail = on ? last : 0; }
        on = true; gate = true; kill = 1; killStep = 0; t = 0;
    }
    // n <= 16 samples, mono into out
    void run(float* out, int n, const SynthTone& p, float fs)
    {
        for (int i = 0; i < n; ++i) out[i] = 0;
        if (!on && tail == 0) return;
        const SynthWave& w = kSynth[p.wave < 0 ? 0 : p.wave >= kSynthWaves ? kSynthWaves - 1 : p.wave];
        if (rate != 0)
        {
            note_ += rate * (float)n;
            if ((rate > 0) == (note_ >= goal)) { note_ = goal; rate = 0; }
        }
        if (fresh) bendS = p.bend;
        bendS += (p.bend - bendS) * (1 - std::exp(-(float)n / (0.005f * fs)));
        if (std::fabs(p.bend - bendS) < 0.0005f) bendS = p.bend;            // it arrives: a centred wheel is exactly the note
        const float hz = 440.0f * std::pow(2.0f, (note_ + bendS - 69) / 12.0f), fs2 = 2 * fs, T = egSeconds(p.egt);
        // envelope of the filter: falls over EG Time, or (EG Int below the middle) rises over it
        const bool up = p.egi < 0;
        const float t1 = t + (float)n / fs;
        const float e = up ? std::min(1.0f, t1 / T) : std::exp(-4.6f * t1 / T);
        env = e;
        const float a0 = amp;
        float aim;
        if (p.held) aim = gate ? 1.0f : 0.0f;
        else aim = gate ? std::exp(-6.9f * t1 / T) : 0.0f;
        const float k = 1 - std::exp(-(float)n / ((aim > amp ? 0.0015f : gate ? 0.004f : 0.008f) * fs));
        amp += (aim - amp) * k;
        t = t1;
        const float ke = 1 - std::exp(-(float)n / (0.006f * fs));
        if (fresh) { cutS = p.cut; resS = p.res; drvS = p.drive; }
        cutS += (p.cut - cutS) * ke; resS += (p.res - resS) * ke; drvS += (p.drive - drvS) * ke;
        const float fc = std::min(cutoffHz(cutS) * std::pow(2.0f, std::fabs(p.egi) * 7.0f * e), std::min(20000.0f, 0.42f * fs2));
        const float gTo = std::tan(3.14159265f * fc / fs2);
        const float K = 4.3f * resS * (1.7f - 0.7f * resS);
        const float push = 1 + 30 * drvS * drvS, back = 1.0f / (0.45f + 0.55f * std::sqrt(push));
        const float g = p.level * (127.0f / 100.0f), want = g * g * vel;
        if (fresh) wg = want;
        const float g0 = wg; wg += (want - wg) * (1 - std::exp(-(float)n / (0.004f * fs)));
        fresh = false;
        // the readers: ratio, table of the right octave
        float ratio[4], inc[4]; const float* tab[4];
        const Table& table = waves->table[(size_t)w.table];
        for (int v = 0; v < w.voices; ++v)
        {
            ratio[v] = w.ratio[v];
            if (w.mode == 1 && v == 1 && key >= 48) ratio[v] = 1.259921f;          // Key Chord: minor below C3, major from it
            if (w.mode == 1 && v == 1 && key < 48) ratio[v] = 1.189207f;
            const float f = hz * ratio[v];
            int m = 0; while (m < kMipTables - 1 && (float)(512 >> m) * f > 26000.0f) ++m;
            tab[v] = table.t[m]; inc[v] = std::min(0.45f, f / fs2) * kLen;
        }
        float sum2 = 0; for (int v = 0; v < w.voices; ++v) sum2 += w.gain[v] * w.gain[v];
        const float norm = 1.0f / std::sqrt(sum2);
        // noise waves: white, or a band at the note
        const float ng = std::tan(3.14159265f * std::min(hz * 2, 0.4f * fs2) / fs2), nk = 0.08f, n1 = 1 / (1 + ng * (ng + nk)), n2 = ng * n1;
        const float one = 1.0f / (float)n, gain = waves->synthGain[p.wave < 0 ? 0 : p.wave >= kSynthWaves ? kSynthWaves - 1 : p.wave];
        for (int i = 0; i < n; ++i)
        {
            const float level = (a0 + (amp - a0) * (float)(i + 1) * one);
            float two[2];
            for (float& o : two)
            {
                float x = 0;
                if (w.mode >= 2)
                {
                    noise ^= noise << 13; noise ^= noise >> 17; noise ^= noise << 5;
                    const float r = (float)(int32_t)noise * (1.0f / 2147483648.0f);
                    if (w.mode == 2) x = r * 0.6f;
                    else { const float v3 = r - svf2, v1 = n1 * svf1 + n2 * v3, v2 = svf2 + n2 * svf1 + ng * n2 * v3; svf1 = 2 * v1 - svf1; svf2 = 2 * v2 - svf2; x = v1 * nk * 4.5f; }
                }
                else
                    for (int v = 0; v < w.voices; ++v)
                    {
                        const int j = (int)ph[v]; const float f = (float)(ph[v] - j);
                        const float* q = tab[v] + j;
                        const float c1 = 0.5f * (q[2] - q[0]), c2 = q[0] - 2.5f * q[1] + 2 * q[2] - 0.5f * q[3], c3 = 0.5f * (q[3] - q[0]) + 1.5f * (q[1] - q[2]);
                        x += (((c3 * f + c2) * f + c1) * f + q[1]) * w.gain[v] * norm;
                        ph[v] += inc[v]; if (ph[v] >= kLen) ph[v] -= kLen;
                    }
                float y = lp.run(x * 1.1f, gTo, 0.2f, K);
                if (drvS > 0.001f) { const float d = (tanhish(y * push + 0.15f * drvS) - 0.15f * drvS) * back; y += (d - y) * std::min(1.0f, drvS * 8); }
                o = y;
            }
            float y = half(two[0], two[1]);
            const float hp = y - hx + 0.9992f * hy; hx = y; hy = hp; y = hp;          // no DC
            y *= level * (g0 + (wg - g0) * (float)(i + 1) * one) * gain;
            if (killStep > 0) { kill = std::max(0.0f, kill - killStep); y *= kill; }
            if (tail != 0) { y += tail; tail *= 0.97f; if (std::fabs(tail) < 1e-5f) tail = 0; }
            out[i] = last = y;
        }
        if ((killStep > 0 && kill <= 0) || (amp < 1e-4f && (!gate || (!p.held && t > T)))) { on = false; gate = false; amp = 0; last = 0; }
    }
};

// every wave at C3, filter open, comes to the same RMS
inline void levelWaves(Waves& w)
{
    for (float& g : w.synthGain) g = 0.62f;
    for (int i = 0; i < kSynthWaves; ++i)
    {
        SynthVoice v; v.waves = &w;
        SynthTone t; t.wave = i; t.cut = 1; t.res = 0; t.held = true; t.level = 100 / 127.0f;
        v.note(48, 1, false, 0);
        double sum = 0; int count = 0; float out[16];
        for (int k = 0; k < 2760; ++k)
        {
            v.run(out, 16, t, 44100);
            if (k >= 200) for (float x : out) { sum += (double)x * x; ++count; }
        }
        w.synthGain[i] = (float)(0.62 * std::min(6.0, 0.3 / std::max(1e-6, std::sqrt(sum / count))));
    }
}

}  // namespace tg
