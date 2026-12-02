# Visuels à dessiner pour Limaille

L'interface actuelle est dessinée en code (capture : `interface-v0.1.png`). Elle sera remplacée par tes images
pour garder le côté fait main. Tu peux dessiner à la main et scanner, peindre, photographier de la vraie rouille ou du métal :
tout marche tant que les fichiers respectent les règles ci-dessous.

## Règles générales

- **Format : PNG.** Transparence (canal alpha) quand c'est indiqué.
- **Taille : double résolution (x2)** pour que ce soit net sur les écrans haute définition. Les tailles ci-dessous sont déjà en x2.
- Fenêtre du plugin : **1100 × 720** points, donc le fond fait **2200 × 1440 px**.
- Nomme les fichiers exactement comme dans la liste. Envoie-les tous d'un coup ou au fur et à mesure.

## Liste

| # | Fichier | Taille (px) | Transparence | Ce que c'est |
|---|---------|-------------|--------------|--------------|
| 1 | `fond.png` | 2200 × 1440 | non | Fond complet de la fenêtre. Laisse des zones calmes là où sont les sections (voir la capture). Ne dessine pas les potards dessus. |
| 2 | `logo.png` | 600 × 120 | oui | Le nom « Limaille » (ou le nom final), en haut à gauche. |
| 3 | `potard_petit.png` | 112 × 112 par image | oui | Le petit potard, **vu de face, pointeur vers le haut (midi)**. Je le fais tourner en code. |
| 4 | `potard_grand.png` | 224 × 224 | oui | Le gros potard des 8 macros, même principe. |
| 5 | `anneau_petit.png` / `anneau_grand.png` | 136 × 136 / 260 × 260 | oui | Optionnel : la bague fixe autour du potard (graduations, rayures). Elle ne tourne pas. |
| 6 | `panneau.png` | 800 × 300 | oui | Une plaque de section (métal, carton, scotch…). Je l'étire, donc garde les bords simples, ou dis-moi la largeur de bord à ne pas étirer. |
| 7 | `bouton_mono_off.png` / `bouton_mono_on.png` | 96 × 48 | oui | L'interrupteur Mono, éteint et allumé. |
| 8 | `menu.png` | 360 × 48 | oui | Le fond des menus déroulants (presets, vitesses de LFO). |
| 9 | `police.ttf` ou `police.otf` | — | — | Optionnel : une police pour les noms (la tienne, ou une police libre de droits). Sinon, tu peux m'envoyer chaque titre de section dessiné à la main (`titre_corps.png`, `titre_spectre.png`, etc.). |
| 10 | `icone.png` | 1024 × 1024 | oui | Optionnel : l'icône de la version autonome. |

## Option « filmstrip » pour les potards

Si tu veux que le potard change d'aspect en tournant (lumière, usure), dessine plutôt une **bande verticale** de
64 images du potard, de la position minimum à maximum, chacune en 112 × 112 px (donc 112 × 7168 px pour le petit).
Sinon, une seule image tournée suffit.

## Couleurs actuelles (pour t'inspirer ou pour changer)

- Fond : `#1B1916` · Panneaux : `#26221E` · Rouille (accents) : `#C8662F` · Métal : `#B9B3A7` · Texte : `#E8E0D2`
