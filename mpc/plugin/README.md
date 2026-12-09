# SCH1T for the MPC

A three-tone virtual-analogue polysynth by **swtdr34mz**, the same engine as the SCH1T VST3.

## Installieren

1. Den Ordner `swtdr34mz - VST - SCH1T` in den Ordner `VST2 Plugins` auf einem Laufwerk der MPC kopieren
   (USB-Stick, SD-Karte oder interne SSD) - oder über den OpenMPC Plugin Manager.
2. Auf der MPC: *Preferences → Enhancements (Beta) → Enable Enhancements and External Plugin Support* einschalten
   (MPC OS 3.10.1 oder neuer), neu starten.
3. Eine Plugin-Spur anlegen, als Plugin **SCH1T** (Hersteller swtdr34mz) wählen.

## Seiten (Funktionstasten)

Ein zweiter Druck auf dieselbe Funktionstaste öffnet deren zweite Seite.

| Taste | Seite | 2× gedrückt |
|---|---|---|
| 1 | **TONE 1**: OSC (Pitch, Detune, PWM, PW, Pitch-Hüllkurve, Tone On, Wave, Variation), FILTER (Cutoff, Resonance, Key Follow, Env Depth, Mode, Slope) | **T1 ENV**: Filter-Hüllkurve, Amp (Level, ADSR, Pan), LFO (Rate, Fade, Pitch, Filter, Amp, Pan, Shape, Tempo Sync) |
| 2 | **TONE 2** | **T2 ENV** |
| 3 | **TONE 3** | **T3 ENV** |
| 4 | **COMMON**: Voice (Porta, Octave, Bend, Velocity, Mono, Legato, Portamento, LFO Key Trig), Sync/Ring, Patch (Level, Tempo, Voices, INIT) | **ARP**: Arpeggio, Circuit Mod, Low Boost |
| 5 | **FX**: Effects on, Dist-Block, Dist, Fuzz, Bit Crash | **MOD FX**: Block, Flanger, Phaser, Pitch Shifter |
| 6 | **DELAY**: Delay, Panning Delay, Reverb | **GATE**: Trance Gate (Pattern, Length, Swing, Depth, Attack, Release, Filter, Rate, Tones) |

Regler: ziehen oder mit dem Q-Link drehen; Doppeltipp öffnet das große Werte-Fenster (bei Auswahlen die Liste).
Tasten: antippen. Die Mod-LFOs (Mod-Hebel) stehen in der Parameterliste des Plugins. **VOICES**: 8 auf den 32-Bit-MPCs,
16 auf MPC XL / Live III ab Werk; 32 oder 64 nur, wenn die CPU-Anzeige viel Luft hat.

Unofficial and independent: SCH1T is its own instrument, not made, endorsed or supported by any synthesizer maker.
