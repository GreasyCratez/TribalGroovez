// Waves.h - the plugin's own waves, calculated when it loads (tools/waves.py has the recipes). Nothing is recorded or copied.
//   drum waves:   rendered once at 44.1 kHz into Sample objects (Samples.h), levelled category by category
//   synth waves:  single cycles as band-limited tables, one for each octave, so no note folds back
// Call build() from the constructor, never from process().
//
// SPDX-License-Identifier: MIT
#pragma once
#include "Samples.h"
#include "tg_waves.h"
#include <memory>

namespace tg {

constexpr float kDrumRate = 44100;
constexpr int kLen = 2048, kMipTables = 10;                 // table m holds harmonics up to 512 >> m
struct Table { float t[kMipTables][kLen + 3]; };            // one sample before and two after, for the reader

namespace wv {
constexpr double kPi2 = 6.283185307179586;
struct Noise { uint32_t s; float next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (float)(int32_t)s * (1.0f / 2147483648.0f); } };
struct Bq                                                   // one band of a state-variable filter
{
    float g, k, a1, a2, a3, z1 = 0, z2 = 0, low = 0, band = 0, high = 0;
    Bq(float hz, float q) { g = std::tan(3.14159265f * std::min(hz, 0.45f * kDrumRate) / kDrumRate); k = 1 / q; a1 = 1 / (1 + g * (g + k)); a2 = g * a1; a3 = g * a2; }
    void run(float x) { const float v3 = x - z2, v1 = a1 * z1 + a2 * v3, v2 = z2 + a2 * z1 + a3 * v3; z1 = 2 * v1 - z1; z2 = 2 * v2 - z2; low = v2; band = v1; high = x - k * v1 - v2; }
};
inline void fft(std::vector<double>& re, std::vector<double>& im, bool back)
{
    const size_t n = re.size();
    for (size_t i = 1, j = 0; i < n; ++i) { size_t bit = n >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) { std::swap(re[i], re[j]); std::swap(im[i], im[j]); } }
    for (size_t len = 2; len <= n; len <<= 1)
    {
        const double a = (back ? kPi2 : -kPi2) / (double)len, wr = std::cos(a), wi = std::sin(a);
        for (size_t i = 0; i < n; i += len)
        {
            double cr = 1, ci = 0;
            for (size_t k = 0; k < len / 2; ++k)
            {
                const size_t p = i + k, q = p + len / 2;
                const double vr = re[q] * cr - im[q] * ci, vi = re[q] * ci + im[q] * cr;
                re[q] = re[p] - vr; im[q] = im[p] - vi; re[p] += vr; im[p] += vi;
                const double t = cr * wr - ci * wi; ci = cr * wi + ci * wr; cr = t;
            }
        }
    }
}
}  // namespace wv

