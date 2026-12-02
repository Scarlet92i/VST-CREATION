# Limaille

Synthé VST3 fait maison de **textures étranges mais jouables**, pensé pour les mélodies et les ambiances
jungle, DnB et breakbeat, et pour les leads acides et sales en tekno et mentale. Utilisable en live dans Ableton.

![Interface v0.1](docs/interface-v0.1.png)

## Moteur sonore

Chaque voix mélange trois sources, puis les passe dans une chaîne de mutation :

1. **Corps** : un oscillateur qui va du sinus à la dent de scie, avec un pliage d'onde (wavefolder) et un sub une octave en dessous.
2. **Spectre** : 12 partiels additifs. **Inharmonicité** les étire de l'harmonique vers la cloche et le métal,
   **Dérive** les fait bouger lentement, **Grouillement** fait scintiller leur volume, **Largeur** les étale en stéréo.
3. **Matière** : bruit, crépitements (poussière) et une frappe à l'attaque, passés dans un peigne accordé sur la note : le bruit devient une note.
4. **Mutation** : modulation en anneau, écrasement (bitcrush + sample rate), filtre passe-bas résonant façon acide
   (enveloppe, accent par vélocité, glisse en mode mono), saturation asymétrique.
5. **Brume** : réverb stéréo diffuse (8 lignes de retard).

Modulation synchronisée au tempo d'Ableton : **LFO1** fait onduler le spectre, **LFO2** le filtre,
et **Chaos** tire au hasard la hauteur des partiels à chaque pas (1/16 à 174 BPM, etc.).

## Macros live

| Macro | Ce qu'elle pousse |
|-------|-------------------|
| M1 Étrangeté | inharmonicité, anneau, dérive |
| M2 Matière | bruit, poussière, écrasement, peigne |
| M3 Espace | brume, taille, release |
| M4 Mouvement | profondeur des LFO, chaos, grouillement |
| M5 Ouverture | coupure, brillance, enveloppe filtre |
| M6 Corps | sub, oscillateur, pliage |
| M7 Tension | résonance, peigne, accent |
| M8 Saleté | saturation, écrasement, pliage |

## Presets et démos

Les démos sont générées par le moteur lui-même, sans le plugin (`tools/render_demos.cpp`), dans `demos/`.

| Preset | Style | Démo |
|--------|-------|------|
| Reese rouillé | basse reese DnB, mono glissée | `01_reese_rouille.mp3` |
| Pad amen brumeux | nappe | `02_pad_amen_brumeux.mp3` |
| Cloches de quai | cloches métalliques | `03_cloches_de_quai.mp3` |
| Sub glitch | sub + chaos rythmique | `04_sub_glitch.mp3` |
| Nappe de station | ambiance très large | `05_nappe_de_station.mp3` |
| Mélo verre pilé | mélodie jungle | `06_melo_verre_pile.mp3` |
| Break poussière | percussif, granuleux | `07_break_poussiere.mp3` |
| Acide rouillé 303 | ligne acide tekno | `08_acide_rouille_303.mp3` |
| Mentale hurlante | lead mentale saturé | `09_mentale_hurlante.mp3` |
| Tekno métal stab | stab métallique | `10_tekno_metal_stab.mp3` |
| Scie hardtek | lead scie saturée | `11_scie_hardtek.mp3` |

## Compiler sous Windows

Prérequis : **Visual Studio 2022 ou plus récent** (charge de travail « Développement Desktop en C++ ») et **CMake 3.22+**. JUCE 8 est téléchargé automatiquement.

```bat
cmake -B build -A x64
cmake --build build --config Release --target Limaille_VST3
```

Le plugin est dans `build\Limaille_artefacts\Release\VST3\Limaille.vst3`. Copie ce dossier dans
`C:\Program Files\Common Files\VST3\`, puis dans Ableton : Préférences > Plug-ins > activer « VST3 système » et « Rescan ».

**Sans rien installer :** chaque push sur GitHub compile automatiquement le plugin (onglet *Actions* du dépôt,
artefact `Limaille-Windows-VST3` à télécharger).

Générer les démos : `cmake --build build --config Release --target render_demos`, puis lancer `render_demos demos`.

## Renommer les potards

Tous les noms affichés (au-dessus des potards, titres des sections, et noms vus par Ableton) sont dans
**`Source/Noms.h`**. Change le texte entre guillemets, puis recompile. Tes projets et mappings Ableton
ne cassent pas, car ils utilisent des identifiants internes qui ne changent pas.

## Live avec Ableton 12/13 et un Launch Control

Tous les paramètres sont automatisables et visibles par Ableton, donc chaque potard se mappe en MIDI.

1. Glisse Limaille sur une piste MIDI, puis déplie le device (petit triangle) : les paramètres apparaissent.
   S'il en manque, clique sur **Configure** et touche les potards voulus dans la fenêtre du plugin.
2. **Ctrl+M** (mode MIDI Map), clique sur un paramètre, tourne le potard du Launch Control. **Ctrl+M** pour sortir.

Mapping suggéré :

- **Rangée de potards 1** : les 8 macros (M1 à M8).
- **Rangée de potards 2** : Coupure, Résonance, Inharmonicité, Anneau, Écrasement, Brume, LFO2 prof., Chaos.
- **Pads** : mappe un pad sur une macro ou sur un effet (Chaos, Écrasement, Anneau) pour le **déclencher** d'un coup.
  Dans la fenêtre de mapping d'Ableton, règle Min/Max pour choisir l'intensité du déclenchement, et le mode
  (Toggle ou Momentary) dans les réglages du Launch Control.
- Tu peux aussi mettre Limaille dans un **Instrument Rack** et mapper ses macros sur celles du rack.

## Hypothèses de cette première version

- Nom provisoire « Limaille », interface provisoire dessinée en code en attendant les visuels (voir `docs/VISUELS.md`).
- 8 voix de polyphonie, mode mono avec glisse et legato pour les basses et l'acide.
- Pas de MPE ni de séquenceur interne (Ableton s'en charge).
- Testé ici en compilation Linux et en rendu hors ligne. Pas encore testé dans Ableton sous Windows.
