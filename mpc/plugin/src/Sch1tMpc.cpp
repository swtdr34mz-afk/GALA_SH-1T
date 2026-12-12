// SPDX-License-Identifier: MPL-2.0
// Copyright (C) 2026 swtdr34mz (SCH1T)
//
// SCH1T for the MPC: the same engine as the VST3 (dsp/), hosted by the MPC Plugin SDK's framework (mpc_plugin.h).
// mpc/build.py copies the engine beside this file before the SDK builds it.
//
// Parameters (their ids never change; new ones only at the end):
//   0        PATCH LEVEL (the host nudges parameter 0 on every prepare: harmless)
//   1..      every other patch parameter, in the engine's order (dsp/Params.h: three tones, then the common ones),
//            each in its own range as on the GAIA (CUTOFF 0..127, PITCH -24..+24 ...); ids as the VST3's
//   then     VOICES (8 / 16 / 32 / 64), INIT (a press: the INIT PATCH)
//
// MIDI in: notes and velocity, pitch bend, CC 1 mod lever, CC 11 expression, CC 64 sustain, CC 120 all sound off,
// CC 121 reset controllers, CC 123 all notes off. Tempo and position: the MPC's (LFO and delay sync, arp, gate).

#include "mpc_plugin.h"
#include "Engine.h"
#include "Presets.h"

#include <cstdio>
#include <memory>
#include <string>
#include <vector>

using namespace gl;

namespace {

const int VOL = comIdx(C_PATCH_LEVEL);
inline int mpcIndex(int p) { return p == VOL ? 0 : p < VOL ? p + 1 : p; }
inline int engineIndex(int i) { return i == 0 ? VOL : i <= VOL ? i - 1 : i; }
constexpr int kVoices = NPATCH, kInit = NPATCH + 1, kNumParams = NPATCH + 2;

/* the MPC's names: 12 characters at most, each its own */
const char *const TONE_SHORT[NTONE] = {
    "On", "Wave", "Variation", "Pitch", "Detune", "PWM", "PW", "P.Env A", "P.Env D", "P.Env Dep",
    "Flt Mode", "Slope", "Cutoff", "Reso", "Key Fol", "F.Env A", "F.Env D", "F.Env S", "F.Env R", "F.Env Dep",
    "Level", "A.Env A", "A.Env D", "A.Env S", "A.Env R", "Pan",
    "LFO Shape", "LFO Sync", "LFO Rate", "LFO Fade", "LFO Pitch", "LFO Filt", "LFO Amp", "LFO Pan",
    "ML Shape", "ML Sync", "ML Rate", "ML Pitch", "ML Filt", "ML Amp", "ML Pan" };
constexpr const char *COMMON_SHORT[NCOMMON] = {
    "Sync/Ring", "Mono", "Legato", "Portamento", "Porta Time", "Octave", "Bend Up", "Bend Down", "Tempo", "LFO KeyTrig",
    "FEnv Vel", "Level Vel", "Patch Level",
    "Arpeggio", "Arp Pattern",
    "Effects On",
    "Dist Block", "Dist Drive", "Dist Type", "Dist Pres", "Dist Level",
    "Fuzz Drive", "Fuzz Type", "Fuzz Pres", "Fuzz Level",
    "BC Rate", "BC Bits", "BC Filter", "BC Level",
    "ModFX Block", "Flg Fdbk", "Flg Depth", "Flg Rate", "Flg Level",
    "Phs Reso", "Phs Depth", "Phs Rate", "Phs Level",
    "PS Pitch", "PS Detune", "PS Pitch 2", "PS Level",
    "Delay Block", "Delay Sync", "Dly Time", "Dly Fdbk", "Dly Damp", "Dly Level",
    "PDly Time", "PDly Fdbk", "PDly Damp", "PDly Level",
    "Reverb", "Rev Time", "Rev Type", "Rev Damp", "Rev Level",
    "Low Boost", "LB Amount",
    "Trance Gate", "Gate Pattrn", "Gate Rate", "Gate Length", "Gate Swing", "Gate Attack", "Gate Rel", "Gate Depth",
    "Gate Filter", "Gate T1", "Gate T2", "Gate T3",
    "Air Pad", "D Beam Assn", "D Beam Pol", "D Beam Tone",
    "Circuit Mod", "CMod Age", "CMod Drift", "CMod Noise",
    "Low Split", "Split Point", "Split Oct",
    "Pump", "Pump Depth", "Pump Rate", "Pump Shape" };
/* (sized by NCOMMON, so a missing name would be a null pointer: the MPC plugin crashed on load. Every name there:) */
constexpr bool allNamed() { for (auto *n : COMMON_SHORT) if (n == nullptr) return false; return true; }
static_assert(allNamed(), "a name for every common parameter");

std::string shortName(int p)
{
    if (p < 3 * NTONE) return "T" + std::to_string(p / NTONE + 1) + " " + TONE_SHORT[p % NTONE];
    return COMMON_SHORT[p - 3 * NTONE];
}

std::string fit(std::string s)            /* a text in 12 characters */
{
    if (s.size() > 12) s.resize(12);
    while (!s.empty() && s.back() == ' ') s.pop_back();
    return s;
}

std::string choiceText(int p, int v)
{
    char t[64];
    paramText(p, v, t, (int)sizeof t);
    return fit(t);
}

class Sch1tMpc : public mpc::Plugin
{
public:
    Sch1tMpc() : mpc::Plugin(makeInfo())
    {
        for (int i = 0; i < NPATCH; i++) {
            int p = engineIndex(i);
            const ParamDef &d = patchDef(p);
            std::string name = shortName(p);
            std::string id = p < 3 * NTONE ? "t" + std::to_string(p / NTONE + 1) + "_" + d.id : std::string(d.id);   /* (the VST3's) */
            if (d.kind == K_CHOICE || d.kind == K_ONOFF || d.kind == K_ARP) {
                std::vector<std::string> ch;
                for (int v = d.lo; v <= d.hi; v++) ch.push_back(choiceText(p, v));
                if (d.kind == K_ONOFF) addParam(mpc::boolParam(id.c_str(), name.c_str(), d.def > 0));
                else addParam(mpc::choiceParam(id.c_str(), name.c_str(), ch, d.def - d.lo));
            } else {
                addParam(mpc::intParam(id.c_str(), name.c_str(), d.lo, d.hi, d.def));
            }
        }
        addParam(mpc::choiceParam("voices", "Voices", { "8", "16", "32", "64" }, defaultVoices()));
        addParam(mpc::boolParam("init", "Init", false));

        /* the factory patches as the MPC's programs (VOICES as it starts) */
        for (int k = 0; k < NFACTORY; k++) {
            const Patch &pt = factory(k);
            std::vector<float> pv((size_t)kNumParams, 0.0f);
            for (int p = 0; p < NPATCH; p++) pv[(size_t)mpcIndex(p)] = plainOf(p, patchGet(pt, p));
            pv[(size_t)kVoices] = (float)defaultVoices();
            addProgram(pt.name, pv);
        }
        engine = std::make_unique<Engine>();
        engine->prepare(44100.0);
        rate = 44100.0;
        engine->setPatch(factory(0));
        for (int p = 0; p < NPATCH; p++) sent[p] = -100000;
        setProgram(0);
    }

