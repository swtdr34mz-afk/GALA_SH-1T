# GALA_SH-1T – changes

The newest first. Pull requests put their notes under "## Unreleased", each point on one line (the notes go into the
Discord post as they are; `[minor]` / `[major]` on a line for a bigger version step, `<!-- no-announce -->` for no
post), and leave VERSION alone. After the merge into main the release is made by itself (auto-release.yml): it
raises the version, renames "## Unreleased" to it, builds the downloads into the release, and the website and the
Discord post follow.

## Unreleased

## 2.7
- The filter envelope now opens the filter all the way: with CUTOFF closed and the envelope amount at its end it used to stop short of the top. The lower half of the amount knob is as before, the upper half reaches further. Your projects and presets sound as they did. <!-- no-announce -->

## 2.6
- MPE: the slide (CC 74) no longer shuts the filter on controllers that start it at 0 (like the Osmose). New MPE SLIDE menu: UP ONLY (new default), AROUND KNOB (the old way, kept by older projects) or OFF, plus its depth. <!-- no-announce -->

## 2.5
- Turning a knob or automating it is smooth now: levels, effects and modulation amounts no longer move in small steps <!-- no-announce -->

## 2.4
- Windows: the open window needs less CPU while knobs move, by automation or MIDI. It looks the same as before. <!-- no-announce -->
- While you drag the window's corner the panel is only stretched, and drawn sharp again the moment you stop. <!-- no-announce -->

## 2.3
- Fix: turning a knob or a fader writes one clean automation move, from the press to the release (it was many small ones); the D-Beam too. <!-- no-announce -->

## 2.2
- MIDI Learn keeps the channel: the same CC on two channels can drive two controls (CH1 CC45 and CH2 CC45); CCs learned before still answer on every channel <!-- no-announce -->
- Fix: a knob turned with the mouse wheel just before the window closes no longer loses its automation in the DAW <!-- no-announce -->

## 2.1
- Look: the sections' frames printed in their colours as on the original (LFO blue, OSC/FILTER/AMP orange, EFFECTS red, TRANCE GATE cyan ...), the name as a worn vinyl sticker, every knob and fader cap worn its own way (thumb polish, grime in the ribs)
- LED glow no longer cut off at its edges (no small boxes round the lit LEDs)
- New factory: the INIT PATCH and three SIGNATURE sounds to learn from (Supersaw Poly, Glass Pad, Drive Bass) - an instrument to learn, not a preset dispenser. Had SCH1T before? The 64 old patches stay with you as your own, in Patches/Legacy
- A one-time welcome card for new players: start from INIT, learn from the three SIGNATUREs, share your sounds on Discord
- BANK and NUMBER now reach your own patches too (after the factory four)
- DIST and FUZZ at the default LEVEL now a little louder than dry instead of about 10 dB (switching them on no longer jumps)
- Effects sleep when nothing plays and their tails have died away: no CPU in silence
- Built-in manual: LOW SPLIT, PUMP and the bender/lever are in it now

## 2.0
- DIST and FUZZ: the six types of each are now six different circuits with names (Overdrive, Blues, Crunch, Hi-Gain, Metal, Lo-Fi Radio; Vintage, Muff, Octave, Gated, Tone Bender, Bass Fuzz), each with its own voicing, gain range, clipper and cabinet, so they no longer sound alike; cleaner at high drive (less aliasing)

## 1.11
- Fix: knobs and the mouse wheel send the DAW one clean automation move each (no stuck touch, no jagged curve); trackpad scrolling no longer races; the phone remote keeps the order of quick moves. <!-- no-announce -->

## 1.10
- Fix: the window opens again at once - the drawn panel stays ready while the plugin is loaded instead of being drawn anew every time <!-- no-announce -->

## 1.9
- Windows: no longer needs the Visual C++ runtime installed – fixes the plugin not showing up in some DAWs (e.g. Ableton Live on Windows 10). <!-- no-announce -->

## 1.8.10
- Sound: VCM key follow - each voice card now also has its own slight tuning scale, spot on at middle C and a few cents sharp or flat towards the ends of the keyboard, like the expo converters of real voice cards. <!-- no-announce -->

## 1.8.9
- Look: the Ko-fi cup has a rim now. <!-- no-announce -->

## 1.8.8
- New: a small Ko-fi button beside the ? (and "Support me on Ko-fi" in its menu). <!-- no-announce -->
- New: the Mac app has its own icon. <!-- no-announce -->
- Fix: built with JUCE 8.0.15 (window under Wine). <!-- no-announce -->

## 1.8.7
- Fix: a fast swipe on the phone remote could crash the DAW; a wrong key from one device no longer locks out your phone. <!-- no-announce -->
- Fix: program changes no longer click for a moment; MPE no longer switches itself on after a stuck note; MIDI Learn now writes clean automation; a project keeps its program by name. <!-- no-announce -->
- Fix: switching FX TYPE no longer causes dropouts at small buffers. <!-- no-announce -->

