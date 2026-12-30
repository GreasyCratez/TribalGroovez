// Samples.h - one drum wave and what is made from it once, when the plugin loads:
// two half-rate copies, so a sound played far above its pitch does not alias.
//
// SPDX-License-Identifier: MIT
// Copyright (c) 2026 GreasyCratez
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace tg {

constexpr int kPad = 48, kMips = 3;

struct Audio
{
    std::vector<float> L, R;                               // R empty: mono
    float rate = 44100;
    std::string path, name;
    double fileSeconds = 0;
};

struct Sample
{
    std::vector<float> ch[2][kMips];                       // channel, level (1, 1/2, 1/4 of the rate); each with kPad silent samples at both ends
    int frames = 0, channels = 1;
    float rate = 44100;
    std::string name, path;
    double fileSeconds = 0;
    const float* at(int c, int level) const { return ch[c < channels ? c : 0][level].data() + kPad; }
    int length(int level) const { return (int)ch[0][level].size() - 2 * kPad; }
    size_t cost() const { return (size_t)frames * (size_t)channels; }
};

// a 63-tap half-band low-pass, then every other sample
inline std::vector<float> halved(const float* x, int n)
{
    constexpr int kHalf = 31;
    float h[kHalf + 1];
    for (int i = 0; i <= kHalf; ++i)
    {
        const double a = 3.14159265358979 * i / 2.0, u = (double)i / (kHalf + 1);
        const double w = 0.42 + 0.5 * std::cos(3.14159265358979 * u) + 0.08 * std::cos(6.28318530717959 * u);
        h[i] = (float)(0.5 * (i == 0 ? 1.0 : std::sin(a) / a) * w);
    }
    std::vector<float> out((size_t)((n + 1) / 2) + 2 * kPad, 0.0f);
    for (int k = 0; k < (n + 1) / 2; ++k)
    {
        const int c = 2 * k;
        float s = h[0] * x[c];
        for (int i = 1; i <= kHalf; i += 2) s += h[i] * ((c - i >= 0 ? x[c - i] : 0.0f) + (c + i < n ? x[c + i] : 0.0f));
        out[(size_t)(kPad + k)] = s;
    }
    return out;
}

// normalise: bring the loudest sample to 0.9
inline Sample* makeSample(Audio&& a, bool normalise)
{
    Sample* s = new Sample();
    s->frames = (int)a.L.size();
    s->channels = a.R.empty() ? 1 : 2;
    s->rate = a.rate;
    s->name = a.name;
    s->path = a.path;
    s->fileSeconds = a.fileSeconds;
    float peak = 1e-9f;
    for (float v : a.L) peak = std::max(peak, std::fabs(v));
    for (float v : a.R) peak = std::max(peak, std::fabs(v));
    const float g = normalise ? std::min(32.0f, 0.9f / peak) : 1.0f;
    for (int c = 0; c < s->channels; ++c)
    {
        std::vector<float>& from = c ? a.R : a.L;
        std::vector<float>& d = s->ch[c][0];
        d.assign((size_t)s->frames + 2 * kPad, 0.0f);
        for (int i = 0; i < s->frames; ++i) d[(size_t)(kPad + i)] = from[(size_t)i] * g;
        std::vector<float>().swap(from);
        for (int m = 1; m < kMips; ++m) s->ch[c][m] = halved(s->at(c, m - 1), (int)s->ch[c][m - 1].size() - 2 * kPad);
    }
    return s;
}

}  // namespace tg
