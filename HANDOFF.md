# HANDOFF - SCH1T

## MPC-Version (9.12.2026)
- mpc/ wie bei DR34MLESS/ARIA: Wrapper `mpc/plugin/src/Sch1tMpc.cpp` (Parameter-IDs wie im VST3: t1_..., Werte im
  GAIA-Bereich als intParam/choiceParam), Seiten `mpc/skin/render_skin.cpp` (nur Look.cpp + Params/Presets, nur neu
  rendern, wenn sich Seiten ändern), `make_skin.py` -> `mpc/plugin/skins/`, Host-Test `mpc/test/`.
- Lokal: Host-Test 16/16, SDK-Validator --strict 0 Fehler. Auf echter MPC noch nicht getestet.
- Nach dem Release: Homepage-Karte (MPC-Sektion) und Open-MPC-Katalog-PR (mpc/catalog/sch1t.json).