## 1.8.6
- Fix: presets you moved or deleted (e.g. the Legacy folder) no longer come back on the next start or update. <!-- no-announce -->

## 1.8.5
- MIDI Learn in the plugin itself: right click on a control, "MIDI Learn", move a knob on your controller - works in every DAW (Ableton too) and the Standalone; "Forget MIDI" removes it; saved with the project <!-- no-announce -->

## 1.8.4
- HiDPI screens (Cubase on Windows at 150 % or 200 %): the window fits the screen, resize corner included <!-- no-announce -->

## 1.8.3
- Fixed: old hover-tip texts could stay on screen over the panel after the tip faded out (Windows, e.g. Studio One) until the window was resized. <!-- no-announce -->

## 1.8.2
- MPC: the touch pages fill the screen - larger knobs and keys, spread over the whole page, easier to hit on the smaller MPC screens

## 1.8.1
- MPE now switches itself on as soon as an MPE controller plays (or sends its MPE message) - no setting needed. The MPE switch still forces it on. <!-- no-announce -->

## 1.8.0
- The first window opens at most at 100 % and about 70 % of the screen
- LOW SPLIT: one bass voice with the same sound under the split point (C3 by default), with its own octave
- PUMP: the sound ducks in time like a sidechained kick, with depth, rate (1/2, 1/4, 1/8) and shape
- Facelift, step 1: one light for everything that glows (cyan, lit from inside the keys), quiet grey frames, a deep black panel (smooth, no grain) with the lamp's soft sheen and dark blue-grey section insets, square-cut keys, the display as a dot-matrix character LCD, the display behind smoked glass; the keyboard is gone (play from a controller or the DAW), bender, mod lever and output sit in a slim bottom row

## 1.7.6
- Your own files (presets, settings) now live together in one main folder, Documents/swtdr34mz/<plugin>, instead of a folder per plugin directly in Documents. An existing folder moves in by itself on the first start. <!-- no-announce -->

## 1.7.5
- New: the manual is now inside the plugin. "?" → Manual opens it right on the panel, no internet needed (Esc or X closes it). The online manual with pictures is still one click away. <!-- no-announce -->

