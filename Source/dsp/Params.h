// Limaille - table des paramètres (source unique pour le moteur, le plugin et le rendu des démos)
#pragma once
#include <cmath>
#include <algorithm>

namespace limaille {

enum ParamId {
    // Excitation / corps
    OscLevel, OscShape, Fold, Sub,
    // Spectre (partiels additifs)
    PartLevel, Inharm, Bright, PartDecay, Drift, Flutter, Spread,
    // Matière (bruit tonal)
    Noise, Dust, Strike, Comb,
    // Mutation
    Ring, RingRatio, Crush,
    // Filtre (acide)
    Cutoff, Reso, EnvAmt, FltDecay, Accent,
    // Enveloppe d'amplitude
    Attack, Decay, Sustain, Release,
    // Modulation synchronisée au tempo
    Lfo1Rate, Lfo1Shape, Lfo1Depth,
    Lfo2Rate, Lfo2Shape, Lfo2Depth,
    ChaosRate, ChaosDepth,
    // Espace / sortie
    BrumeMix, BrumeSize, Drive, Gain,
    // Jeu
    Mono, Glide,
    // Macros live
    Macro1, Macro2, Macro3, Macro4, Macro5, Macro6, Macro7, Macro8,
    NumParams
};

struct ParamDef {
    const char* id;
    const char* name;       // nom technique de secours : les noms affichés sont dans Source/Noms.h
    float min, max, def;
    float skew;       // convention JUCE : valeur = min + (max-min) * n^(1/skew)
    int numChoices;   // 0 = continu
};

static constexpr int kNumRates = 10;
inline const char* const kRateNames[kNumRates] = { "1/32", "1/16T", "1/16", "1/8T", "1/8", "1/4", "1/2", "1 mes", "2 mes", "4 mes" };
inline constexpr float kRateBeats[kNumRates]   = { 0.125f, 1.f/6.f, 0.25f, 1.f/3.f, 0.5f, 1.f, 2.f, 4.f, 8.f, 16.f };
static constexpr int kNumShapes = 4;
inline const char* const kShapeNames[kNumShapes] = { "Sinus", "Triangle", "Carre", "Aleatoire" };

inline const ParamDef kParams[NumParams] = {
    { "osc_level",  "Osc",            0.f, 1.f,   0.5f,  1.f, 0 },
    { "osc_shape",  "Forme",          0.f, 1.f,   0.6f,  1.f, 0 },
    { "fold",       "Pliage",         0.f, 1.f,   0.0f,  1.f, 0 },
    { "sub",        "Sub",            0.f, 1.f,   0.0f,  1.f, 0 },

    { "part_level", "Spectre",        0.f, 1.f,   0.6f,  1.f, 0 },
    { "inharm",     "Inharmonicite",  0.f, 1.f,   0.2f,  1.f, 0 },
    { "bright",     "Brillance",      0.f, 1.f,   0.5f,  1.f, 0 },
    { "part_decay", "Tenue spectre",  0.f, 1.f,   1.0f,  1.f, 0 },
    { "drift",      "Derive",         0.f, 1.f,   0.2f,  1.f, 0 },
    { "flutter",    "Grouillement",   0.f, 1.f,   0.1f,  1.f, 0 },
    { "spread",     "Largeur",        0.f, 1.f,   0.5f,  1.f, 0 },

    { "noise",      "Bruit",          0.f, 1.f,   0.0f,  1.f, 0 },
    { "dust",       "Poussiere",      0.f, 1.f,   0.0f,  1.f, 0 },
    { "strike",     "Frappe",         0.f, 1.f,   0.2f,  1.f, 0 },
    { "comb",       "Resonance bruit",0.f, 1.f,   0.5f,  1.f, 0 },

    { "ring",       "Anneau",         0.f, 1.f,   0.0f,  1.f, 0 },
    { "ring_ratio", "Ratio anneau",   0.25f, 8.f, 1.5f,  0.5f, 0 },
    { "crush",      "Ecrasement",     0.f, 1.f,   0.0f,  1.f, 0 },

    { "cutoff",     "Coupure",        30.f, 18000.f, 6000.f, 0.25f, 0 },
    { "reso",       "Resonance",      0.f, 1.f,   0.2f,  1.f, 0 },
    { "env_amt",    "Env filtre",     -1.f, 1.f,  0.2f,  1.f, 0 },
    { "flt_decay",  "Decay filtre",   0.01f, 4.f, 0.4f,  0.35f, 0 },
    { "accent",     "Accent",         0.f, 1.f,   0.3f,  1.f, 0 },

    { "attack",     "Attaque",        0.001f, 8.f, 0.005f, 0.25f, 0 },
    { "decay",      "Decay",          0.01f, 8.f,  0.5f,   0.3f, 0 },
    { "sustain",    "Sustain",        0.f, 1.f,    0.8f,   1.f, 0 },
    { "release",    "Release",        0.005f, 12.f, 0.4f,  0.25f, 0 },

    { "lfo1_rate",  "LFO1 vitesse",   0.f, kNumRates-1.f, 7.f, 1.f, kNumRates },
    { "lfo1_shape", "LFO1 forme",     0.f, kNumShapes-1.f, 0.f, 1.f, kNumShapes },
    { "lfo1_depth", "LFO1 > spectre", 0.f, 1.f, 0.0f, 1.f, 0 },
    { "lfo2_rate",  "LFO2 vitesse",   0.f, kNumRates-1.f, 2.f, 1.f, kNumRates },
    { "lfo2_shape", "LFO2 forme",     0.f, kNumShapes-1.f, 0.f, 1.f, kNumShapes },
    { "lfo2_depth", "LFO2 > filtre",  0.f, 1.f, 0.0f, 1.f, 0 },
    { "chaos_rate", "Chaos vitesse",  0.f, kNumRates-1.f, 2.f, 1.f, kNumRates },
    { "chaos_depth","Chaos",          0.f, 1.f, 0.0f, 1.f, 0 },

    { "brume_mix",  "Brume",          0.f, 1.f,  0.2f,  1.f, 0 },
    { "brume_size", "Taille brume",   0.f, 1.f,  0.6f,  1.f, 0 },
    { "drive",      "Saturation",     0.f, 1.f,  0.1f,  1.f, 0 },
    { "gain",       "Volume",         0.f, 1.f,  0.7f,  1.f, 0 },

    { "mono",       "Mono",           0.f, 1.f,  0.f,   1.f, 2 },
    { "glide",      "Glisse",         0.f, 1.f,  0.0f,  1.f, 0 },

    { "macro1", "M1 Etrangete", 0.f, 1.f, 0.f, 1.f, 0 },
    { "macro2", "M2 Matiere",   0.f, 1.f, 0.f, 1.f, 0 },
    { "macro3", "M3 Espace",    0.f, 1.f, 0.f, 1.f, 0 },
    { "macro4", "M4 Mouvement", 0.f, 1.f, 0.f, 1.f, 0 },
    { "macro5", "M5 Ouverture", 0.f, 1.f, 0.f, 1.f, 0 },
    { "macro6", "M6 Corps",     0.f, 1.f, 0.f, 1.f, 0 },
    { "macro7", "M7 Tension",   0.f, 1.f, 0.f, 1.f, 0 },
    { "macro8", "M8 Salete",    0.f, 1.f, 0.f, 1.f, 0 },
};

// Chaque macro pousse plusieurs paramètres (en valeur normalisée 0..1).
struct MacroTarget { int macro; int param; float amount; };
inline const MacroTarget kMacroTargets[] = {
    { 0, Inharm, 0.7f },   { 0, Ring, 0.35f },     { 0, Drift, 0.4f },     { 0, RingRatio, 0.2f },
    { 1, Noise, 0.5f },    { 1, Dust, 0.6f },      { 1, Crush, 0.45f },    { 1, Comb, 0.3f },
    { 2, BrumeMix, 0.6f }, { 2, BrumeSize, 0.4f }, { 2, Release, 0.35f },
    { 3, Lfo1Depth, 0.6f },{ 3, Lfo2Depth, 0.6f }, { 3, ChaosDepth, 0.5f },{ 3, Flutter, 0.4f },
    { 4, Cutoff, 0.55f },  { 4, Bright, 0.4f },    { 4, EnvAmt, 0.15f },
    { 5, Sub, 0.6f },      { 5, OscLevel, 0.35f }, { 5, Fold, 0.4f },
    { 6, Reso, 0.55f },    { 6, Comb, 0.4f },      { 6, Accent, 0.4f },
    { 7, Drive, 0.7f },    { 7, Crush, 0.25f },    { 7, Fold, 0.3f },
};

inline float toNorm(int p, float v) {
    const auto& d = kParams[p];
    float n = std::clamp((v - d.min) / (d.max - d.min), 0.f, 1.f);
    return d.skew == 1.f ? n : std::pow(n, d.skew);
}
inline float fromNorm(int p, float n) {
    const auto& d = kParams[p];
    n = std::clamp(n, 0.f, 1.f);
    if (d.skew != 1.f) n = std::pow(n, 1.f / d.skew);
    return d.min + (d.max - d.min) * n;
}

} // namespace limaille
