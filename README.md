# SCH1T

**Bis Version 1.5 hieß SCH1T „GALA SH-1T“.** Beim Update die alte `GALA SH-1T.vst3` (Mac: auch `GALA SH-1T.component`, `GALA SH-1T.app`) löschen, sonst steht das Plugin zweimal in der Liste. Eigene Patches werden beim ersten Start von `Dokumente/GALA SH-1T` nach `Dokumente/SCH1T` übernommen; alte Projekte laden wie gewohnt.

A three-tone virtual analog synth in the spirit of the Roland **GAIA SH-01**, rebuilt as a modern **trance machine**:
a **VST3** for Windows and the Mac, an **AU** for the Mac and a **standalone app**. By **swtdr34mz**.

Unofficial: not made, endorsed or supported by Roland.

![SCH1T](docs/screenshot.png)

## Download

[Actions](https://github.com/swtdr34mz-afk/GALA_SH-1T/actions) → the newest green run → **Artifacts** at the bottom:
`SCH1T-Windows` or `SCH1T-macOS` (a GitHub sign-in is needed for artifacts). Releases have them too.

## Installieren (kurz auf Deutsch)

**Windows (Cubase):**
1. Zip entpacken.
2. Den Ordner `SCH1T.vst3` nach `C:\Program Files\Common Files\VST3\` kopieren.
3. Cubase starten (oder *Studio → VST-PlugIn-Manager → Aktualisieren*). SCH1T steht unter den Instrumenten,
   Hersteller swtdr34mz.
4. `SCH1T.exe` ist die Standalone-App. Audio- und MIDI-Gerät stellt man unter *Options* ein.

Windows SmartScreen kann beim ersten Start der App warnen (sie ist nicht signiert): *Weitere Informationen →
Trotzdem ausführen*.

**Mac (Ableton, Logic, ...):** Am besten die `.tar.gz` nehmen. `SCH1T.vst3` nach `~/Library/Audio/Plug-Ins/VST3/`,
`SCH1T.component` nach `~/Library/Audio/Plug-Ins/Components/`. Dann einmal im Terminal:
```
xattr -cr ~/Library/Audio/Plug-Ins/VST3/"SCH1T.vst3" ~/Library/Audio/Plug-Ins/Components/"SCH1T.component"
```
Die Plugins laufen auf Apple Silicon und Intel-Macs (eine Datei für beide).

**Linux (Bitwig, Reaper, Ardour, ...):** Die `.tar.gz` entpacken. `SCH1T.vst3` nach `~/.vst3/` kopieren, `SCH1T.lv2` nach `~/.lv2/`. Die App `SCH1T` startet auch ohne DAW. 64 Bit, gebaut auf Ubuntu 22.04.

## What it has (the GAIA's, from its owner's manual)

- **Three TONES** per voice, each a whole synth: **OSC** (SAW, SQUARE, PULSE/PWM, TRIANGLE, SINE, NOISE, SUPER SAW,
  three **VARIATIONS** each; PITCH ±24, DETUNE ±50, PW, PWM, a pitch envelope A / D / DEPTH), **FILTER** (LPF, HPF, BPF,
  PKG, BYPASS; −12 or −24 dB; CUTOFF, RESONANCE, KEY FOLLOW, ADSR with DEPTH), **AMP** (LEVEL, ADSR, PAN), an **LFO**
  (triangle, sine, saw, square, S&H, random; TEMPO SYNC, FADE TIME, pitch / filter / amp / pan depth) and the
  **MODULATION LFO** (the mod lever's).
- **SYNC** and **RING**: tone 2's oscillator onto tone 1's (here in every voice, not only in mono).
- **64 voices** (or 8, 16, 32), **MONO** (with LEGATO), **PORTAMENTO**, the patch's octave, bend ranges up and down,
  **KEY HOLD**, velocity sensitivity for the filter envelope and the level, **REAL / FIX** velocity, transpose.
- **EFFECTS**: DIST / FUZZ / BIT CRASH, FLANGER / PHASER / PITCH SHIFTER, DELAY / PANNING DELAY (tempo sync), REVERB
  (room, plate, hall), LOW BOOST, each with its own parameters (the GAIA's CONTROL 1/2/3 and LEVEL).
- **ARPEGGIO**: 64 variations, A1 to H8 (up, down, up and down, random, chords, trance pedal and bounce, bass, as played).
- **AIR PAD**: the mouse over the pad is the hand (or automate *Air Pad*): PITCH, VOLUME or ASSIGN to 33 targets, with
  polarity.
- **PHRASE RECORDER**: eight phrases of up to eight bars; notes, the bender and the knobs, recorded after a bar's
  count-in with a metronome, looped (overdub, rehearse with REC, erase while held), played back. Saved with the project.
- **64 factory patches** in eight banks (leads, super saws, pads, basses, plucks and arps, trance gate, keys and bells,
  FX and retro); WRITE keeps your own (Documents/SCH1T/Patches).

## What GALA adds

- **No SHIFT**: everything the GAIA hides under SHIFT has its own control (pan, velocity, LFO key trigger, the mod
  LFO, the effects' second and third controls, bend ranges, portamento time, ...).
- **TRANCE GATE**: a step gate of up to 32 steps on the tones you choose (1, 2, 3): each step's level, ties, rate
  (1/4 to 1/32, triplets), swing, attack, release, depth, and a filter amount that opens the cutoff with the gate.
  Its own **pattern menu** of 40 modern trance gate sequences; or draw your own.
- **CIRCUIT MOD**: the voices as an old machine's. Each voice has its own parts (a little sharp or flat, its filter a
  touch brighter or darker, its envelopes a little slower), drifts on its own, the highs tired, hiss and mains hum
  with the sound. AGE, DRIFT, NOISE. (Its button flickers.)
- **HOST SYNC**: the gate, the arpeggio, synced LFOs and delays follow the DAW's tempo and position.

Tips: SELECT with **Shift** picks several tones at once (the knobs then edit all of them). In the gate: drag to draw
levels, Alt-click for a tie, Shift-click for a rest. Double-click a knob: its default. **Right-click** a knob, fader,

- **Tooltips:** hold the mouse over a control: its name and one line on what it does. The **?** opens the manual and switches the tooltips off and on (for all swtdr34mz plugins).
button or LED choice: the DAW's own menu for that parameter (MIDI Learn, automation); a right-click never changes a value.

**Section zoom:** click a section's name (MOD LFO or PERFORM) and that section fills the window, sharp and fully playable. The X, ESC, a click beside it or on its name again brings the whole panel back.

## Phone remote

**PHONE** (under SH-1T, top left): switch it on and scan the QR code with your phone (same Wi-Fi). The phone gets the three tones (on, cutoff, resonance, env depth, level, ADSR), the TRANCE GATE, the effects, ARP / MONO / PORTAMENTO, PANIC and the patches (< >).
Nothing to install; *New link* makes old codes stop working. Windows may ask once about network access: allow it for
private networks.
**EDIT** on the phone makes it your own page: hide controls, add any other control of the plugin, move and rename them, pick knob / fader / list and make your own tabs (saved on this computer; **DEFAULT** brings the original back).

## Building

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
JUCE 8 comes from GitHub. The engine's tests: `cmake -S tests -B build-tests && cmake --build build-tests && build-tests/engine_tests`.

## Licence

MPL-2.0 (LICENSE). Fonts: Fira Sans and Anonymous Pro, SIL Open Font License (fonts/).
