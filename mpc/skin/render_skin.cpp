/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (SCH1T) */
/* SCH1T's MPC skin, drawn with the VST3's own art (src/ui/Look.cpp: the charcoal panel and its stippled paint, the
 * framed sections with their tabs, the black knobs, the faders, the rubber buttons, the legends): each page laid out
 * as sections side by side, then cut up: its background (panel, sections, legends, the maker's tag) and every control
 * at every value (a knob's or fader's film strip; a button a look a value; a choice of up to four as a button each,
 * longer ones a button that steps or a knob with its value under it). manifest.json says what each picture is, where
 * it goes and which MPC parameter it shows, for make_skin.py. With --preview, a picture of each page as the MPC shows
 * it, with the function keys under it, instead.
 *
 *   TONE 1 .. 3   OSC, FILTER;  again: T<n> ENV (filter envelope, amp, LFO)         (function keys 1 .. 3)
 *   COMMON        voice, sync / ring, velocity, patch;  again: ARP (arpeggio, circuit mod, low boost)   (4)
 *   FX            effects, dist / fuzz / bit crash;  again: MOD FX (flanger, phaser, pitch shifter)     (5)
 *   DELAY         delay, panning delay, reverb;  again: GATE (the trance gate)                          (6)
 *
 * A page is laid out at 2/3 of the MPC's 1280 x 628 and drawn at 1.5x.
 *
 *   sch1t_skin_render <out folder> [--preview] [factory sound]                                                */
#include "../../src/ui/Look.h"
#include "../../dsp/Params.h"
#include "../../dsp/Presets.h"
#include <vector>

