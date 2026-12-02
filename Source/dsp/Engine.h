// Limaille - moteur sonore, sans dépendance à JUCE (utilisable par le plugin et l'outil de rendu).
#pragma once
#include "Params.h"
#include <array>
#include <vector>
#include <cstdint>
#include <cmath>
#include <cstring>

namespace limaille {

static constexpr float kTwoPi = 6.28318530718f;
static constexpr int   kNumPartials = 12;
static constexpr int   kMaxVoices = 8;
static constexpr int   kCtrl = 16; // période de calcul des modulations (échantillons)

struct Rng {
    uint32_t s = 0x9E3779B9u;
    explicit Rng(uint32_t seed = 1) : s(seed * 2654435761u + 1u) {}
    inline uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    inline float uni() { return (next() >> 8) * (1.f / 16777216.f); }   // 0..1
    inline float bi()  { return uni() * 2.f - 1.f; }                    // -1..1
};

struct SineTable {
    static constexpr int N = 4096;
    float t[N + 1];
    SineTable() { for (int i = 0; i <= N; ++i) t[i] = std::sin(kTwoPi * i / N); }
    inline float operator()(float phase01) const {
        float x = phase01 * N; int i = (int) x; float f = x - i;
        i &= (N - 1);
        return t[i] + f * (t[i + 1] - t[i]);
    }
};
inline const SineTable& sineTable() { static SineTable s; return s; }

inline float polyBlep(float t, float dt) {
    if (t < dt) { t /= dt; return t + t - t * t - 1.f; }
    if (t > 1.f - dt) { t = (t - 1.f) / dt; return t * t + t + t + 1.f; }
    return 0.f;
}

// ---------------------------------------------------------------- Brume (réverbe FDN 8 lignes)
class Brume {
public:
    void prepare(double sr) {
        sr_ = (float) sr;
        static const int base[8] = { 1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617 };
        for (int i = 0; i < 8; ++i) {
            lines_[i].assign((size_t) (base[i] * 3.2f * sr_ / 44100.f) + 64, 0.f);
            baseLen_[i] = base[i] * sr_ / 44100.f;
            w_[i] = 0; lp_[i] = 0;
        }
        modPhase_ = 0;
    }
    void setSize(float size) {
        scale_ = 0.45f + size * 2.6f;
        fb_ = 0.55f + 0.44f * std::sqrt(size);
        damp_ = 0.25f + 0.5f * (1.f - size);
    }
    inline void process(float inL, float inR, float& outL, float& outR) {
        float o[8];
        modPhase_ += 0.35f / sr_; if (modPhase_ >= 1.f) modPhase_ -= 1.f;
        for (int i = 0; i < 8; ++i) {
            auto& L = lines_[i];
            const int n = (int) L.size();
            float len = baseLen_[i] * scale_ + 8.f * sineTable()(modPhase_ + i * 0.125f);
            if (len > n - 4) len = (float) (n - 4);
            float rp = (float) w_[i] - len; while (rp < 0) rp += n;
            int i0 = (int) rp; float f = rp - i0; int i1 = (i0 + 1) % n;
            float v = L[i0] + f * (L[i1] - L[i0]);
            lp_[i] += (1.f - damp_) * (v - lp_[i]);
            o[i] = lp_[i];
        }
        // Hadamard 8x8 (normalisée)
        float h[8];
        for (int i = 0; i < 8; ++i) h[i] = o[i];
        for (int len = 1; len < 8; len <<= 1)
            for (int i = 0; i < 8; i += len << 1)
                for (int j = i; j < i + len; ++j) { float a = h[j], b = h[j + len]; h[j] = a + b; h[j + len] = a - b; }
        const float norm = 0.35355339f;
        for (int i = 0; i < 8; ++i) {
            float in = (i & 1) ? inR : inL;
            auto& L = lines_[i];
            L[w_[i]] = in * 0.5f + h[i] * norm * fb_;
            if (++w_[i] >= (int) L.size()) w_[i] = 0;
        }
        outL = (o[0] + o[2] + o[4] + o[6]) * 0.5f;
        outR = (o[1] + o[3] + o[5] + o[7]) * 0.5f;
    }
private:
    std::vector<float> lines_[8];
    float baseLen_[8] {}, lp_[8] {};
    int w_[8] {};
    float sr_ = 48000.f, scale_ = 1.f, fb_ = 0.8f, damp_ = 0.4f, modPhase_ = 0.f;
};

// ---------------------------------------------------------------- Voix
struct Voice {
    bool active = false, released = false;
    int note = -1; float vel = 0.f; uint32_t age = 0;
    float freq = 220.f, target = 220.f;