    void parameterChanged(int index, float plain) override
    {
        if (plain < 0.5f || busy || index != kInit) return;
        busy = true;                     /* INIT: the GAIA's INIT PATCH */
        Patch p;
        patchInit(p);
        for (int q = 0; q < NPATCH; q++) setAndTell(mpcIndex(q), plainOf(q, patchGet(p, q)));
        busy = false;
    }

    void prepare(double sampleRate, int) override
    {
        if (sampleRate != rate) {
            engine->prepare(sampleRate);
            rate = sampleRate;
            for (int p = 0; p < NPATCH; p++) sent[p] = -100000;
        }
    }

    void reset() override { engine->panic(); }

    void process(mpc::ProcessContext &ctx) override
    {
        const int n = ctx.numFrames;
        float *L = ctx.outputs[0], *R = ctx.numOutputs > 1 ? ctx.outputs[1] : ctx.outputs[0];
        for (int p = 0; p < NPATCH; p++) {
            int v = engineValue(p, get(mpcIndex(p)));
            if (v != sent[p]) { engine->setParam(p, v); sent[p] = v; }
        }
        static const int VOICES[4] = { 8, 16, 32, 64 };
        int nv = VOICES[mpc::clamp((int)get(kVoices), 0, 3)];
        if (nv != voices) { engine->setVoices(nv); voices = nv; }
        if (getBool(kInit)) { busy = true; set(kInit, 0.0f); busy = false; notifyHostParameterChanged(kInit); }
        const auto &t = ctx.transport;
        double bpm = t.valid && t.tempoValid ? t.bpm : 0.0;
        engine->host(t.valid && t.playing, t.valid && t.ppqValid ? t.ppqPos : 0.0, bpm > 1.0 ? bpm : 0.0, bpm > 1.0);
        int done = 0;
        for (int i = 0; i < ctx.numMidiEvents; i++) {
            const mpc::MidiEvent &e = ctx.midi[i];
            int at = mpc::clamp(e.sampleOffset, 0, n);
            if (at > done) { render(L, R, done, at - done); done = at; }
            midi(e);
        }
        if (n > done) render(L, R, done, n - done);
    }