## 1.7.4
- Your own presets come back: sounds saved in another place (an older name of the plugin's folder, or Documents/AppData when one of them was blocked on a start) are gathered once into your presets, folders included; nothing is overwritten or deleted <!-- no-announce -->

## 1.7.3
- Mac: the standalone app no longer crashes when you press "Bluetooth MIDI" in the Audio/MIDI settings - macOS now asks once for Bluetooth access and Bluetooth MIDI devices work <!-- no-announce -->

## 1.7.2
- Your own presets can live in folders now: every subfolder of your preset folder (Bass, Pluck, Pads ...) shows up as its own category in the preset menu <!-- no-announce -->

## 1.7.1
- New: VCM (the program menu): every voice gets its own small, fixed character - a few cents off, a filter a little brighter or darker, a touch louder or quieter - like a real instrument built from voice cards. OFF by default, so existing sounds stay as they are
- New: CLAP version in every download (Windows: put the .clap into C:\Program Files\Common Files\CLAP, Linux: ~/.clap; the Mac installer does it for you)
<!-- no-announce -->

## 1.7.0
- New: SCH1T for the MPC - the same engine on 12 touch pages (each tone's OSC, FILTER, envelopes and LFO, common, arpeggio and circuit mod, all effects, the trance gate), the 64 factory patches as MPC programs, the Q-Links on every page, 8 to 64 voices

## 1.6.12
- MPE: switch it on in the patch menu - each note its own pitch bend (48 semitones), pressure and slide (CC 74); saved with the project

## 1.6.11
<!-- no-announce -->
- Mac installer: the VST3 now goes into /Library/Audio/Plug-Ins/VST3/SWTDR34MZ (same as P0RT4L); an older copy right in VST3 is removed, so the DAW does not list it twice.

## 1.6.10
- Tests: the click test also moves the drives and the distortion. <!-- no-announce -->

## 1.6.9
- Tests: a click test (wave, each effect block in and out, a cutoff jump while a chord sounds) and a NaN test with every parameter at random run on every build. <!-- no-announce -->

## 1.6.8
- Type a value: Cmd-click (Ctrl-click on Windows/Linux) a knob or fader, type the number (units as shown: k, Hz, ms, s ...) or a switch's setting, Enter. Esc or a click elsewhere closes the box.

## 1.6.7
- Fix: a note-on that simply comes twice (with one note-off) no longer leaves the note hanging. <!-- no-announce -->

## 1.6.6
- Fix: chord changes written in the DAW keep every note - a note shared by both chords (its new start arriving before the old end) no longer drops out of the arpeggio or gets cut.

## 1.6.5
- Tests: the amp envelope's longest release is checked on every build. <!-- no-announce -->

## 1.6.4
- Fix: Phone remote times out on some Windows PCs. The QR code could carry the address of Windows' Mobile Hotspot instead of your Wi-Fi. The plugin now picks the Wi-Fi first, and a new Network button in the PHONE panel switches to the next address if your PC has several. (Thanks Mywpmusic for the report!)
- Fix: Fast swipes on the phone remote no longer make a knob jump back and forth on a busy Wi-Fi.

## 1.6.3
- Fix: no more hanging notes when you change the patch while holding keys (e.g. from a poly patch to a mono one, or to a patch with the arpeggio on). Letting go of the keys now always ends the notes. (Thanks Phillix for the report!)

## 1.6.2
- Fix: the window opens at the size you left it at again. The screen check from the last update shrank it too eagerly; now it only steps in when the window really would not fit on your screen. (Thanks Mywpmusic for the report!)

## 1.6.1
- Fix: the window no longer opens larger than your screen. A fresh install (or a size kept from a bigger screen) now opens at most about 86 % of the screen wide and 78 % high, so the title bar and the resize corner stay in reach - e.g. in Cubase. (Thanks jptoojptoo for the report!)

## 1.6.0
<!-- no-announce -->
- GALA SH-1T is now called SCH1T. Same synth, same sounds - your projects and patches load as before. When you update, delete the old GALA SH-1T plugin file, otherwise it shows up twice.

## 1.5.0
<!-- no-announce -->
- New look: own section colours (champagne, violet, rose), straight title tabs; the hand pad is now called AIR PAD.

## 1.4.3
<!-- no-announce -->
- Some presets have new names (same sounds): Glitzer Trance Lead, Galaxie Strings.

## 1.4.2
- Larger print on the panel: the knob, fader and button legends are about a third bigger, easier to read, also on a 1080p screen.

## 1.4.1
<!-- no-announce -->
Fix: the phone remote connects at once - a phone browser's spare connections no longer hold it up, so no more scanning the QR code twice. The PHONE panel now says that Windows and the phone each ask once about network access.

## 1.4.0
New: TOOLTIPS. Hold the mouse over any knob, fader or button: its name and one line on what it does (the same words as in the new manual). New: the ? button: it opens the manual, and switches the tooltips off and on again (for all swtdr34mz plugins at once).

## 1.3.0
New: PHONE REMOTE. Click PHONE under SH-1T, switch it on and scan the QR code with your phone (same Wi-Fi). The phone gets the three tones, the Trance Gate, the effects, Arp / Mono / Portamento, PANIC and the patches - nothing to install. Windows may ask once about network access: allow it for private networks.
New: your own phone page: tap EDIT on the phone to choose what is on it - hide controls, add any other control of the plugin, move and rename them, pick knob, fader or list and make your own tabs. Saved on this computer; DEFAULT brings the original page back.

## 1.2.1
<!-- no-announce -->
New: a Mac installer (.pkg). Double-click it and the VST3, the AU and the standalone app go into the right folders - no copying and no Terminal (xattr) step any more. The first time, macOS asks once: System Settings -> Privacy & Security -> Open Anyway. Under Customize you can leave parts out.
Based on the installer Adrian Dantas (github.com/adriandantas) built for HYDRATE - thank you!

## 1.2.0
New: section zoom. Click a section's name (MOD LFO or PERFORM; a small magnifier shows under the mouse) and that section fills the window, sharp and fully playable - handy on small screens and laptops. The X, ESC, a click beside it or on its name again brings back the whole panel. (The MPC version stays as it is.)

## 1.1.0
Sharing sounds made easy: the WRITE window has two new buttons.
- **Folder** opens the folder with your own patches in Explorer, Finder or the file manager.
- **Import...** takes in patches from someone else: pick one or more `.gala` files, or a `.zip` of them. They show up in the list right away; a patch you already have is not replaced.

## 1.0.4
After saving a sound of your own, the plugin now stays on it (before, Cubase, FL Studio and other VST3 hosts switched to another patch, so the new one had to be loaded again).

## 1.0.3
New: GALA SH-1T for Linux - VST3, LV2 and a standalone app (64-bit, built on Ubuntu 22.04). Checked with pluginval like the Windows version.

## 1.0.2
The window opens as large as you left it - also after closing and reopening the DAW (before, it came back at the smallest size). A new instance starts at the size you used last.
Saving your own sounds fixed: the save window now opens inside the plugin (before, it could open hidden behind the DAW's plugin window, so nothing got saved). If Windows keeps apps out of the Documents folder, your sounds are saved in AppData instead. A failed save now says so.

## 1.0.1
(see the release page on GitHub)