// ---- one drum wave ------------------------------------------------------------------------------------------------------------
inline std::vector<float> drumRaw(int index)
{
    using namespace wv;
    const DrumWave& w = kDrum[index];
    if (w.kind == 10)                                       // reversed: another one turned round
    {
        std::vector<float> a = drumRaw((int)w.f); std::reverse(a.begin(), a.end());
        for (size_t i = 0; i < 200 && i < a.size(); ++i) a[a.size() - 1 - i] *= (float)i / 200;
        return a;
    }
    const float sr = kDrumRate, f = w.f, t60 = w.t;
    const int n = (int)(sr * std::min(2.2f, t60 * (w.kind == 2 ? 1.3f : 1.05f) + 0.012f));
    std::vector<float> o((size_t)n, 0.0f);
    Noise r{0x1234567u + (uint32_t)index * 2654435761u}; r.next();
    const float kd = std::exp(-6.91f / (t60 * sr));
    float e = 1; double ph = 0, p2 = 0, p3 = 0;
    switch (w.kind)
    {
    case 0: {                                               // kick
        Bq c(2800, 0.8f); float fall = 1, ce = 1; const float kf = std::exp(-1 / (w.b * sr)), drive = 1.0f + 0.25f * (float)(index % 5);
        for (int i = 0; i < n; ++i, e *= kd, fall *= kf, ce *= 0.985f)
        {
            ph += f * (1 + (w.a - 1) * fall) / sr; c.run(r.next());
            o[i] = std::tanh((float)std::sin(kPi2 * ph) * e * drive) / std::tanh(drive) + w.c * c.band * ce * 1.6f;
        }
        break; }
    case 1: {                                               // snare
        Bq hp(w.b, 0.7f), lp(w.c, 0.7f); float fall = 1, et = 1; const float kt = std::exp(-6.91f / (t60 * 0.55f * sr)), kf = std::exp(-1 / (0.012f * sr));
        for (int i = 0; i < n; ++i, e *= kd, et *= kt, fall *= kf)
        {
            ph += f * (1 + 0.6f * fall) / sr; p2 += f * 1.58f * (1 + 0.3f * fall) / sr; hp.run(r.next()); lp.run(hp.high);
            o[i] = w.a * et * (float)(std::sin(kPi2 * ph) + 0.5 * std::sin(kPi2 * p2)) + (1 - w.a) * 1.5f * e * lp.low;
        }
        break; }
    case 2: {                                               // clap
        Bq b(f, 1.6f), hp(f * 0.45f, 0.7f); const int hands = (int)w.a, gap = (int)(w.b * sr); const float kf = std::exp(-1 / (0.0028f * sr));
        float fast = 0, tail = 0;
        for (int i = 0; i < n; ++i)
        {
            const int k = i / std::max(1, gap);
            if (k < hands && i == k * gap + (k % 3) * 24) fast = 1;
            if (i == (hands - 1) * gap) tail = 0.45f;
            b.run(r.next()); hp.run(b.band);
            o[i] = hp.high * (fast + tail); fast *= kf; tail *= kd;
        }
        break; }
    case 3: {                                               // hats and cymbals
        static const float ratio[6] = {1.0f, 1.342f, 1.723f, 2.217f, 2.708f, 3.161f};
        Bq b(w.b, 1.1f), hp(w.a, 0.7f); double q[6]; for (int k = 0; k < 6; ++k) q[k] = 0.17 * k;
        const bool swell = index < kDrumWaves && w.c == 1.0f && t60 > 1;
        for (int i = 0; i < n; ++i, e *= kd)
        {
            float s = 0;
            for (int k = 0; k < 6; ++k) { q[k] += std::min(f * ratio[k] * 1.0f / sr, 0.45f); q[k] -= std::floor(q[k]); s += q[k] < 0.5 ? 1.0f : -1.0f; }
            const float x = s / 6 + w.c * r.next() * 0.5f;
            b.run(x); hp.run(b.band * 1.6f + x * 0.35f);
            const float rise = swell ? std::min(1.0f, (float)i / (0.35f * sr)) : 1.0f;
            o[i] = hp.high * e * rise;
        }
        break; }
    case 4: {                                               // tom
        Bq c(f * 6, 0.9f); float fall = 1; const float kf = std::exp(-1 / (0.035f * sr));
        for (int i = 0; i < n; ++i, e *= kd, fall *= kf)
        {
            ph += f * (1 + (w.b - 1) * fall) / sr; p2 += f * 1.5f * (1 + (w.b - 1) * fall) / sr; c.run(r.next());
            o[i] = e * ((float)std::sin(kPi2 * ph) + 0.18f * e * (float)std::sin(kPi2 * p2) + w.a * 2.2f * c.band * e);
        }
        break; }
    case 5: {                                               // struck bar or skin: three partials
        float e2 = 1, e3 = 1, ce = 1; const float k2 = std::exp(-6.91f / (t60 * 0.55f * sr)), k3 = std::exp(-6.91f / (t60 * 0.3f * sr));
        for (int i = 0; i < n; ++i, e *= kd, e2 *= k2, e3 *= k3, ce *= 0.98f)
        {
            ph += f / sr; p2 += std::min(f * w.a, 0.45f * sr) / sr; p3 += std::min(f * w.b, 0.45f * sr) / sr;
            o[i] = e * (float)std::sin(kPi2 * ph) + 0.45f * e2 * (float)std::sin(kPi2 * p2) + 0.25f * e3 * (float)std::sin(kPi2 * p3) + w.c * ce * r.next();
        }
        break; }
    case 6: {                                               // block, rim, stick
        float ce = 1;
        for (int i = 0; i < n; ++i, e *= kd, ce *= 0.96f)
        {
            ph += f / sr; p2 += f * w.a / sr;
            o[i] = e * (float)(std::sin(kPi2 * ph) + 0.6 * std::sin(kPi2 * p2)) * 0.7f + w.b * ce * r.next();
        }
        break; }
    case 7: {                                               // shakers: a = attack s, b = how sharp the band is
        Bq b(f, w.b);
        for (int i = 0; i < n; ++i)
        {
            const float x = (float)i / sr, up = std::min(1.0f, x / w.a);
            b.run(r.next());
            const float grain = w.b > 3 ? 0.6f + 0.4f * (float)std::sin(kPi2 * 34 * x) : 1.0f;
            o[i] = b.band * up * e * grain; if (x >= w.a) e *= kd;
        }
        break; }
    case 8: {                                               // zap
        float fall = 1; const float kf = std::exp(-1 / (w.b * sr)); Bq lp(9000, 0.7f);
        for (int i = 0; i < n; ++i, e *= kd, fall *= kf)
        {
            ph += std::min(f * std::pow(w.a, fall), 0.4f * sr) / sr;
            const float s = (float)std::sin(kPi2 * ph);
            lp.run(w.c > 0.5f ? (s >= 0 ? 0.7f : -0.7f) : s); o[i] = lp.low * e;
        }
        break; }
    case 9: {                                               // two-operator FM
        float ie = 1; const float ki = std::exp(-6.91f / (t60 * 0.6f * sr));
        for (int i = 0; i < n; ++i, e *= kd, ie *= ki)
        {
            ph += f / sr; p2 += f * w.a / sr;
            o[i] = e * (float)std::sin(kPi2 * ph + w.b * ie * std::sin(kPi2 * p2));
        }
        break; }
    default: {                                              // scratch: a voice-like buzz dragged back and forth
        Bq b1(900, 3.0f), b2(2400, 4.0f);
        for (int i = 0; i < n; ++i)
        {
            const float x = (float)i / sr, m = (float)std::sin(kPi2 * w.a * x), speed = std::fabs((float)std::cos(kPi2 * w.a * x));
            ph += f * std::pow(2.0f, w.b * m * 0.6f) / sr;
            const float s = (float)(2 * (ph - std::floor(ph)) - 1) * 0.7f + 0.5f * r.next();
            b1.run(s); b2.run(s);
            o[i] = (b1.band + b2.band) * speed * std::min(1.0f, (t60 - x) * 20);
        }
        break; }
    }
    for (int i = 0; i < 20 && i < n; ++i) o[(size_t)i] *= (float)i / 20;
    for (int i = 0; i < 100 && i < n; ++i) o[(size_t)(n - 1 - i)] *= (float)i / 100;
    return o;
}

