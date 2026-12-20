# FM-9 - historique des modifications

## 1.5.7 (20 déc. 2026)
- Nom de fabricant « Nine Hands DSP » au lieu de « NINE HANDS | DSP » : REAPER range désormais le plugin dans le dossier « Nine Hands DSP » (il coupait l'ancien nom au « | » et affichait « NINE HANDS »). Les projets existants retrouvent le plugin normalement.

## 1.5.6 (19 déc. 2026)
- Firmwares de la FM-1 : emulateur fm1-emu mis a jour (version du 19 dec. 2026). Son plus fidele a l'appareil sur plusieurs firmwares : instructions repetees (rep) comme sur la puce (firmware officiel M-VAVE V15, DX747, Clatter, Bubba), retenue des decalages par paires (lecteurs SID), nombres flottants (NaN, conversions, fmin / fmax) comme la FM-1, sauts conditionnels a tout decalage, second coeur demarre en reset, periode de TIMER4 relue, et le second coeur qui interroge TIMER4 ne fait plus avancer l'horloge (le build double coeur de Frodhes demarre seul).
- Firmwares : emulation plus rapide (le JIT x86-64 garde les registres de la puce dans ceux du PC, saut des boucles d'attente avec les deux coeurs en marche) : moins de risques de trous de son avec les firmwares gourmands.
- Firmwares : conversion du son 44,1 kHz vers la frequence du DAW par un filtre sinc fenetre (64 points) au lieu d'une interpolation cubique : aigus intacts jusqu'a 20 kHz (avant : -1,7 dB a 15 kHz, -3,7 dB a 19 kHz a 48 kHz) et plus de sifflements de repliement (avant : -26 dB a 10 kHz, -10 dB a 17 kHz ; maintenant sous -85 dB). A 44,1 kHz, le son passe tel quel.
- Firmwares materiels (.fwsc) : chaque note MIDI arrive au firmware a sa place exacte dans le bloc du DAW (avant : toutes les notes d'un bloc au meme instant), accords et arpeges joues par Reaper plus precis.

## 1.5.5 (30 nov. 2026)
- Clic droit dans les champs de texte : meme menu que les autres clics droits du plugin, meme taille de fenetre et de police (avant : menu JUCE agrandi par le zoom de l'interface ou sans le design du plugin).
- Taille de la fenetre : a chaque ouverture d'un projet, d'une chaine ou d'un preset, la fenetre s'ouvre a la taille par defaut choisie (clic droit > Plugin size > Default size). Une taille choisie pour une seule fenetre reste valable jusqu'a la fermeture de REAPER.