    bool formatValue(int index, float plain, std::string &out) override
    {
        if (index >= NPATCH) return false;
        int p = engineIndex(index);
        char t[64];
        paramText(p, engineValue(p, plain), t, (int)sizeof t, synced(p));
        out = fit(t);
        return true;
    }

private:
    static int defaultVoices()
    {
#if defined(__arm__)                     /* the 32-bit MPCs: 8 voices to start with */
        return 0;
#else
        return 1;                        /* 16 */
#endif
    }
    /* a patch value as the MPC's plain value, and back (a choice: its index from 0; a number: itself) */
    static float plainOf(int p, int v)
    {
        const ParamDef &d = patchDef(p);
        bool listed = d.kind == K_CHOICE || d.kind == K_ONOFF || d.kind == K_ARP;
        return (float)(listed ? v - d.lo : v);
    }
    static int engineValue(int p, float plain)
    {
        const ParamDef &d = patchDef(p);
        bool listed = d.kind == K_CHOICE || d.kind == K_ONOFF || d.kind == K_ARP;
        int v = (int)(plain < 0 ? plain - 0.5f : plain + 0.5f) + (listed ? d.lo : 0);
        return mpc::clamp(v, d.lo, d.hi);
    }
    /* a rate or a time shown as a note value when its sync is on */
    bool synced(int p)
    {
        int at = -1;
        if (p < 3 * NTONE) {
            int t = p / NTONE, q = p % NTONE;
            if (q == T_LFO_RATE) at = toneIdx(t, T_LFO_SYNC);
            else if (q == T_MLFO_RATE) at = toneIdx(t, T_MLFO_SYNC);
        } else if (p == comIdx(C_DL_TIME) || p == comIdx(C_PD_TIME)) at = comIdx(C_DELAY_SYNC);
        return at >= 0 && get(mpcIndex(at)) > 0.5f;
    }

    static mpc::PluginInfo makeInfo()
    {
        mpc::PluginInfo i;
        i.name = "SCH1T";
        i.vendor = "swtdr34mz";
        i.uniqueId = MPC_FOURCC('S', 'c', 'h', '1');
        i.version = 1000;
        i.isInstrument = true;
        i.numInputs = 0;
        i.numOutputs = 2;
        i.tailSamples = 44100 * 8;    /* (the delay's and the reverb's tail, about) */
        return i;
    }

    void setAndTell(int i, float plain) { set(i, plain); notifyHostParameterChanged(i); }

    void render(float *L, float *R, int at, int count)
    {
        if (R == L) {
            float tmp[256];
            while (count > 0) {
                int m = count < 256 ? count : 256;
                engine->render(L + at, tmp, m);
                for (int s = 0; s < m; s++) L[at + s] = 0.5f * (L[at + s] + tmp[s]);
                at += m; count -= m;
            }
            return;
        }
        engine->render(L + at, R + at, count);
    }

    void midi(const mpc::MidiEvent &e)
    {
        if (e.isNoteOn()) engine->noteOn(e.note(), (float)e.velocity() / 127.0f);
        else if (e.isNoteOff()) engine->noteOff(e.note());
        else if (e.isPitchBend()) engine->bend((float)e.pitchBend() / 8192.0f);
        else if (e.isController()) {
            int cc = e.controller();
            float v = (float)e.controllerValue() / 127.0f;
            if (cc == 1) engine->modWheel(v);
            else if (cc == 11) engine->expression(v);
            else if (cc == 64) engine->sustain(e.controllerValue() >= 64);
            else if (cc == 120) engine->panic();
            else if (cc == 123) engine->allOff();
            else if (cc == 121) { engine->bend(0.0f); engine->modWheel(0.0f); engine->expression(1.0f); engine->sustain(false); }
        }
    }

    std::unique_ptr<Engine> engine;
    double rate = 0.0;
    int sent[NPATCH];
    int voices = 0;
    bool busy = false;
};

} // namespace

MPC_PLUGIN_ENTRY(Sch1tMpc)
