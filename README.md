# FM-9

Synthétiseur FM 6 opérateurs au format VST3 (Windows et macOS), d'après le synthé de poche **M-VAVE FM-1**, à jouer depuis un clavier maître MIDI. Moteur DX7 (32 algorithmes, compatible SysEx DX7), 6 effets, arpégiateur et séquenceur 16 pas, façade fidèle à la FM-1.

<p align="center">
  <a href="https://github.com/Nine-Hands-Dsp/fm-9/releases/latest/download/FM-9-VST3-Windows.zip"><img alt="Télécharger pour Windows" src="https://img.shields.io/badge/%E2%AC%87%20T%C3%A9l%C3%A9charger-Windows-0078D6?style=for-the-badge"></a>
  <a href="https://github.com/Nine-Hands-Dsp/fm-9/releases/latest/download/FM-9-VST3-macOS.zip"><img alt="Télécharger pour macOS" src="https://img.shields.io/badge/%E2%AC%87%20T%C3%A9l%C3%A9charger-macOS-111111?style=for-the-badge&logo=apple&logoColor=white"></a>
  <br>
  <a href="https://github.com/Nine-Hands-Dsp/fm-9/releases/latest/download/FM-9-Notice.pdf"><img alt="Télécharger la notice (PDF)" src="https://img.shields.io/badge/%F0%9F%93%96%20Notice-PDF-919496?style=for-the-badge"></a>
  <br>
  <a href="https://github.com/Nine-Hands-Dsp/fm-9/releases/latest"><img alt="Dernière version" src="https://img.shields.io/github/v/release/Nine-Hands-Dsp/fm-9?label=derni%C3%A8re%20version&color=3c4044"></a>
</p>

## Ce que fait FM-9