    float oscPhase = 0, subPhase = 0, ringPhase = 0;
    float pPhase[kNumPartials] {}, pInc[kNumPartials] {}, pAmpL[kNumPartials] {}, pAmpR[kNumPartials] {};
    float pEnv[kNumPartials] {}, pEnvMul[kNumPartials] {};
    float drift[kNumPartials] {}, driftTgt[kNumPartials] {}; int driftCnt[kNumPartials] {};
    float chaos[kNumPartials] {}, chaosTgt[kNumPartials] {};
    float flut[kNumPartials] {}, flutTgt[kNumPartials] {}; int flutCnt[kNumPartials] {};
    float pan[kNumPartials] {};
    int lastChaos = -1;

    int envStage = 0; float env = 0.f;      // 0 off, 1 att, 2 dec/sus, 3 rel
    float fEnv = 0.f, strikeEnv = 0.f, accentGain = 1.f;

    std::vector<float> comb; int combW = 0; float combLp = 0.f;
    float s1[2] {}, s2[2] {};               // états SVF
    float g = 0.5f, k = 1.f;                // coefficients SVF
    int crushCnt = 0; float crushHold[2] {};
    Rng rng;
};

// ---------------------------------------------------------------- Moteur
class Engine {
public:
    Engine() { for (int p = 0; p < NumParams; ++p) base_[p] = kParams[p].def; }

    void prepare(double sampleRate) {
        sr_ = (float) sampleRate;
        for (int v = 0; v < kMaxVoices; ++v) {
            voices_[v] = Voice();
            voices_[v].rng = Rng(1234 + v * 77);
            voices_[v].comb.assign((size_t) (sr_ / 15.f) + 8, 0.f);
        }
        brume_.prepare(sampleRate);
        noteStackSize_ = 0;
        ctrlCount_ = 0;
        updateControl();
    }

    void setParam(int p, float v) { base_[p] = v; }
    float getParam(int p) const { return base_[p]; }
    void loadDefaults() { for (int p = 0; p < NumParams; ++p) base_[p] = kParams[p].def; }

    void setTransport(double bpm, double ppq, bool playing) {
        if (bpm > 20.0) bpm_ = bpm;
        if (playing) ppq_ = ppq;
    }

    void noteOn(int note, float velocity) {
        const bool mono = base_[Mono] > 0.5f;
        if (mono) {
            pushNote(note);
            Voice& v = voices_[0];
            const bool legato = v.active && !v.released;
            if (legato) { v.note = note; v.target = mtof(note); v.vel = velocity; setAccent(v); return; }
            startVoice(v, note, velocity, base_[Glide] > 0.f && v.active);
            return;
        }
        // poly : réutilise la voix de la même note, sinon une voix libre, sinon la plus ancienne
        Voice* best = nullptr;
        for (auto& v : voices_) if (v.active && v.note == note) { best = &v; break; }
        if (!best) for (auto& v : voices_) if (!v.active) { best = &v; break; }
        if (!best) {
            best = &voices_[0];
            for (auto& v : voices_) if (v.released && (!best->released || v.age < best->age)) best = &v;
            if (!best->released) for (auto& v : voices_) if (v.age < best->age) best = &v;
        }
        startVoice(*best, note, velocity, false);
    }

    void noteOff(int note) {
        const bool mono = base_[Mono] > 0.5f;
        if (mono) {
            popNote(note);
            Voice& v = voices_[0];
            if (noteStackSize_ > 0) {
                int back = noteStack_[noteStackSize_ - 1];
                if (v.note != back) { v.note = back; v.target = mtof(back); }
            } else if (v.active) { v.released = true; v.envStage = 3; }
            return;
        }
        for (auto& v : voices_) if (v.active && v.note == note && !v.released) { v.released = true; v.envStage = 3; }
    }

