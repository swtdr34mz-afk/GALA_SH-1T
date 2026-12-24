# HANDOFF - SCH1T

## Facelift (12.12.2026, Branch `facelift`, PR mit Label hold)
- Entschieden: Leuchtfarbe Cyan wie F1VE (alles, was leuchtet), Klaviatur raus (H 1010 -> 900, unten CONTROLLER +
  OUTPUT), Sektionsrahmen dezent grau wie das Original.
- Schritt 1 fertig: Palette (Look.h col::glow), schwarzes Gehaeuse, matter Pulverlack mit Lampenschein links, Tasten
  mit Licht von innen (Look.cpp drawButton nach F1VE), Display hinter Rauchglas (Lcd::glass), alte Schlieren raus.
  Bild: docs/facelift-step1.png. Render: cmake -DGALA_SNAPSHOT=ON, GALA_NOCLICK=1 GalaShot out.png 1
- Panel glatt wie das Original (12.12. mittags, swtdr34mz' Wunsch): keine Koernung, satiniertes schwarzes Kunststoff,
  Sektionen innen dunkles Blaugrau. Offen: Original hat farbige Rahmen (LFO blau, OSC orange) und weisses Gehaeuse.
- 12.12. Mittag: Hauptflaeche tief schwarz, Module grau-blau; Display als Punktmatrix-LCD (src/ui/DotFont.h, aus
  tools/dotfont.py erzeugt); Tasten eckig (Radius 1.8, Fase). Gehaeuse/Rahmen-Farbe weiter offen.
- 12.12. Mittag: untere Reihe CONTROLLER (Bender/Mod links) | LOW SPLIT (C_SPLIT/_PT/_OCT, Bass auf V[BASS]=MAXV-1)
  | PUMP (C_PUMP/_DEPTH/_RATE/_SHAPE im Ausgang) | OUTPUT; H = 914. Tests in tests/engine_tests.cpp.
  Offen: Manual-/Tooltip-Zeilen fuer LOW SPLIT und PUMP.
- Naechste Schritte (nach swtdr34mz' Feedback): Regler/Fader nach GAIA-Fotos mit eigener Abnutzung je Regler, Logo als
  abgenutzter Aufkleber, Layout luftiger (Spalten fluchten), danach Section-Zoom-Bilder pruefen; dann FIKH-ST.

## MPC-Version (9.12.2026)
- mpc/ wie bei DR34MLESS/ARIA: Wrapper `mpc/plugin/src/Sch1tMpc.cpp` (Parameter-IDs wie im VST3: t1_..., Werte im
  GAIA-Bereich als intParam/choiceParam), Seiten `mpc/skin/render_skin.cpp` (nur Look.cpp + Params/Presets, nur neu
  rendern, wenn sich Seiten ändern), `make_skin.py` -> `mpc/plugin/skins/`, Host-Test `mpc/test/`.
- Lokal: Host-Test 16/16, SDK-Validator --strict 0 Fehler. Auf echter MPC noch nicht getestet.
- Nach dem Release: Homepage-Karte (MPC-Sektion) und Open-MPC-Katalog-PR (mpc/catalog/sch1t.json).

## Stand 22.12.2026 (Rundgang nach Discord-Meldung "Distortions klingen gleich")
- PR #65 dist-types: DIST/FUZZ je 6 eigene Schaltungen mit Namen, pegelgleich (±0,7 dB gemessen).
- PR #66 fx-check (auf #65): Effekte schlafen in Stille (1,3 % -> 0,1 % CPU), DIST/FUZZ bei Default nur +2..3 dB statt +12 dB,
  LOW BOOST ohne exp/pow pro Sample, Manual: CONTROLLER/LOW SPLIT/PUMP. Andere Effekte gemessen: ok.
- PR #67 signature (auf #66, hold): Factory = INIT + SIG Supersaw Poly / Glass Pad / Drive Bass; alte 64 als legacy(),
  bestehende Spieler bekommen sie einmal nach Patches/Legacy; Welcome-Karte. Wartet auf swtdr34mz' Hoeren (Demo-MP3 geschickt).
- PR #68 facelift-2 (auf #67, hold + test): Sektionsfarben wie Original (sec:: in Look.h), Logo als Vinyl-Aufkleber,
  Abnutzung je Regler/Fader, LED-Glow innerhalb der Komponente. Wartet auf swtdr34mz' "raus".
- Homepage-PRs #270/#271: Manual-Zeilen (Dist-Namen, INIT/SIGNATURE).
- 22.12. 09:35: #65 released als 2.0; #66/#67 wurden geschlossen (Basis-Branch weg), alles steckt in #68 -> main,
  von swtdr34mz freigegeben ("raus"), Auto-Merge nach gruenem Build inkl. Mac, Release wird 2.1.
- Offen/Idee: Layout LFO/OSC luftiger (nicht gemacht), Gehaeusefarbe, MPC behaelt die alten 64.