using juce::Colour;
using juce::Rectangle;
using namespace gl;
using namespace glui;
namespace {
constexpr int TW = 1280, TH = 628;
constexpr float S = 1.5f, W = TW / S, H = TH / S;
constexpr int P_INIT = -2, P_VOICES = -3;   /* the MPC plugin's own */
const int VOL = comIdx(C_PATCH_LEVEL);

int mpcIndex(int p)                      /* (mpc/plugin/src/Sch1tMpc.cpp) */
{
    if (p == P_VOICES) return NPATCH;
    if (p == P_INIT) return NPATCH + 1;
    return p == VOL ? 0 : p < VOL ? p + 1 : p;
}

enum Kind { KNOB, FADER, TOGGLE, RADIO, CYCLE, PRESS };
struct Ctl { int p; Kind k; const char *label; };
struct Sec { const char *title; Colour acc; std::vector<Ctl> c; int cols = 2; bool keysTop = false; };   /* keysTop: the keys in a row over the knobs */
struct Page { const char *name; int key, sub; std::vector<Sec> s; std::vector<std::vector<int>> q; };

const char *KEYS[6] = { "TONE 1", "TONE 2", "TONE 3", "COMMON", "FX", "DELAY" };
const char *SUBS[6] = { "T1 ENV", "T2 ENV", "T3 ENV", "ARP", "MOD FX", "GATE" };
const Colour WHITE(0xffd9d9d9);

Page tonePage(int t)
{
    auto T = [t](int p) { return toneIdx(t, p); };
    return { KEYS[t], t, 0, {
        { "OSC", col::amber, { { T(T_PITCH), KNOB, "PITCH" }, { T(T_DETUNE), KNOB, "DETUNE" }, { T(T_PWM), KNOB, "PWM" },
                               { T(T_PW), KNOB, "PW" }, { T(T_PENV_A), KNOB, "P.ENV A" }, { T(T_PENV_D), KNOB, "P.ENV D" },
                               { T(T_PENV_DEPTH), KNOB, "P.ENV DEPTH" },
                               { T(T_ON), TOGGLE, "TONE ON" }, { T(T_WAVE), CYCLE, "WAVE" }, { T(T_VAR), RADIO, "VARIATION" } }, 4 },
        { "FILTER", col::amber, { { T(T_CUTOFF), KNOB, "CUTOFF" }, { T(T_RESO), KNOB, "RESONANCE" },
                                  { T(T_KEYF), KNOB, "KEY FOLLOW" }, { T(T_FENV_DEPTH), KNOB, "ENV DEPTH" },
                                  { T(T_FMODE), CYCLE, "MODE" }, { T(T_SLOPE), RADIO, "SLOPE" } }, 2 } },
      { { T(T_PITCH), T(T_DETUNE), T(T_PWM), T(T_PW) }, { T(T_PENV_A), T(T_PENV_D), T(T_PENV_DEPTH), -1 },
        { T(T_CUTOFF), T(T_RESO), T(T_KEYF), T(T_FENV_DEPTH) } } };
}
Page envPage(int t)
{
    auto T = [t](int p) { return toneIdx(t, p); };
    return { SUBS[t], t, 1, {
        { "FILTER ENV", col::amber, { { T(T_FENV_A), FADER, "A" }, { T(T_FENV_D), FADER, "D" }, { T(T_FENV_S), FADER, "S" },
                                      { T(T_FENV_R), FADER, "R" } } },
        { "AMP", col::amber, { { T(T_LEVEL), FADER, "LEVEL" }, { T(T_AENV_A), FADER, "A" }, { T(T_AENV_D), FADER, "D" },
                               { T(T_AENV_S), FADER, "S" }, { T(T_AENV_R), FADER, "R" }, { T(T_PAN), KNOB, "PAN" } }, 1 },
        { "LFO", col::blue, { { T(T_LFO_RATE), KNOB, "RATE" }, { T(T_LFO_FADE), KNOB, "FADE" }, { T(T_LFO_PITCH), KNOB, "PITCH" },
                              { T(T_LFO_FILTER), KNOB, "FILTER" }, { T(T_LFO_AMP), KNOB, "AMP" }, { T(T_LFO_PAN), KNOB, "PAN" },
                              { T(T_LFO_SHAPE), CYCLE, "SHAPE" }, { T(T_LFO_SYNC), TOGGLE, "TEMPO SYNC" } }, 2 } },
      { { T(T_FENV_A), T(T_FENV_D), T(T_FENV_S), T(T_FENV_R) }, { T(T_AENV_A), T(T_AENV_D), T(T_AENV_S), T(T_AENV_R) },
        { T(T_LEVEL), T(T_PAN), -1, -1 }, { T(T_LFO_RATE), T(T_LFO_PITCH), T(T_LFO_FILTER), T(T_LFO_AMP) } } };
}
int C(int p) { return comIdx(p); }

std::vector<Page> pages()
{
    return {
        tonePage(0), envPage(0), tonePage(1), envPage(1), tonePage(2), envPage(2),
        { "COMMON", 3, 0, {
            { "VOICE", WHITE, { { C(C_PORTA_TIME), KNOB, "PORTA TIME" }, { C(C_OCTAVE), KNOB, "OCTAVE" },
                                { C(C_BEND_UP), KNOB, "BEND UP" }, { C(C_BEND_DOWN), KNOB, "BEND DOWN" },
                                { C(C_FENV_VEL), KNOB, "F.ENV VELO" }, { C(C_LEVEL_VEL), KNOB, "LEVEL VELO" },
                                { C(C_MONO), TOGGLE, "MONO" }, { C(C_LEGATO), TOGGLE, "LEGATO" }, { C(C_PORTA), TOGGLE, "PORTAMENTO" },
                                { C(C_LFO_KEYTRIG), TOGGLE, "LFO KEY TRIG" } }, 3 },
            { "SYNC / RING", col::orange, { { C(C_MOD), RADIO, "TONE 2 > 1" } } },
            { "PATCH", WHITE, { { VOL, KNOB, "LEVEL" }, { C(C_TEMPO), KNOB, "TEMPO" }, { P_VOICES, CYCLE, "VOICES" },
                                { P_INIT, PRESS, "INIT" } }, 1 } },
          { { C(C_PORTA_TIME), C(C_OCTAVE), C(C_BEND_UP), C(C_BEND_DOWN) }, { C(C_FENV_VEL), C(C_LEVEL_VEL), VOL, C(C_TEMPO) } } },
        { "ARP", 3, 1, {
            { "ARPEGGIO", col::amber, { { C(C_ARP_VAR), KNOB, "PATTERN" }, { C(C_TEMPO), KNOB, "TEMPO" },
                                        { C(C_ARP_ON), TOGGLE, "ARPEGGIO" } }, 1, true },
            { "CIRCUIT MOD", col::orange, { { C(C_CMOD_AGE), KNOB, "AGE" }, { C(C_CMOD_DRIFT), KNOB, "DRIFT" },
                                            { C(C_CMOD_NOISE), KNOB, "NOISE" }, { C(C_CMOD), TOGGLE, "CIRCUIT MOD" } }, 3, true },
            { "LOW BOOST", WHITE, { { C(C_LB_AMOUNT), KNOB, "AMOUNT" }, { C(C_LOWBOOST), TOGGLE, "LOW BOOST" } }, 1, true } },
          { { C(C_ARP_VAR), C(C_TEMPO), -1, -1 }, { C(C_CMOD_AGE), C(C_CMOD_DRIFT), C(C_CMOD_NOISE), C(C_LB_AMOUNT) } } },
        { "FX", 4, 0, {
            { "EFFECTS", WHITE, { { C(C_FX_ON), TOGGLE, "EFFECTS" }, { C(C_DIST), RADIO, "DIST BLOCK" } } },
            { "DIST", col::red, { { C(C_DIST_DRIVE), KNOB, "DRIVE" }, { C(C_DIST_TYPE), KNOB, "TYPE" },
                                  { C(C_DIST_PRES), KNOB, "PRESENCE" }, { C(C_DIST_LEVEL), KNOB, "LEVEL" } }, 2 },
            { "FUZZ", col::red, { { C(C_FUZZ_DRIVE), KNOB, "DRIVE" }, { C(C_FUZZ_TYPE), KNOB, "TYPE" },
                                  { C(C_FUZZ_PRES), KNOB, "PRESENCE" }, { C(C_FUZZ_LEVEL), KNOB, "LEVEL" } }, 2 },
            { "BIT CRASH", col::red, { { C(C_BC_RATE), KNOB, "RATE" }, { C(C_BC_BITS), KNOB, "BIT DOWN" },
                                       { C(C_BC_FILTER), KNOB, "FILTER" }, { C(C_BC_LEVEL), KNOB, "LEVEL" } }, 2 } },
          { { C(C_DIST_DRIVE), C(C_DIST_TYPE), C(C_DIST_PRES), C(C_DIST_LEVEL) }, { C(C_FUZZ_DRIVE), C(C_FUZZ_TYPE), C(C_FUZZ_PRES), C(C_FUZZ_LEVEL) },
            { C(C_BC_RATE), C(C_BC_BITS), C(C_BC_FILTER), C(C_BC_LEVEL) } } },
        { "MOD FX", 4, 1, {
            { "MOD FX", WHITE, { { C(C_MODFX), RADIO, "BLOCK" } } },
            { "FLANGER", col::blue, { { C(C_FL_FB), KNOB, "FEEDBACK" }, { C(C_FL_DEPTH), KNOB, "DEPTH" },
                                      { C(C_FL_RATE), KNOB, "RATE" }, { C(C_FL_LEVEL), KNOB, "LEVEL" } }, 2 },
            { "PHASER", col::blue, { { C(C_PH_RESO), KNOB, "RESONANCE" }, { C(C_PH_DEPTH), KNOB, "DEPTH" },
                                     { C(C_PH_RATE), KNOB, "RATE" }, { C(C_PH_LEVEL), KNOB, "LEVEL" } }, 2 },
            { "PITCH SHIFTER", col::blue, { { C(C_PS_PITCH), KNOB, "PITCH" }, { C(C_PS_DETUNE), KNOB, "DETUNE" },
                                            { C(C_PS_PITCH2), KNOB, "PITCH 2" }, { C(C_PS_LEVEL), KNOB, "LEVEL" } }, 2 } },
          { { C(C_FL_FB), C(C_FL_DEPTH), C(C_FL_RATE), C(C_FL_LEVEL) }, { C(C_PH_RESO), C(C_PH_DEPTH), C(C_PH_RATE), C(C_PH_LEVEL) },
            { C(C_PS_PITCH), C(C_PS_DETUNE), C(C_PS_PITCH2), C(C_PS_LEVEL) } } },
        { "DELAY", 5, 0, {
            { "DELAY", col::green, { { C(C_DL_TIME), KNOB, "TIME" }, { C(C_DL_FB), KNOB, "FEEDBACK" },
                                     { C(C_DL_DAMP), KNOB, "HIGH DAMP" }, { C(C_DL_LEVEL), KNOB, "LEVEL" },
                                     { C(C_DELAY), RADIO, "BLOCK" }, { C(C_DELAY_SYNC), TOGGLE, "TEMPO SYNC" } }, 2 },
            { "PANNING DELAY", col::green, { { C(C_PD_TIME), KNOB, "TIME" }, { C(C_PD_FB), KNOB, "FEEDBACK" },
                                             { C(C_PD_DAMP), KNOB, "HIGH DAMP" }, { C(C_PD_LEVEL), KNOB, "LEVEL" } }, 2 },
            { "REVERB", col::green, { { C(C_RV_TIME), KNOB, "TIME" }, { C(C_RV_DAMP), KNOB, "HIGH DAMP" }, { C(C_RV_LEVEL), KNOB, "LEVEL" },
                                      { C(C_REVERB), TOGGLE, "REVERB" }, { C(C_RV_TYPE), RADIO, "TYPE" } }, 2 } },
          { { C(C_DL_TIME), C(C_DL_FB), C(C_DL_DAMP), C(C_DL_LEVEL) }, { C(C_PD_TIME), C(C_PD_FB), C(C_PD_DAMP), C(C_PD_LEVEL) },
            { C(C_RV_TIME), C(C_RV_DAMP), C(C_RV_LEVEL), -1 } } },
        { "GATE", 5, 1, {
            { "TRANCE GATE", col::cyan, { { C(C_GATE_PAT), KNOB, "PATTERN" }, { C(C_GATE_LEN), KNOB, "LENGTH" },
                                          { C(C_GATE_SWING), KNOB, "SWING" }, { C(C_GATE_DEPTH), KNOB, "DEPTH" },
                                          { C(C_GATE_ATT), KNOB, "ATTACK" }, { C(C_GATE_REL), KNOB, "RELEASE" },
                                          { C(C_GATE_FILTER), KNOB, "FILTER" },
                                          { C(C_GATE_ON), TOGGLE, "TRANCE GATE" }, { C(C_GATE_RATE), CYCLE, "RATE" } }, 4 },
            { "TONES", col::cyan, { { C(C_GATE_T1), TOGGLE, "TONE 1" }, { C(C_GATE_T2), TOGGLE, "TONE 2" },
                                    { C(C_GATE_T3), TOGGLE, "TONE 3" } } } },
          { { C(C_GATE_PAT), C(C_GATE_LEN), C(C_GATE_SWING), C(C_GATE_DEPTH) }, { C(C_GATE_ATT), C(C_GATE_REL), C(C_GATE_FILTER), -1 } } },
    };
}

/* ------------------------------------------------------------------------------ the values --- */
int V[NPATCH + 2];                       /* the patch's values (VOICES, INIT at the end: indices) */
int &val(int p) { return V[p == P_VOICES ? NPATCH : p == P_INIT ? NPATCH + 1 : p]; }
int lo(int p) { return p < 0 ? 0 : patchDef(p).lo; }
int hi(int p) { return p == P_VOICES ? 3 : p < 0 ? 1 : patchDef(p).hi; }
bool listed(int p)
{
    if (p < 0) return true;
    auto k = patchDef(p).kind;
    return k == K_CHOICE || k == K_ONOFF || k == K_ARP;
}
int steps(int p) { return hi(p) - lo(p) + 1; }
bool bipolar(int p) { return p >= 0 && patchDef(p).lo < 0 && patchDef(p).hi > 0; }
bool synced(int p)
{
    if (p < 0) return false;
    if (p < 3 * NTONE) {
        int t = p / NTONE, q = p % NTONE;
        if (q == T_LFO_RATE) return V[toneIdx(t, T_LFO_SYNC)] > 0;
        if (q == T_MLFO_RATE) return V[toneIdx(t, T_MLFO_SYNC)] > 0;
        return false;
    }
    return (p == comIdx(C_DL_TIME) || p == comIdx(C_PD_TIME)) && V[comIdx(C_DELAY_SYNC)] > 0;
}
juce::String vtext(int p, int v)
{
    static const char *VO[4] = { "8", "16", "32", "64" };
    if (p == P_VOICES) return VO[juce::jlimit(0, 3, v)];
    if (p < 0) return v ? "ON" : "OFF";
    char t[64];
    paramText(p, v, t, (int)sizeof t, synced(p));
    return juce::String(t).toUpperCase();
}
juce::uint32 seedOf(int p, int salt) { return (juce::uint32)(p * 2654435761u) ^ (juce::uint32)(salt * 40503u); }

/* --------------------------------------------------------------------------- the geometry --- */
constexpr float KW = 74.0f, FW = 48.0f, BCOL = 124.0f, CELL_H = 56.0f, GROUP_GAP = 14.0f, GROUP_LABEL = 16.0f;
constexpr float FADER_Y = 78.0f, FADER_LEN = 236.0f;
constexpr float LCD_H = 16.0f;           /* a choice knob's value, under it */

struct Item {
    enum IK { IKNOB, IFADER, ITOGGLE, IRADIO, ICYCLE, IPRESS } k;
    int p, choice = 0;
    juce::String label;
    Rectangle<float> r;                  /* knob: the knob (and its value, a choice's); fader: its bounds; a key */
    Colour acc;
    float d = 52.0f;
    bool lcd = false;                    /* a choice's knob: its value shown under it */
};
struct Txt { Rectangle<float> r; juce::String s; float size; };
struct Plate { Rectangle<float> r; juce::String title; Colour acc; };
struct Layout { std::vector<Item> items; std::vector<Plate> plates; std::vector<Txt> texts; };

/* a section's width: its knobs' and faders' columns (they grow with the room) and its keys' column (fixed) */
float flexWidth(const Sec &s)
{
    int nk = 0, nf = 0;
    for (auto &c : s.c) { if (c.k == KNOB) nk++; else if (c.k == FADER) nf++; }
    return (float)nf * FW + (float)(nk ? juce::jmin(s.cols, nk) : 0) * KW;
}
float fixedWidth(const Sec &s)
{
    bool keys = false;
    for (auto &c : s.c) keys |= c.k != KNOB && c.k != FADER;
    return (keys && !s.keysTop ? BCOL : 0.0f) + 20.0f;
}

Layout layout(const Page &pg)
{
    Layout L;
    /* the whole width: the knobs' and faders' columns take what the keys leave (room for fingers on a 7" screen) */
    float flex = 0, fixed = 0;
    for (auto &s : pg.s) { flex += flexWidth(s); fixed += fixedWidth(s); }
    const float gap = 10.0f, avail = W - 16.0f - gap * (float)(pg.s.size() - 1);
    float grow = flex > 0 ? juce::jmax(0.85f, (avail - fixed) / flex) : 1.0f;
    float spare = juce::jmax(0.0f, avail - fixed - flex * grow);
    float x = 8.0f + spare * 0.5f;
    const float ptop = 10.0f, pbot = H - 26.0f;
    const float top = ptop + 40.0f, bottom = pbot - 12.0f;   /* (the controls' room: under the tab) */
    for (auto &s : pg.s) {
        float w = flexWidth(s) * grow + fixedWidth(s);
        L.plates.push_back({ { x, ptop, w, pbot - ptop }, s.title, s.acc });
        float cx = x + 10.0f;
        std::vector<const Ctl *> kn, bt;
        for (auto &c : s.c) {
            if (c.k == FADER) {
                Item it{ Item::IFADER, c.p };
                it.label = c.label; it.acc = s.acc;
                float fx = cx + FW * grow * 0.5f;
                it.r = { fx - 20.0f, FADER_Y, 40.0f, FADER_LEN };
                L.items.push_back(it);
                L.texts.push_back({ { fx - FW * 0.5f * grow, FADER_Y - 22.0f, FW * grow, 16.0f }, c.label, 13.0f });
                cx += FW * grow;
            } else if (c.k == KNOB) kn.push_back(&c);
            else bt.push_back(&c);
        }
        if (!kn.empty()) {
            int cols = juce::jmin(s.cols, (int)kn.size()), rows = ((int)kn.size() + cols - 1) / cols;
            bool anyLcd = false;
            for (auto *k : kn) anyLcd |= k->p >= 0 && listed(k->p);
            /* the knobs as large as their cell allows, the rows spread over the whole height */
            const float ktop = s.keysTop ? top + 58.0f : top;
            float kw = KW * grow, cellH = (bottom - ktop) / (float)rows, extraH = 20.0f + (anyLcd ? LCD_H + 6.0f : 0.0f);
            float d = juce::jlimit(48.0f, 112.0f, juce::jmin(kw * 0.96f, cellH - extraH - 6.0f));   /* (drawKnob leaves room for its scale) */
            float y0 = ktop + (cellH - (d + extraH)) * 0.5f;
            for (size_t i = 0; i < kn.size(); i++) {
                int col = (int)i % cols, row = (int)i / cols;
                /* (the last row, short: its knobs in the middle) */
                int inRow = row == rows - 1 ? (int)kn.size() - row * cols : cols;
                float rowX = cx + (float)(cols - inRow) * kw * 0.5f;
                float kx = rowX + kw * ((float)col + 0.5f), ky = y0 + cellH * (float)row + 20.0f;
                Item it{ Item::IKNOB, kn[i]->p };
                it.label = kn[i]->label; it.acc = s.acc; it.d = d;
                it.lcd = listed(kn[i]->p);
                it.r = { kx - d * 0.5f, ky, d, d + (it.lcd ? LCD_H + 6.0f : 0.0f) };
                if (it.lcd) it.r = it.r.withSizeKeepingCentre(juce::jmax(d, kw - 6.0f), it.r.getHeight()).withY(ky);
                L.items.push_back(it);
                L.texts.push_back({ { kx - kw * 0.5f, ky - 19.0f, kw, 16.0f }, kn[i]->label, 13.0f });
            }
            cx += (float)cols * kw;
        }
        /* the keys: a block in the middle of the controls' room, between the last control and the edge */
        if (!bt.empty() && s.keysTop) {   /* a row of keys under the tab, the knobs below them */
            float n = (float)bt.size(), bw = juce::jmin(BCOL - 10.0f, (w - 24.0f - 8.0f * (n - 1.0f)) / n), total = bw * n + 8.0f * (n - 1.0f);
            float bx = x + (w - total) * 0.5f;
            for (auto *c : bt) {
                Item it{ c->k == TOGGLE ? Item::ITOGGLE : c->k == PRESS ? Item::IPRESS : Item::ICYCLE, c->p };
                it.label = c->label; it.acc = s.acc;
                it.r = { bx, top - 4.0f, bw, 50.0f };
                L.items.push_back(it);
                bx += bw + 8.0f;
            }
        } else if (!bt.empty()) {
            float bw = BCOL - 10.0f;
            float bx = bt.size() == s.c.size() ? x + (w - bw) * 0.5f : (cx + x + w - bw) * 0.5f;
            int cells = 0;
            float extra = 0;
            for (size_t i = 0; i < bt.size(); i++) {
                auto *c = bt[i];
                bool radio = c->k == RADIO && steps(c->p) <= 4;
                cells += radio ? steps(c->p) : 1;
                if (radio || c->k == CYCLE) extra += GROUP_LABEL;
                if (i) extra += GROUP_GAP;
            }
            float pitch = juce::jmin(CELL_H + 8.0f, (bottom - top - extra) / (float)juce::jmax(1, cells));
            float by = top + (bottom - top - (pitch * (float)cells + extra)) * 0.5f;
            bool first = true;
            for (auto *c : bt) {
                if (!first) by += GROUP_GAP;
                first = false;
                bool radio = c->k == RADIO && steps(c->p) <= 4;
                if (radio || c->k == CYCLE) { L.texts.push_back({ { bx, by, bw, GROUP_LABEL - 3.0f }, c->label, 11.5f }); by += GROUP_LABEL; }
                if (radio) {
                    for (int k = 0; k < steps(c->p); k++) {
                        Item it{ Item::IRADIO, c->p, k };
                        it.label = vtext(c->p, lo(c->p) + k); it.acc = s.acc;
                        it.r = { bx, by, bw, pitch - 8.0f };
                        L.items.push_back(it);
                        by += pitch;
                    }
                    continue;
                }
                Item it{ c->k == TOGGLE ? Item::ITOGGLE : c->k == PRESS ? Item::IPRESS : Item::ICYCLE, c->p };
                it.label = c->label; it.acc = s.acc;
                it.r = { bx, by, bw, pitch - 8.0f };
                L.items.push_back(it);
                by += pitch;
            }
        }
        x += w + gap;
    }
    return L;
}

/* --------------------------------------------------------------------------------- the looks --- */
float posOf(int p) { return (float)(val(p) - lo(p)) / (float)juce::jmax(1, hi(p) - lo(p)); }

void key(juce::Graphics &g, Rectangle<float> r, Colour lit, bool down, const juce::String &text, juce::uint32 seed)
{
    drawButton(g, r, lit, down, false, (int)(seed & 0xffff));
    g.setColour(lit.isTransparent() ? Colour(0xffe9e9ea).withAlpha(0.85f) : juce::Colours::black.withAlpha(0.82f));
    float th = juce::jmin(17.0f, r.getHeight() * 0.42f);
    while (th > 8.0f && juce::GlyphArrangement::getStringWidth(font(Face::title, th), text) > r.getWidth() - 14.0f) th -= 0.5f;
    g.setFont(font(Face::title, th));
    g.drawFittedText(text, r.reduced(6.0f, 2.0f).translated(0.0f, down ? 1.0f : 0.0f).toNearestInt(), juce::Justification::centred, 1, 0.7f);
}

void drawItem(juce::Graphics &g, const Item &it)
{
    switch (it.k) {
    case Item::IKNOB: {
        auto kr = Rectangle<float>(it.r.getCentreX() - it.d * 0.5f, it.r.getY(), it.d, it.d);
        drawKnob(g, kr, posOf(it.p), bipolar(it.p), (int)(seedOf(it.p, 1) & 0xffff));
        if (it.lcd) {
            auto lr = Rectangle<float>(it.r.getX() + 2.0f, kr.getBottom() + 5.0f, it.r.getWidth() - 4.0f, LCD_H);
            g.setColour(col::lcdBg); g.fillRoundedRectangle(lr, 3.0f);
            g.setColour(juce::Colours::black.withAlpha(0.6f)); g.drawRoundedRectangle(lr, 3.0f, 1.0f);
            g.setColour(col::lcd); g.setFont(font(Face::mono, 12.5f));
            g.drawFittedText(vtext(it.p, val(it.p)), lr.reduced(3.0f, 0.0f).toNearestInt(), juce::Justification::centred, 1, 0.6f);
        }
        break;
    }
    case Item::IFADER: drawFader(g, it.r, posOf(it.p), bipolar(it.p), (int)(seedOf(it.p, 2) & 0xffff)); break;
    case Item::ITOGGLE: { bool on = val(it.p) > 0; key(g, it.r, on ? it.acc : juce::Colours::transparentBlack, on, it.label, seedOf(it.p, 3)); break; }
    case Item::IPRESS: { bool on = val(it.p) > 0; key(g, it.r, on ? col::red : juce::Colours::transparentBlack, on, it.label, seedOf(it.p, 3)); break; }
    case Item::IRADIO: { bool on = val(it.p) - lo(it.p) == it.choice; key(g, it.r, on ? it.acc : juce::Colours::transparentBlack, on, it.label, seedOf(it.p, it.choice)); break; }
    case Item::ICYCLE: key(g, it.r, it.acc.withMultipliedBrightness(0.9f), false, vtext(it.p, val(it.p)), seedOf(it.p, 5)); break;
    }
}

/* the panel's stippled paint, over the whole page (in the image's pixels) */
void paintSurface(juce::Graphics &g)
{
    juce::Path all;
    all.addRectangle(0.0f, 0.0f, (float)TW, (float)TH);
    drawSurface(g, all, 0, S, 0.24f);
}

/* ---------------------------------------------------------------------------- cutting a page up --- */
Rectangle<int> toMpc(Rectangle<float> r)
{
    int x0 = juce::jlimit(0, TW, (int)std::lround(r.getX() * S)), y0 = juce::jlimit(0, TH, (int)std::lround(r.getY() * S));
    int x1 = juce::jlimit(0, TW, (int)std::lround(r.getRight() * S)), y1 = juce::jlimit(0, TH, (int)std::lround(r.getBottom() * S));
    return { x0, y0, x1 - x0, y1 - y0 };
}
juce::Image piece(const juce::Image &bg, const Item &it, Rectangle<int> R)
{
    juce::Image im(juce::Image::ARGB, R.getWidth(), R.getHeight(), true);
    juce::Graphics g(im);
    g.drawImageAt(bg.getClippedImage(R), 0, 0);
    g.reduceClipRegion(0, 0, R.getWidth(), R.getHeight());
    g.addTransform(juce::AffineTransform::scale(S).translated((float)-R.getX(), (float)-R.getY()));
    drawItem(g, it);
    return im;
}
bool writePng(const juce::Image &img, const juce::File &f)
{
    f.deleteFile();
    juce::FileOutputStream out(f);
    return out.openedOk() && juce::PNGImageFormat().writeImageToStream(img, out);
}
juce::var rectVar(Rectangle<int> r) { return juce::Array<juce::var>{ r.getX(), r.getY(), r.getWidth(), r.getHeight() }; }
int framesOf(int p, int h)
{
    int most = juce::jmax(2, juce::jmin(128, 9800 / juce::jmax(1, h)));
    return juce::jmin(steps(p), most);
}

juce::Image background(const Layout &L)
{
    juce::Image bg(juce::Image::ARGB, TW, TH, true);
    juce::Graphics g(bg);
    {
        juce::Graphics::ScopedSaveState ss(g);
        g.addTransform(juce::AffineTransform::scale(S));
        g.setColour(col::panel); g.fillRect(Rectangle<float>(0, 0, W, H));
    }
    paintSurface(g);
    g.addTransform(juce::AffineTransform::scale(S));
    for (auto &pl : L.plates) drawSection(g, pl.r, pl.title, pl.acc);
    for (auto &t : L.texts) drawLegend(g, t.s, t.r, t.size);
    g.setColour(col::legend.withAlpha(0.85f)); g.setFont(font(Face::logo, 15.0f));
    g.drawText("SCH1T", Rectangle<float>(14, H - 21, 140, 17), juce::Justification::centredLeft);
    drawTag(g, Rectangle<float>(W - 150.0f, H - 20.0f, 136.0f, 14.0f));
    return bg;
}

juce::var cutPage(const Page &pg, const juce::File &dir)
{
    Layout L = layout(pg);
    juce::String name = juce::String(pg.name).toLowerCase().replace(" ", "");
    juce::Image bg = background(L);
    int n = 0;
    auto save = [&](const juce::Image &img, const juce::String &what) {
        juce::String f = name + "_" + juce::String(n++).paddedLeft('0', 3) + "_" + what + ".png";
        writePng(img, dir.getChildFile(f));
        return f;
    };
    juce::String bgName = name + "_panel.png";
    writePng(bg, dir.getChildFile(bgName));
    juce::Array<juce::var> list;
    std::vector<bool> radioDone(L.items.size(), false);
    for (size_t i = 0; i < L.items.size(); i++) {
        auto it = L.items[i];
        int p = it.p, mpc = mpcIndex(p);
        int keep = val(p);
        auto *o = new juce::DynamicObject();
        o->setProperty("mpc", mpc);
        juce::Array<juce::var> names;
        if (listed(p))
            for (int v = lo(p); v <= hi(p); v++) names.add(vtext(p, v));
        o->setProperty("names", names);
        auto R = toMpc(it.r);
        if (it.k == Item::IKNOB || it.k == Item::IFADER) {
            int frames = framesOf(p, R.getHeight());
            juce::Image strip(juce::Image::ARGB, R.getWidth(), R.getHeight() * frames, true);
            {
                juce::Graphics g(strip);
                for (int f = 0; f < frames; f++) {
                    float t = (float)f / (float)(frames - 1);
                    val(p) = lo(p) + (int)std::lround(t * (float)(hi(p) - lo(p)));
                    g.drawImageAt(piece(bg, it, R), 0, f * R.getHeight());
                }
            }
            o->setProperty("kind", "knob");
            o->setProperty("fader", it.k == Item::IFADER);
            o->setProperty("bipolar", bipolar(p));
            o->setProperty("steps", listed(p) ? steps(p) : 128);
            o->setProperty("frames", frames);
            o->setProperty("rect", rectVar(R));
            o->setProperty("strip", save(strip, (it.k == Item::IFADER ? "fader_p" : "knob_p") + juce::String(mpc)));
        } else if (it.k == Item::IRADIO) {
            if (radioDone[i]) { delete o; continue; }
            o->setProperty("kind", "leds");
            o->setProperty("steps", steps(p));
            juce::Array<juce::var> rows;
            for (size_t j = i; j < L.items.size(); j++) {
                auto &jt = L.items[j];
                if (jt.k != Item::IRADIO || jt.p != p) continue;
                radioDone[j] = true;
                auto RJ = toMpc(jt.r);
                auto *ro = new juce::DynamicObject();
                ro->setProperty("rect", rectVar(RJ));
                val(p) = lo(p) + jt.choice;
                ro->setProperty("on", save(piece(bg, jt, RJ), "radio_p" + juce::String(mpc) + "_" + juce::String(jt.choice) + "_on"));
                val(p) = lo(p) + (jt.choice + 1) % steps(p);
                ro->setProperty("off", save(piece(bg, jt, RJ), "radio_p" + juce::String(mpc) + "_" + juce::String(jt.choice) + "_off"));
                rows.add(juce::var(ro));
            }
            o->setProperty("rows", rows);
        } else {
            int st = it.k == Item::ICYCLE ? steps(p) : 2;
            o->setProperty("kind", "button");
            o->setProperty("steps", st);
            o->setProperty("rect", rectVar(R));
            juce::Array<juce::var> rs;
            for (int v = 0; v < st; v++) {
                val(p) = lo(p) + v;
                auto *ro = new juce::DynamicObject();
                ro->setProperty("a", v);
                ro->setProperty("b", v);
                ro->setProperty("next", (v + 1) % st);
                ro->setProperty("image", save(piece(bg, it, R), "button_p" + juce::String(mpc) + "_" + juce::String(v)));
                rs.add(juce::var(ro));
            }
            o->setProperty("ranges", rs);
        }
        val(p) = keep;
        list.add(juce::var(o));
    }
    auto *po = new juce::DynamicObject();
    po->setProperty("name", juce::String(pg.name));
    po->setProperty("key", pg.key);
    po->setProperty("sub", pg.sub);
    po->setProperty("background", bgName);
    po->setProperty("controls", list);
    juce::Array<juce::var> q;
    for (auto &grp : pg.q) {
        juce::Array<juce::var> gi;
        for (int p : grp) gi.add(p == -1 ? -1 : mpcIndex(p));
        q.add(gi);
    }
    po->setProperty("qlinks", q);
    std::printf("%-8s %d controls, %d pictures\n", pg.name, list.size(), n + 1);
    return juce::var(po);
}

void drawKeys(juce::Graphics &g, const Page &pg, float y)
{
    g.setColour(Colour(0xff0b0b0c)); g.fillRect(0.0f, y, (float)TW, 72.0f);
    float kw = (float)TW / 6.0f;
    for (int k = 0; k < 6; k++) {
        Rectangle<float> r(kw * (float)k + 6, y + 10, kw - 12, 52);
        bool on = k == pg.key;
        g.setColour(on ? Colour(0xffff5b2e) : Colour(0xff26272b)); g.fillRoundedRectangle(r, 6.0f);
        juce::String t = on && pg.sub ? SUBS[k] : KEYS[k];
        g.setColour(on ? Colour(0xff1a0a05) : Colour(0xffc9cacc)); g.setFont(font(Face::title, 21.0f));
        g.drawText(t, r.withTrimmedBottom(14), juce::Justification::centred);
        juce::String alt = juce::String::fromUTF8("2\xc3\x97: ") + (on && pg.sub ? KEYS[k] : SUBS[k]);
        g.setColour(on ? Colour(0xff4a1a0a) : Colour(0xff8c8e92)); g.setFont(font(Face::label, 14.0f));
        g.drawText(alt, r.withTrimmedTop(30), juce::Justification::centred);
    }
}
} // namespace