    void allNotesOff() { for (auto& v : voices_) { v.active = false; v.env = 0; } noteStackSize_ = 0; }

    void process(float* outL, float* outR, int n) {
        for (int i = 0; i < n; ++i) {
            if (ctrlCount_ <= 0) { updateControl(); ctrlCount_ = kCtrl; }
            --ctrlCount_;
            ppq_ += bpm_ / (60.0 * sr_);

            float L = 0.f, R = 0.f;
            for (auto& v : voices_) if (v.active) renderVoice(v, L, R);
            L *= 0.35f; R *= 0.35f;

            // sub (propre, hors réverbe) déjà dans la voix ; réverbe en parallèle
            float wl, wr;
            brume_.process(L, R, wl, wr);
            L += wl * brumeMix_; R += wr * brumeMix_;
            L *= dryGain_; R *= dryGain_;
            L += subBus_; R += subBus_; subBus_ = 0.f;

            // anti-DC (la saturation asymétrique en produit)
            const float hl = L - dcX_[0] + 0.9995f * dcY_[0]; dcX_[0] = L; dcY_[0] = hl;
            const float hr = R - dcX_[1] + 0.9995f * dcY_[1]; dcX_[1] = R; dcY_[1] = hr;
            outL[i] = std::tanh(hl * outGain_);
            outR[i] = std::tanh(hr * outGain_);
        }
    }

private:
    static float mtof(int note) { return 440.f * std::pow(2.f, (note - 69) / 12.f); }

    void pushNote(int n) { popNote(n); if (noteStackSize_ < 32) noteStack_[noteStackSize_++] = n; }
    void popNote(int n) {
        for (int i = 0; i < noteStackSize_; ++i) if (noteStack_[i] == n) {
            for (int j = i; j < noteStackSize_ - 1; ++j) noteStack_[j] = noteStack_[j + 1];
            --noteStackSize_; break;
        }
    }

    void setAccent(Voice& v) { v.accentGain = 1.f + eff_[Accent] * std::max(0.f, v.vel - 0.6f) * 2.5f; }

    void startVoice(Voice& v, int note, float vel, bool glideFromCurrent) {
        const bool wasActive = v.active;
        v.active = true; v.released = false; v.note = note; v.vel = vel; v.age = ++ageCounter_;
        v.target = mtof(note);
        if (!glideFromCurrent) v.freq = v.target;
        v.envStage = 1;
        if (!wasActive) { v.env = 0.f; v.oscPhase = 0.f; v.subPhase = 0.f; }
        v.fEnv = 1.f;
        v.strikeEnv = 1.f;
        setAccent(v);
        for (int k = 0; k < kNumPartials; ++k) {
            v.pEnv[k] = 1.f;
            if (!wasActive) { v.pPhase[k] = v.rng.uni(); v.drift[k] = v.rng.bi() * 0.5f; v.flut[k] = 0.f; }
            v.driftTgt[k] = v.rng.bi(); v.driftCnt[k] = 0;
            v.pan[k] = ((k & 1) ? -1.f : 1.f) * (0.35f + 0.65f * v.rng.uni());
        }
        v.lastChaos = -1;
    }

    float lfoValue(int shape, int rateIdx, uint32_t salt) const {
        const double beats = kRateBeats[std::clamp(rateIdx, 0, kNumRates - 1)];
        const double pos = ppq_ / beats;
        const double cyc = std::floor(pos);
        const float p = (float) (pos - cyc);
        switch (shape) {
            case 0: return sineTable()(p);
            case 1: return 1.f - 4.f * std::fabs(p - 0.5f);
            case 2: return p < 0.5f ? 1.f : -1.f;
            default: { Rng r((uint32_t) (int64_t) cyc * 7919u + salt); r.next(); return r.bi(); }
        }
    }

