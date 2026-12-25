# FM-9 - historique des modifications

## 1.6.1 (25 déc. 2026)
- Une taille de fenêtre changée à la main (menu Plugin Size ou coin tiré à la souris) vaut tant que la session est ouverte, même si la fenêtre est fermée puis rouverte. Elle n'est plus enregistrée : à la réouverture du projet, la fenêtre est à la taille par défaut.

## 1.6.0 (25 déc. 2026)
- La fenêtre s'ouvre tout de suite à la bonne taille : la taille par défaut choisie, jamais une autre avant.
- Une taille changée dans une fenêtre (menu Plugin Size ou coin tiré à la souris) est gardée, à la taille exacte, et enregistrée avec le projet.
- Default Size : une taille par défaut pour ce plugin (This Plugin) ou pour tous les plugins NINE HANDS | DSP (All My Plugins). Le dernier choix gagne : il s'applique à toutes les fenêtres, dans tous les projets.
- Un preset rappelé ou une annulation ne change jamais la taille d'une fenêtre.

## 1.5.9 (25 déc. 2026)
- Valeurs des réglages dans le DAW : temps de l'enveloppe en ms ou s, coupure du filtre en Hz, gate et swing comme sur l'écran, le reste en %. Elles s'affichaient en chiffres bruts à sept décimales.
- Une valeur tapée dans le DAW est comprise telle qu'elle est affichée.
- Noms des réglages d'effets dans le DAW avec une majuscule à chaque mot (« Filter Cutoff », « Distortion Level »).

## 1.5.8 (25 déc. 2026)
- La liste des presets s'ouvre centrée sur le titre de l'écran.
- Taille par défaut de la fenêtre : elle est gardée dans tous les cas (projet rouvert, chaîne ou preset rappelé), et les fenêtres déjà ouvertes la suivent.
- Potards toujours nets en rotation (plus de flou).
- Menus communs avec une majuscule à chaque mot.

## 1.5.7 (20 déc. 2026)
- Nom de fabricant « Nine Hands DSP » au lieu de « NINE HANDS | DSP » : REAPER range désormais le plugin dans le dossier « Nine Hands DSP » (il coupait l'ancien nom au « | » et affichait « NINE HANDS »). Les projets existants retrouvent le plugin normalement.

## 1.5.6 (19 déc. 2026)
- Firmwares de la FM-1 : son plus fidèle à l'appareil sur plusieurs firmwares.
- Firmwares : emulation plus rapide (le JIT x86-64 garde les registres de la puce dans ceux du PC, saut des boucles d'attente avec les deux coeurs en marche) : moins de risques de trous de son avec les firmwares gourmands.
- Firmwares : conversion du son 44,1 kHz vers la frequence du DAW par un filtre sinc fenetre (64 points) au lieu d'une interpolation cubique : aigus intacts jusqu'a 20 kHz (avant : -1,7 dB a 15 kHz, -3,7 dB a 19 kHz a 48 kHz) et plus de sifflements de repliement (avant : -26 dB a 10 kHz, -10 dB a 17 kHz ; maintenant sous -85 dB). A 44,1 kHz, le son passe tel quel.
- Firmwares materiels (.fwsc) : chaque note MIDI arrive au firmware a sa place exacte dans le bloc du DAW (avant : toutes les notes d'un bloc au meme instant), accords et arpeges joues par Reaper plus precis.

## 1.5.5 (30 nov. 2026)
- Clic droit dans les champs de texte : meme menu que les autres clics droits du plugin, meme taille de fenetre et de police (avant : menu JUCE agrandi par le zoom de l'interface ou sans le design du plugin).
- Taille de la fenetre : a chaque ouverture d'un projet, d'une chaine ou d'un preset, la fenetre s'ouvre a la taille par defaut choisie (clic droit > Plugin size > Default size). Une taille choisie pour une seule fenetre reste valable jusqu'a la fermeture de REAPER.