int main(int argc, char **argv)
{
    if (argc < 2) {
        std::fprintf(stderr, "usage: sch1t_skin_render <out folder> [--preview] [factory sound]\n");
        return 2;
    }
    juce::ScopedJuceInitialiser_GUI init;
    juce::SharedResourcePointer<UiResources> res;
    juce::File dir = juce::File::getCurrentWorkingDirectory().getChildFile(argv[1]);
    dir.createDirectory();
    bool preview = argc > 2 && juce::String(argv[2]) == "--preview";
    int prog = argc > (preview ? 3 : 2) ? atoi(argv[preview ? 3 : 2]) : 0;
    const Patch &pt = factory(prog);
    for (int p = 0; p < NPATCH; p++) V[p] = patchGet(pt, p);
    V[NPATCH] = 1;                       /* (VOICES: 16) */
    V[NPATCH + 1] = 0;
    auto all = pages();
    if (preview) {
        int i = 0;
        for (auto &pg : all) {
            Layout L = layout(pg);
            juce::Image img(juce::Image::ARGB, TW, TH + 72, true);
            juce::Graphics g(img);
            g.drawImageAt(background(L), 0, 0);
            {
                juce::Graphics::ScopedSaveState ss(g);
                g.addTransform(juce::AffineTransform::scale(S));
                for (auto &it : L.items) drawItem(g, it);
            }
            drawKeys(g, pg, (float)TH);
            writePng(img, dir.getChildFile(juce::String(++i) + "-" + juce::String(pg.name).replace(" ", "_") + ".png"));
        }
        return 0;
    }
    juce::Array<juce::var> list;
    for (auto &pg : all) list.add(cutPage(pg, dir));
    auto *root = new juce::DynamicObject();
    root->setProperty("pages", list);
    /* Program (Track) mode: the MPC's own program knobs, Q-Link 1 bottom left */
    juce::Array<juce::var> prog16;
    for (int p : std::initializer_list<int>{ toneIdx(0, T_CUTOFF), toneIdx(0, T_RESO), toneIdx(1, T_CUTOFF), toneIdx(1, T_RESO),
                                             toneIdx(2, T_CUTOFF), toneIdx(2, T_RESO), toneIdx(0, T_FENV_DEPTH), toneIdx(0, T_DETUNE),
                                             toneIdx(0, T_AENV_A), toneIdx(0, T_AENV_R), toneIdx(0, T_FENV_D), toneIdx(0, T_LFO_RATE),
                                             comIdx(C_DL_LEVEL), comIdx(C_RV_LEVEL), comIdx(C_PORTA_TIME), VOL })
        prog16.add(mpcIndex(p));
    root->setProperty("program", prog16);
    dir.getChildFile("manifest.json").replaceWithText(juce::JSON::toString(juce::var(root)));
    return 0;
}