    void updateControl() {
        // valeurs effectives = base + macros
        float norm[NumParams];
        for (int p = 0; p < NumParams; ++p) norm[p] = toNorm(p, base_[p]);
        for (const auto& t : kMacroTargets) norm[t.param] += base_[Macro1 + t.macro] * t.amount;
        for (int p = 0; p < NumParams; ++p)
            eff_[p] = kParams[p].numChoices ? base_[p] : fromNorm(p, norm[p]);

        lfo1_ = lfoValue((int) eff_[Lfo1Shape], (int) eff_[Lfo1Rate], 11u) * eff_[Lfo1Depth];
        lfo2_ = lfoValue((int) eff_[Lfo2Shape], (int) eff_[Lfo2Rate], 23u) * eff_[Lfo2Depth];
        const double cb = kRateBeats[std::clamp((int) eff_[ChaosRate], 0, kNumRates - 1)];
        chaosCycle_ = (int) std::floor(ppq_ / cb);

        brume_.setSize(eff_[BrumeSize]);
        brumeMix_ = eff_[BrumeMix] * 1.2f;
        dryGain_ = 1.f - 0.5f * eff_[BrumeMix];
        outGain_ = 0.1f + 1.6f * eff_[Gain] * eff_[Gain];

        const float ctrlDt = kCtrl / sr_;
        // coefficients d'enveloppe
        attInc_ = ctrlDt / std::max(0.001f, eff_[Attack]);
        decMul_ = std::exp(-ctrlDt / (eff_[Decay] * 0.3f));
        relMul_ = std::exp(-ctrlDt / (eff_[Release] * 0.3f));
        fEnvMul_ = std::exp(-ctrlDt / (eff_[FltDecay] * 0.3f));
        strikeMul_ = std::exp(-ctrlDt / 0.012f);
        glideMul_ = eff_[Glide] > 0.001f ? std::exp(-ctrlDt / (eff_[Glide] * eff_[Glide] * 0.6f + 0.002f)) : 0.f;

        // spectre
        const float inh = std::clamp(eff_[Inharm] + 0.4f * lfo1_, 0.f, 1.f);
        const float bright = std::clamp(eff_[Bright] + 0.3f * lfo1_, 0.f, 1.f);
        const float B = inh * inh * 0.06f;
        const float tilt = 2.4f - 2.2f * bright;
        float sum2 = 0.f;
        for (int k = 0; k < kNumPartials; ++k) {
            const float kk = (float) (k + 1);
            ratio_[k] = kk * std::sqrt(1.f + B * kk * kk) + inh * inh * 0.45f * std::sin(kk * 2.39f) * (k > 0);
            amp_[k] = std::pow(kk, -tilt);
            sum2 += amp_[k] * amp_[k];
        }
        const float an = 1.f / std::sqrt(sum2);
        for (int k = 0; k < kNumPartials; ++k) amp_[k] *= an;

        const float pd = eff_[PartDecay];
        partSustain_ = pd > 0.985f;
        const float T = 0.04f * std::pow(250.f, pd);
        for (int k = 0; k < kNumPartials; ++k)
            pDecMul_[k] = partSustain_ ? 1.f : std::exp(-ctrlDt / (T / (1.f + 0.45f * k)));

        // filtre
        reso_ = eff_[Reso];
        for (auto& v : voices_) if (v.active) controlVoice(v, ctrlDt);
    }

