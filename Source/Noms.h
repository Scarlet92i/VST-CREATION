// =====================================================================================
//  NOMS AFFICHÉS — c'est le seul fichier à modifier pour renommer les potards.
//
//  - Change uniquement le texte entre guillemets. Les accents sont autorisés.
//  - Le nom sert à la fois au-dessus du potard et dans Ableton (liste des paramètres,
//    automation, mapping MIDI).
//  - Renommer ne casse ni tes projets Ableton ni tes mappings : ils utilisent un
//    identifiant interne (dans dsp/Params.h) qui, lui, ne change pas.
//  - Garde des noms courts (environ 14 caractères max) pour qu'ils tiennent au-dessus du potard.
//  - Après modification : recompile (ou pousse sur GitHub, qui recompile tout seul).
// =====================================================================================
#pragma once
#include "dsp/Params.h"

namespace limaille {

// ---- Titres des sections de l'interface
inline const char* const kTitreCorps      = "CORPS";
inline const char* const kTitreSpectre    = "SPECTRE";
inline const char* const kTitreMatiere    = "MATIÈRE";
inline const char* const kTitreMutation   = "MUTATION";
inline const char* const kTitreFiltre     = "FILTRE";
inline const char* const kTitreEnveloppe  = "ENVELOPPE";
inline const char* const kTitreEspace     = "ESPACE / JEU";
inline const char* const kTitreModulation = "MODULATION (synchro tempo)";
inline const char* const kTitreMacros     = "MACROS LIVE";

// ---- Nom de chaque potard          { paramètre,  "Nom affiché" }
struct Nom { ParamId param; const char* texte; };

inline const Nom kNoms[] = {
    // Corps
    { OscLevel,   "Osc" },
    { OscShape,   "Forme" },
    { Fold,       "Pliage" },
    { Sub,        "Sub" },
    // Spectre
    { PartLevel,  "Spectre" },
    { Inharm,     "Inharmonicité" },
    { Bright,     "Brillance" },
    { PartDecay,  "Tenue spectre" },
    { Drift,      "Dérive" },
    { Flutter,    "Grouillement" },
    { Spread,     "Largeur" },
    // Matière
    { Noise,      "Bruit" },
    { Dust,       "Poussière" },
    { Strike,     "Frappe" },
    { Comb,       "Résonance bruit" },
    // Mutation
    { Ring,       "Anneau" },
    { RingRatio,  "Ratio anneau" },
    { Crush,      "Écrasement" },
    { Drive,      "Saturation" },
    // Filtre
    { Cutoff,     "Coupure" },
    { Reso,       "Résonance" },
    { EnvAmt,     "Env filtre" },
    { FltDecay,   "Decay filtre" },
    { Accent,     "Accent" },
    // Enveloppe
    { Attack,     "Attaque" },
    { Decay,      "Decay" },
    { Sustain,    "Sustain" },
    { Release,    "Release" },
    // Espace / jeu
    { BrumeMix,   "Brume" },
    { BrumeSize,  "Taille brume" },
    { Glide,      "Glisse" },
    { Gain,       "Volume" },
    { Mono,       "Mono" },
    // Modulation
    { Lfo1Rate,   "LFO1 vitesse" },
    { Lfo1Shape,  "LFO1 forme" },
    { Lfo1Depth,  "LFO1 prof." },
    { Lfo2Rate,   "LFO2 vitesse" },
    { Lfo2Shape,  "LFO2 forme" },
    { Lfo2Depth,  "LFO2 prof." },
    { ChaosRate,  "Chaos vitesse" },
    { ChaosDepth, "Chaos" },
    // Macros live
    { Macro1,     "Étrangeté" },
    { Macro2,     "Matière" },
    { Macro3,     "Espace" },
    { Macro4,     "Mouvement" },
    { Macro5,     "Ouverture" },
    { Macro6,     "Corps" },
    { Macro7,     "Tension" },
    { Macro8,     "Saleté" },
};

// Renvoie le nom affiché d'un paramètre (ou son nom technique s'il manque dans la liste).
inline const char* nomDe (int p)
{
    for (const auto& n : kNoms)
        if (n.param == p) return n.texte;
    return kParams[p].name;
}

} // namespace limaille
