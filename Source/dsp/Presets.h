// Limaille - presets d'usine (valeurs réelles, les paramètres absents gardent leur valeur par défaut)
#pragma once
#include "Params.h"
#include <initializer_list>
#include <utility>

namespace limaille {

struct Preset {
    const char* name;
    std::initializer_list<std::pair<int, float>> values;
};

inline const Preset kPresets[] = {
    { "Init", {} },

    // --- Jungle / DnB / breakbeat
    { "Reese rouille", { {OscLevel,0.8f},{OscShape,1.f},{PartLevel,0.45f},{Inharm,0.12f},{Bright,0.55f},{Drift,0.7f},{Spread,0.9f},
        {ChaosDepth,0.f},{Cutoff,900.f},{Reso,0.25f},{EnvAmt,0.1f},{Lfo2Rate,7},{Lfo2Shape,0},{Lfo2Depth,0.35f},{Sub,0.7f},
        {Drive,0.35f},{Mono,1},{Glide,0.25f},{BrumeMix,0.1f},{Attack,0.01f},{Sustain,1.f},{Release,0.2f} } },
    { "Pad amen brumeux", { {OscLevel,0.2f},{OscShape,0.3f},{PartLevel,0.8f},{Inharm,0.25f},{Bright,0.45f},{Drift,0.6f},{Flutter,0.45f},
        {Spread,1.f},{Noise,0.12f},{Comb,0.8f},{Cutoff,3500.f},{Reso,0.1f},{EnvAmt,0.f},{Attack,1.2f},{Decay,2.f},{Sustain,0.85f},
        {Release,3.5f},{Lfo1Rate,8},{Lfo1Depth,0.4f},{BrumeMix,0.6f},{BrumeSize,0.85f} } },
    { "Cloches de quai", { {OscLevel,0.f},{PartLevel,1.f},{Inharm,0.75f},{Bright,0.7f},{PartDecay,0.55f},{Drift,0.25f},{Spread,0.8f},
        {Strike,0.6f},{Comb,0.6f},{Cutoff,12000.f},{Reso,0.05f},{EnvAmt,0.f},{Decay,3.f},{Sustain,0.f},{Release,2.5f},
        {BrumeMix,0.45f},{BrumeSize,0.7f} } },
    { "Sub glitch", { {OscLevel,0.3f},{OscShape,0.f},{Fold,0.35f},{PartLevel,0.5f},{Inharm,0.4f},{ChaosRate,2},{ChaosDepth,0.45f},
        {Crush,0.35f},{Sub,1.f},{Cutoff,2500.f},{Reso,0.3f},{EnvAmt,0.35f},{FltDecay,0.15f},{Decay,0.4f},{Sustain,0.6f},{Release,0.15f},
        {Mono,1},{Glide,0.1f},{BrumeMix,0.05f} } },
    { "Nappe de station", { {OscLevel,0.f},{PartLevel,0.9f},{Inharm,0.5f},{Bright,0.35f},{Drift,1.f},{Flutter,0.7f},{Spread,1.f},
        {Noise,0.2f},{Dust,0.3f},{Comb,0.7f},{Ring,0.2f},{RingRatio,0.5f},{Cutoff,5000.f},{EnvAmt,0.f},{Attack,2.5f},{Sustain,1.f},
        {Release,6.f},{Lfo1Rate,9},{Lfo1Shape,1},{Lfo1Depth,0.6f},{BrumeMix,0.75f},{BrumeSize,1.f} } },
    { "Melo verre pile", { {OscLevel,0.25f},{OscShape,0.f},{PartLevel,0.8f},{Inharm,0.35f},{Bright,0.6f},{PartDecay,0.6f},{Drift,0.3f},
        {Flutter,0.2f},{Strike,0.35f},{Cutoff,7000.f},{EnvAmt,0.3f},{FltDecay,0.3f},{Decay,0.8f},{Sustain,0.3f},{Release,1.2f},
        {ChaosRate,4},{ChaosDepth,0.12f},{BrumeMix,0.35f},{BrumeSize,0.6f} } },
    { "Break poussiere", { {OscLevel,0.1f},{PartLevel,0.5f},{Inharm,0.6f},{Noise,0.35f},{Dust,0.75f},{Strike,0.8f},{Comb,0.9f},
        {Crush,0.3f},{Cutoff,6000.f},{Reso,0.2f},{Decay,0.35f},{Sustain,0.f},{Release,0.3f},{ChaosRate,2},{ChaosDepth,0.3f},{BrumeMix,0.25f} } },

    // --- Tekno / mentale
    { "Acide rouille 303", { {OscLevel,1.f},{OscShape,1.f},{PartLevel,0.15f},{Inharm,0.1f},{Cutoff,300.f},{Reso,0.85f},{EnvAmt,0.6f},
        {FltDecay,0.18f},{Accent,0.8f},{Drive,0.55f},{Decay,0.3f},{Sustain,0.7f},{Release,0.05f},{Mono,1},{Glide,0.3f},{BrumeMix,0.05f} } },
    { "Mentale hurlante", { {OscLevel,0.9f},{OscShape,1.f},{Fold,0.45f},{PartLevel,0.4f},{Inharm,0.3f},{Drift,0.5f},{Spread,0.8f},
        {Ring,0.3f},{RingRatio,2.01f},{Cutoff,1200.f},{Reso,0.7f},{EnvAmt,0.5f},{FltDecay,0.5f},{Lfo2Rate,2},{Lfo2Shape,3},{Lfo2Depth,0.45f},
        {Drive,0.85f},{Crush,0.15f},{Mono,1},{Glide,0.35f},{Sustain,1.f},{Release,0.1f},{BrumeMix,0.1f} } },
    { "Tekno metal stab", { {OscLevel,0.6f},{OscShape,0.8f},{Fold,0.3f},{PartLevel,0.7f},{Inharm,0.65f},{Bright,0.8f},{PartDecay,0.45f},
        {Ring,0.45f},{RingRatio,1.41f},{Strike,0.5f},{Cutoff,2500.f},{Reso,0.5f},{EnvAmt,0.6f},{FltDecay,0.12f},{Drive,0.6f},
        {Decay,0.25f},{Sustain,0.f},{Release,0.2f},{BrumeMix,0.3f},{BrumeSize,0.4f} } },
    { "Scie hardtek", { {OscLevel,1.f},{OscShape,1.f},{Fold,0.6f},{PartLevel,0.3f},{Inharm,0.05f},{Spread,0.7f},{Drift,0.4f},
        {Cutoff,2200.f},{Reso,0.4f},{EnvAmt,0.3f},{FltDecay,0.25f},{Lfo2Rate,2},{Lfo2Shape,2},{Lfo2Depth,0.5f},{Drive,0.9f},{Crush,0.25f},
        {Sub,0.4f},{Sustain,1.f},{Release,0.1f},{Mono,1},{Glide,0.15f},{BrumeMix,0.08f} } },
};
inline constexpr int kNumPresets = (int) (sizeof(kPresets) / sizeof(kPresets[0]));

template <typename SetFn>
inline void applyPreset(int index, SetFn&& set) {
    for (int p = 0; p < NumParams; ++p) set(p, kParams[p].def);
    for (auto& [p, v] : kPresets[index].values) set(p, v);
}

} // namespace limaille