    void controlVoice(Voice& v, float ctrlDt) {
        // enveloppes
        switch (v.envStage) {
            case 1: v.env += attInc_; if (v.env >= 1.f) { v.env = 1.f; v.envStage = 2; } break;
            case 2: v.env = eff_[Sustain] + (v.env - eff_[Sustain]) * decMul_; break;
            case 3: v.env *= relMul_; if (v.env < 0.0002f) { v.active = false; v.env = 0.f; } break;
        }
        v.fEnv *= fEnvMul_;
        v.strikeEnv *= strikeMul_;
        v.freq = v.target + (v.freq - v.target) * glideMul_;

        // chaos : nouveau tirage à chaque pas rythmique
        if (v.lastChaos != chaosCycle_) {
            v.lastChaos = chaosCycle_;
            for (int k = 0; k < kNumPartials; ++k) {
                v.chaosTgt[k] = v.rng.bi() * (k == 0 ? 0.25f : 1.f);
                if (eff_[ChaosDepth] > 0.f) v.flutTgt[k] = v.rng.uni() * eff_[ChaosDepth];
            }
        }
        const float driftRate = ctrlDt * 1.5f, chaosSlew = 0.35f;
        const float flutterHz = 3.f + 20.f * eff_[Flutter];
        for (int k = 0; k < kNumPartials; ++k) {
            if (--v.driftCnt[k] <= 0) { v.driftTgt[k] = v.rng.bi(); v.driftCnt[k] = (int) ((0.4f + v.rng.uni() * 1.6f) / ctrlDt); }
            v.drift[k] += (v.driftTgt[k] - v.drift[k]) * driftRate;
            v.chaos[k] += (v.chaosTgt[k] - v.chaos[k]) * chaosSlew;
            if (--v.flutCnt[k] <= 0) { v.flutTgt[k] = v.rng.uni(); v.flutCnt[k] = (int) ((0.5f + v.rng.uni()) / (flutterHz * ctrlDt)); }
            v.flut[k] += (v.flutTgt[k] - v.flut[k]) * std::min(1.f, flutterHz * ctrlDt * 3.f);
            v.pEnv[k] *= pDecMul_[k];

            const float cents = eff_[Drift] * 28.f * v.drift[k] * (k == 0 ? 0.3f : 1.f)
                              + eff_[ChaosDepth] * 140.f * v.chaos[k];
            const float f = v.freq * ratio_[k] * std::exp2(cents / 1200.f);
            v.pInc[k] = f < sr_ * 0.45f ? f / sr_ : 0.f;
            const float a = amp_[k] * v.pEnv[k] * (1.f - std::min(1.f, eff_[Flutter] + eff_[ChaosDepth] * 0.5f) * v.flut[k]);
            const float pan = v.pan[k] * eff_[Spread];
            v.pAmpL[k] = a * std::sqrt(0.5f * (1.f - pan));
            v.pAmpR[k] = a * std::sqrt(0.5f * (1.f + pan));
        }

        // filtre (TPT SVF) : coupure + enveloppe (avec accent) + LFO2
        const float oct = eff_[EnvAmt] * v.fEnv * 7.f * v.accentGain + lfo2_ * 3.5f;
        float fc = std::clamp(eff_[Cutoff] * std::exp2(oct), 20.f, sr_ * 0.45f);
        v.g = std::tan(3.14159265f * fc / sr_);
        v.k = 2.f - 1.96f * (reso_ + (v.accentGain - 1.f) * 0.15f > 1.f ? 1.f : reso_ + (v.accentGain - 1.f) * 0.15f);
    }

