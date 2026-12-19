fm1-emu (Joakim Eriksson, MIT) : emulateur du SoC JieLi AC791N de la FM-1.
Source : https://github.com/joakimeriksson/fm1-emu
Commit : 95752c9 (2026-12-19), fusionne avec les modifications de FM-9 (horloge reglable par tics, tranches de deux coeurs)
Crates reprises : fm1-isa et fm1-core sans modification (seuls les champs *.workspace des Cargo.toml sont ecrits en clair) ; fm1-soc avec les ajouts de FM-9 (Periph::tpi / set_tpi, Soc::slice / c1_chunk), marques « FM-9 » dans le code.