inline double loudest(const std::vector<float>& x)          // RMS of the loudest 50 ms
{
    const int win = 2205, n = (int)x.size();
    double best = 0, sum = 0;
    for (int i = 0; i < n; ++i) { sum += (double)x[i] * x[i]; if (i >= win) sum -= (double)x[i - win] * x[i - win]; best = std::max(best, sum); }
    return std::sqrt(best / win);
}

// Every wave of a category comes to the same loudness; a peak that would go over is rounded off, not turned down.
inline Sample* makeDrum(int index)
{
    std::vector<float> x = drumRaw(index);
    const double want = std::pow(10.0, kCatDb[kDrum[index].cat] / 20.0);
    for (int pass = 0; pass < 6; ++pass)
    {
        const float g = (float)(want / std::max(1e-6, loudest(x)));
        for (float& v : x) { v *= g; const float a = std::fabs(v); if (a > 0.7f) v = std::copysign(0.7f + 0.27f * std::tanh((a - 0.7f) / 0.27f), v); }
    }
    Audio a; a.L = std::move(x); a.rate = kDrumRate;
    return makeSample(std::move(a), false);
}

// ---- the synth's single cycles -----------------------------------------------------------------------------------------------
inline double cycleOf(int table, double p)                   // p = 0..1
{
    using wv::kPi2;
    const double saw = 1 - 2 * p, sq = p < 0.5 ? 1 : -1, tri = p < 0.25 ? 4 * p : p < 0.75 ? 2 - 4 * p : 4 * p - 4;
    auto h = [p](double k, double g) { return g * std::sin(kPi2 * k * p); };
    auto sync = [p](double r) { const double q = p * r; return 1 - 2 * (q - std::floor(q)); };
    auto fm = [p](double r, double i) { return std::sin(kPi2 * p + i * std::sin(kPi2 * r * p)); };
    auto vowel = [p](double a, double b, double c) { double s = 0; for (int k = 1; k <= 40; ++k) { const double x = k; s += (std::exp(-(x - a) * (x - a) / 6) + 0.7 * std::exp(-(x - b) * (x - b) / 8) + 0.35 * std::exp(-(x - c) * (x - c) / 14) + 0.25 / k) * std::sin(kPi2 * k * p + k * k * 0.21); } return s * 0.5; };
    switch (table)
    {
    case 0: return saw;
    case 1: return std::tanh(2.6 * saw + 0.9 * std::sin(kPi2 * p));
    case 2: return sq * 0.8;
    case 3: return p < 0.25 ? 1.2 : -0.4;
    case 4: return p < 0.125 ? 1.4 : -0.2;
    case 5: return tri;
    case 6: return std::sin(kPi2 * p);
    case 7: return h(1, 1) + h(2, 0.6) + h(4, 0.45) + h(8, 0.3);
    case 8: return h(1, 1) + h(3, 0.7) + h(4, 0.4) + h(6, 0.35) + h(10, 0.25) + h(16, 0.15);
    case 9: return sync(1.5);
    case 10: return sync(2.3);
    case 11: return sync(3.7);
    case 12: { const double q = p * 2.6; return q - std::floor(q) < 0.5 ? 0.8 : -0.8; }
    case 13: return fm(1, 1.6);
    case 14: return fm(2, 2.4);
    case 15: return fm(1, 4.0);
    case 16: return fm(3, 4.5);
    case 17: return fm(7, 1.8);
    case 18: return fm(4, 2.2);
    case 19: return vowel(6, 10, 22);
    case 20: return vowel(3, 6, 20);
    case 21: { double s = 0; for (int k = 1; k <= 48; ++k) s += std::sin(3.14159265358979 * k * 0.18) * std::sin(kPi2 * k * p) * (k < 6 ? 0.5 : 1.0) / std::sqrt((double)k); return s; }
    case 22: { double s = 0; for (int k = 1; k <= 64; ++k) s += std::sin(kPi2 * k * p) / k * (1 + 5 * std::exp(-(k - 9.0) * (k - 9.0) / 5)); return s; }
    case 23: { double s = 0; for (int k = 1; k <= 200; ++k) s += std::sin(kPi2 * k * p) / k * (k < 5 ? k * 0.12 : 1); return s; }
    default: return saw * std::sin(kPi2 * 3 * p) * 1.5 + 0.5 * std::sin(kPi2 * p);       // ring
    }
}
inline void makeTable(int table, Table& out)
{
    constexpr int N = 4096;
    std::vector<double> re(N), im(N, 0.0);
    for (int i = 0; i < N; ++i) re[(size_t)i] = cycleOf(table, (i + 0.5) / N);
    wv::fft(re, im, false);
    double power = 0;
    for (int k = 1; k <= 512; ++k) power += 2 * (re[k] * re[k] + im[k] * im[k]) / ((double)N * N);
    const double scale = 0.5 / std::sqrt(power) / N;                    // every table has the same RMS
    for (int m = 0; m < kMipTables; ++m)
    {
        std::vector<double> a(kLen, 0.0), b(kLen, 0.0);
        for (int k = 1; k <= std::min(512 >> m, kLen / 2 - 1); ++k) { a[(size_t)k] = re[(size_t)k]; b[(size_t)k] = im[(size_t)k]; a[(size_t)(kLen - k)] = re[(size_t)k]; b[(size_t)(kLen - k)] = -im[(size_t)k]; }
        wv::fft(a, b, true);
        for (int i = 0; i < kLen; ++i) out.t[m][i + 1] = (float)(a[(size_t)i] * scale);
        out.t[m][0] = out.t[m][kLen]; out.t[m][kLen + 1] = out.t[m][1]; out.t[m][kLen + 2] = out.t[m][2];
    }
}

struct Waves
{
    std::vector<std::unique_ptr<Sample>> drum;
    std::vector<Table> table;
    float synthGain[kSynthWaves] = {};                      // brings every synth wave to one loudness (Synth.h, levelWaves)
    void build()
    {
        if (!drum.empty()) return;
        for (int i = 0; i < kDrumWaves; ++i) drum.emplace_back(makeDrum(i));
        table.resize(kTables);
        for (int i = 0; i < kTables; ++i) makeTable(i, table[(size_t)i]);
    }
};

}  // namespace tg