    inline void renderVoice(Voice& v, float& L, float& R) {
        const auto& sn = sineTable();
        const float f = v.freq;
        const float dt = f / sr_;

        // --- oscillateur : sinus -> dent de scie (polyBLEP) puis pliage
        v.oscPhase += dt; if (v.oscPhase >= 1.f) v.oscPhase -= 1.f;
        const float saw = 2.f * v.oscPhase - 1.f - polyBlep(v.oscPhase, dt);
        const float sine = sn(v.oscPhase);
        float osc = sine + (saw - sine) * eff_[OscShape];
        if (eff_[Fold] > 0.001f) osc = sn(0.25f * osc * (1.f + 5.f * eff_[Fold]) + 1.f);  // sin(π/2·x·g)
        float mono = osc * eff_[OscLevel];

        // --- matière : bruit + poussière + frappe dans un peigne accordé
        float exc = v.rng.bi() * (eff_[Noise] * 0.6f + eff_[Strike] * v.strikeEnv * 2.f);
        if (eff_[Dust] > 0.f && v.rng.uni() < eff_[Dust] * eff_[Dust] * 0.05f) exc += v.rng.bi() * 3.f;
        {
            const int n = (int) v.comb.size();
            float d = std::min(sr_ / f, (float) (n - 2));
            float rp = v.combW - d; if (rp < 0) rp += n;
            int i0 = (int) rp; float fr = rp - i0; int i1 = i0 + 1; if (i1 >= n) i1 = 0;
            float del = v.comb[i0] + fr * (v.comb[i1] - v.comb[i0]);
            v.combLp += 0.6f * (del - v.combLp);
            const float fb = eff_[Comb] * 0.985f;
            float y = exc + fb * v.combLp;
            v.comb[v.combW] = y;
            if (++v.combW >= n) v.combW = 0;
            mono += y * (1.f - 0.75f * eff_[Comb]) * 0.7f;
        }

        // --- spectre : partiels additifs stéréo
        float pl = 0.f, pr = 0.f;
        for (int k = 0; k < kNumPartials; ++k) {
            v.pPhase[k] += v.pInc[k]; if (v.pPhase[k] >= 1.f) v.pPhase[k] -= 1.f;
            const float s = sn(v.pPhase[k]);
            pl += s * v.pAmpL[k]; pr += s * v.pAmpR[k];
        }
        float sl = mono + pl * eff_[PartLevel] * 1.4f;
        float sr = mono + pr * eff_[PartLevel] * 1.4f;

        // --- mutation : anneau
        if (eff_[Ring] > 0.001f) {
            v.ringPhase += dt * eff_[RingRatio]; while (v.ringPhase >= 1.f) v.ringPhase -= 1.f;
            const float m = (1.f - eff_[Ring]) + eff_[Ring] * sn(v.ringPhase) * 1.3f;
            sl *= m; sr *= m;
        }
        // --- mutation : écrasement (bits + fréquence)
        if (eff_[Crush] > 0.001f) {
            const int hold = 1 + (int) (eff_[Crush] * eff_[Crush] * 40.f);
            if (--v.crushCnt <= 0) {
                v.crushCnt = hold;
                const float q = std::exp2(15.f - 12.f * eff_[Crush]);
                v.crushHold[0] = std::round(sl * q) / q;
                v.crushHold[1] = std::round(sr * q) / q;
            }
            sl = v.crushHold[0]; sr = v.crushHold[1];
        }

        // --- filtre passe-bas résonant (TPT SVF) + saturation
        const float a1 = 1.f / (1.f + v.g * (v.g + v.k)), a2 = v.g * a1, a3 = v.g * a2;
        float io[2] = { sl, sr };
        for (int c = 0; c < 2; ++c) {
            const float v3 = io[c] - v.s2[c];
            const float v1 = a1 * v.s1[c] + a2 * v3;
            const float v2 = v.s2[c] + a2 * v.s1[c] + a3 * v3;
            v.s1[c] = 2.f * v1 - v.s1[c];
            v.s2[c] = 2.f * v2 - v.s2[c];
            io[c] = v2;
        }
        const float dr = eff_[Drive];
        if (dr > 0.001f) {
            const float gd = 1.f + dr * dr * 25.f, bias = 0.15f * dr;
            const float comp = 1.f / std::tanh(gd * 0.7f + 0.3f);
            for (float& x : io) x = (std::tanh(x * gd + bias) - std::tanh(bias)) * comp;
        }

        const float amp = v.env * (0.55f + 0.45f * v.vel) * std::min(v.accentGain, 1.6f);
        L += io[0] * amp; R += io[1] * amp;

        // --- sub (sinus une octave en dessous, propre)
        v.subPhase += dt * 0.5f; if (v.subPhase >= 1.f) v.subPhase -= 1.f;
        subBus_ += sn(v.subPhase) * eff_[Sub] * amp * 0.5f;
    }

    float sr_ = 48000.f;
    float base_[NumParams] {}, eff_[NumParams] {};
    Voice voices_[kMaxVoices];
    Brume brume_;
    uint32_t ageCounter_ = 0;
    int noteStack_[32] {}; int noteStackSize_ = 0;
    int ctrlCount_ = 0;
    double bpm_ = 174.0, ppq_ = 0.0;
    float lfo1_ = 0, lfo2_ = 0; int chaosCycle_ = 0;
    float ratio_[kNumPartials] {}, amp_[kNumPartials] {}, pDecMul_[kNumPartials] {};
    bool partSustain_ = true;
    float attInc_ = 1, decMul_ = 0.9f, relMul_ = 0.9f, fEnvMul_ = 0.9f, strikeMul_ = 0.9f, glideMul_ = 0;
    float dcX_[2] {}, dcY_[2] {};
    float reso_ = 0.2f, brumeMix_ = 0.2f, dryGain_ = 1.f, outGain_ = 1.f, subBus_ = 0.f;
};

} // namespace limaille