- **Moteur FM 6 opérateurs** façon DX7 : 32 algorithmes, feedback, enveloppes 4 vitesses / 4 niveaux par opérateur, enveloppe de hauteur, LFO 6 formes d'onde, échelonnage clavier, sensibilité à la vélocité, mode ratio / fixe. Cœur **msfa** (licence Apache 2.0, voir `msfa/NOTICE.md`).
- **128 presets** (001-128, banques A à D de 32) ; banque A d'usine, 32 sons originaux. Import et export de **banques SysEx DX7** (.syx de 32 voix) et de voix seules ; les banques importées sont gardées pour tous les projets.
- **12 voix** de polyphonie, mode **MONO** avec glissando (Full Time ou Fingered), pitch bend haut / bas séparés (1 à 24 demi-tons), molette de modulation et aftertouch.
- **Enveloppe ADSR** d'amplitude optionnelle (touche ENV), comme sur la FM-1.
- **6 effets** dans une chaîne réordonnable (FX + SEL) : filtre (passe-bas / passe-bande / passe-haut), reverb (room / hall / plate), delay, distorsion, chorus, phaser.
- **Arpégiateur** : Up, Down, Inclusive, Exclusive, Random, Order, Repeat ; 1 à 4 octaves ; gate, swing, latch ; synchro au tempo de l'hôte.
- **Séquenceur 16 pas** : 16 patterns, chaîne de patterns, preset associé à chaque pattern, enregistrement pas à pas (notes longues, silences), swing, gate, transposition, synchro au transport de Reaper.
- **Façade de la FM-1** : 8 potards animés (MASTER + 7 encodeurs sans fin), écran couleur (oscilloscope, schéma de l'algorithme, grille des effets, pas du séquenceur), 12 touches de fonction, clavier 27 touches jouable à la souris avec ses LED.
- **MIDI** : clavier maître sur tous les canaux ou un seul, Program Change 0-127, réception de SysEx DX7, **MIDI Learn** par clic droit sur un potard (aucun CC assigné par défaut).
- **Skins** : les 6 coloris officiels de la FM-1 (Black, Purple, Orange, Black-Green, Cool Gray, White-Blue), couleurs de la coque, des pavés, des touches, des inscriptions et des LED réglables à la volée, skins enregistrables et échangeables (`.fm9skin`).
- **Arturia KeyStep 37** : profil optionnel (clic droit > MIDI > Controller), les 4 banques de potards de la KeyStep pilotent filtre, enveloppe, effets et LFO.
- **NKS** : export des presets pour Komplete Kontrol et Maschine (bibliothèque utilisateur), avec 6 pages de potards nommées.

## Firmwares de la FM-1

FM-9 fait tourner les **firmwares de la FM-1** à la place de son propre synthé : leur écran s'affiche dans la vitre, les touches, potards et LED de la façade sont les leurs, et le clavier maître les joue.

- **Paquets matériels (.fwsc)** : le fichier que l'on installe dans une vraie FM-1 tourne dans un **émulateur de la puce de la FM-1** (JieLi AC791N, deux cœurs pi32v2), repris du projet libre [fm1-emu](https://github.com/joakimeriksson/fm1-emu) de Joakim Eriksson (MIT, dossier `third_party/fm1-emu`, pont C dans `fm1hw/`). C'est le firmware de l'appareil, y compris celui d'origine de M-VAVE (non fourni : à télécharger chez M-VAVE).
- **Versions web (.wasm)** : les émulateurs web publiés par beaucoup de projets, lancés par **wasm3** (MIT, dossier `wasm3/`). **Hortator** (DEADACTIVE, GPL-3.0) est fourni.
- **Catalogue** (clic droit > Firmware > Catalog) : 300 firmwares recensés (listes [aroum/fm1-custom-fw](https://github.com/aroum/fm1-custom-fw) et fm1-emu), 215 compatibles, chacun marqué compatible ou non, avec son type (HARDWARE, WEB). Installation d'un clic ou de tous d'un coup, aperçu de l'écran au survol du nom. La liste (`catalog/firmwares.json`) est mise à jour sans nouvelle version du plugin (Refresh).
- **Install from GitHub...** et **Install from file** (.fwsc ou .wasm) ; les sauvegardes de chaque firmware sont gardées dans `Nine Hands DSP/FM-9/Firmwares`.

## Installation

Les boutons ci-dessus téléchargent toujours la dernière version.

- **Windows** : décompresser et copier `FM-9.vst3` dans `C:\Program Files\Common Files\VST3\`.
- **macOS** : décompresser et copier `FM-9.vst3` dans `~/Library/Audio/Plug-Ins/VST3/`.

Dans Reaper, FM-9 apparaît comme instrument : **VSTi: FM-9 (NINE HANDS | DSP)**.

## Compilation

JUCE 8.0.15 + CMake : `cmake -B build && cmake --build build --config Release`. Le visuel est généré par `tools/make_art.py` (façade 3000 x 1800 et potards en calques), les sons d'usine par `tools/gen_presets.py`. `tools/render` compile le plugin sous Linux pour les tests audio et les captures.

Anti-gel v2 : rendu logiciel sous Windows, caches reconstruits par le timer, chien de garde, aucun appel à l'hôte depuis le thread audio.

## Licence

FM-9 est distribué sous **GPL-3.0** (voir `LICENSE`), pour pouvoir accueillir les firmwares libres de la FM-1. Le cœur FM msfa reste sous Apache 2.0 (compatible, voir `msfa/NOTICE.md`) ; wasm3 sous licence MIT (`wasm3/LICENSE`) ; l'émulateur de la puce fm1-emu sous licence MIT (`third_party/fm1-emu/LICENSE`) ; Hortator (fourni) sous GPL-3.0 (`assets/firmware-licenses/`, source : https://github.com/DeadActive/hortator).

## Historique

- **1.5.4** : catalogue : bouton « Install all updates » qui installe d'un coup toutes les mises à jour disponibles.
- **1.5.3** : le menu clic droit montre le firmware chargé (et son horloge) ; lumière des touches du haut à la taille de leur rainure ; émulateur fm1-emu mis à jour (instructions push/pop corrigées, ressources des paquets en flash : Melodee 1.6.1 avec ses sons d'usine, styles de Polly 0.6.4 ; minuteries exactes à toute horloge, interruptions USB, LED sans scintillement).
- **1.5.2** : macOS : la façade s'affiche de nouveau en entier (elle était tassée aux trois quarts de la fenêtre, avec des rayures dans le dernier quart).
- **1.5.1** : plus de son haché (« bitcrusher ») avec les presets gourmands des firmwares (ex. SHRUB 094 ANGRY ORGAN) : l'horloge de la puce change en marche, sans redémarrer le firmware (il garde son preset), l'horloge Auto suit le jeu en quelques secondes et part plus bas (1,5 x le minimum mesuré, SHRUB à 80 MHz), l'avance de l'émulation grandit seule en cas de trou.
- **1.4.4** : émulation deux fois plus rapide sur Windows et Mac Intel (SHRUB et les firmwares gourmands ne saturent plus), réglage de l'émulation des deux cœurs calibré pour chaque firmware, fermeture de FM-9 instantanée même pendant un téléchargement.
- **1.4.3** : firmwares très gourmands (ex. SHRUB) : l'horloge Auto mesurée s'applique dès la fin du calibrage, et si l'ordinateur ne suit pas FM-9 descend directement à l'horloge tenable (jusqu'à 60 MHz) ; horloges manuelles 60 et 80 MHz.
- **1.4.2** : clavier maître et firmwares qui n'écoutent pas les notes MIDI (76 firmwares du catalogue, ex. Veffbox, Kawa, TRIBE, Vector37, B1) : en **Auto**, chaque note appuie sur la touche correspondante de la FM-1, comme sur l'appareil ; nouveau sous-menu Firmware > Master keyboard plays (Auto, FM-1 keys, MIDI notes).
- **1.4.1** : moins de craquements avec les firmwares matériels : horloge **Auto** mesurée pour chaque firmware (catalogue calibré chaque nuit, sinon au premier chargement), surveillance en direct de l'émulation (vitesse, trous) et réglage automatique quand rien ne joue, priorité temps réel (Pro Audio sous Windows, groupe audio du DAW sous macOS) ; canal MIDI **Auto** (canaux détectés pour chaque firmware) ; horloges 720 et 960 MHz retirées.
- **1.4.0** : menus du tronc commun NINE HANDS | DSP (presets, MIDI, Plugin size, Glow), taille de fenêtre gardée par instance, fenêtre du DAW bloquée entre 60 et 150 %.
- **1.3.19** : catalogue : catégorie Updates (firmwares installés qui ont une nouvelle version), tri Sort par date de modification ou par nom (A → Z, Z → A, plus anciens d'abord), filtres et tri sous le titre, recherche à droite ; texte du menu Add... à la taille du sous-titre ; Baud Girl FM-1+VA installable.
- **1.3.18** : lumières des touches fidèles au firmware (luminosité réelle, éclairs courts des boîtes à rythmes et séquenceurs toujours visibles) ; les potards tournent à l'écran quand ils sont pilotés en MIDI Learn ; Chip clock 720 MHz (Mega heavy) et 960 MHz (Extreme) ; horloge et Emulation buffer enregistrables par défaut ; titre « FM-1 Firmware Catalog », en-tête du catalogue sans la liste des sources (nombre de firmwares, date et heure).
- **1.3.17** : installation depuis un lien GitHub (installeur web github.io, page du dépôt) : fiche du catalogue retrouvée, sinon dernière Release et fiche créée (nom, auteur, description, page) ; fiche aussi pour un fichier installé à la main ; image de l'écran du firmware prise à l'installation (écran noir si impossible).
- **1.3.16** : catalogue unique fusionnant aroum, fm1-emu et The Firmware Hub sans doublons, bouton Add... (installation manuelle, listes de firmwares ajoutées) ; installation depuis thefirmwarehub.com (lien d'une page, lien de jeu ou nom du firmware) ; catalogue dans sa propre fenêtre agrandie (1360 x 840), filtres All / Compatible / Installed / Favorites / New, étoile des favoris et NEW (nouveautés de thefirmwarehub.com, 37 firmwares ajoutés), mise à jour chaque nuit ; MIDI Learn des 12 boutons de la façade (CC, touche, Start/Stop, MMC) ; les touches de FM-9 suivent l'octave du clavier maître ; firmwares plus forts (MASTER du firmware à fond) et limiteur de sortie (+6 dB sur le synthé, crête sous -0,5 dBFS).
- **1.3.15** : catalogue sur fond noir opaque, bouton Load sur chaque fiche ; le menu Firmware ne liste plus les firmwares (ils se lancent et se suppriment depuis le catalogue).
- **1.3.14** : catalogue : filtre Compatible only sans cadre.
- **1.3.13** : catalogue en galerie (écran, nom, description ; flèche de téléchargement, coche verte pour lancer, corbeille), mises à jour signalées en orange (bandeau UPDATE), recherche et filtre Compatible only ; 47 firmwares jusqu'ici incompatibles ajoutés (fichiers publiés trouvés, versions compilées depuis les sources, FM2000 et RIFT pris en charge) : 262 firmwares compatibles ; skin au démarrage et suppression des skins perso ; boutons du catalogue plus compacts.
- **1.3.12** : catalogue : plus de blocage à 100 % (une version web qui ne démarre pas est abandonnée au bout de 20 s, le paquet matériel reste installé) ; Close annule l'installation en cours et ferme la fenêtre.
- **1.3.11** : menu Firmware > MIDI channel sent to firmware : tout le clavier maître sur le canal choisi (Melodee et les firmwares à une piste par canal).
- **1.3.10** : poubelle Delete dans le catalogue avec confirmation au style de FM-9 ; en mode firmware, les touches des notes du clavier maître s'éclairent, ainsi que les touches, boutons et OCT tenus à la souris.
- **1.3.9** : suppression complète d'un firmware (menu Firmware > Delete firmware ou clic droit dans le catalogue) ; bouton Update quand le catalogue a une version plus récente ; ChoralRoot FM-1 passe en 0.33 (notes MIDI du clavier maître sur le canal 1).
- **1.3.8** : firmwares matériels sans craquements dans Reaper (la puce n'avance plus seule pendant les rafales du calcul anticipé ; marge d'émulation automatique, re-annoncée au DAW) ; Golana installé dans sa version native (page « Try it in your browser »), bien plus légère.
- **1.3.7** : skin d'usine NINE HANDS | DSP ; KNOB1-4 actifs sur l'écran d'accueil (Cutoff, Resonance, Reverb, Delay), utile avec le MIDI Learn.
- **1.3.6** : catalogue des firmwares en plus gros caractères ; firmwares matériels sans crépitements : horloge de la puce émulée réglable (240 / 360 / 480 MHz, 360 par défaut), marge d'émulation réglable, calcul de la puce en priorité haute, retombée douce au lieu d'un clic si l'émulation prend du retard.
- **1.3.5** : point indicateur remis sur les potards ; MIDI Learn de OCT- / OCT+ (bouton ou pad du clavier), clic droit sur le nom d'un potard = son menu de MIDI Learn.
- **1.3.4** : OCT- / OCT+ et transposition appliqués au clavier maître ; MIDI Learn sur tous les potards (SELECT, PRESETS, ALGORITHM, KNOB1-4 sur toutes les pages) ; configurations MIDI enregistrables (Save / Load MIDI map, configuration par défaut) ; écran interactif à la souris (liste et défilement des presets, réglages en glissant ou à la molette, double-clic = défaut).
- **1.3.3** : potards sans point indicateur.
- **1.3.2** : plaques grises sans biseau, logement noir autour de chaque touche et bouton, ombres portées identiques pour tous les éléments, occlusion autour de l'écran ; réglage Lights (couleur) et curseur Glow (0 à 100 %) des lumières des touches et des boutons, halo qui suit la forme de la LED et des lettres ; logo FM-9 centré entre KNOB3 et KNOB4.
- **1.3.1** : nouveau design de la façade d'après le mockup FM-9 (biseaux plats, ombres portées et occlusion, lumière à 45° en haut à gauche), nouveaux potards (centre fixe, couronne crantée qui tourne, point indicateur), logos FM-9 et NINE HANDS | DSP repositionnés.
- **1.3.0** : firmwares matériels de la FM-1 (.fwsc) dans un émulateur de la puce (fm1-emu), y compris le firmware d'origine ; catalogue de 300 firmwares (215 compatibles) avec aperçu de l'écran.
- **1.2.0** : skins (6 coloris de la FM-1), couleurs réglables à la volée et skins enregistrables ; profil Arturia KeyStep 37 ; export NKS (Komplete Kontrol / Maschine).
- **1.1.0** : hôte de firmwares de la FM-1 (WebAssembly) : installation depuis GitHub ou un fichier, Hortator fourni ; façade : touches noires, écran agrandi, touches OCT à la taille de l'original.
- **1.0.0** : première version.

---
NINE HANDS | DSP
