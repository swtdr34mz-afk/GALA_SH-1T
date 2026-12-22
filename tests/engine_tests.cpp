/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (GALA SH-1T) */
/* The engine's tests, without JUCE: every factory patch at three rates (sound, no NaN, no overload), every wave and
 * variation through every filter mode and slope, SYNC and RING, every effect, the TRANCE GATE (its steps open and
 * close where they should), the ARPEGGIO's 64 variations, the PHRASE RECORDER (a phrase recorded and played back),
 * the D BEAM, 64 voices, any block size; and how fast. */
#include "Engine.h"
#include "Presets.h"
#include <chrono>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>

using namespace gl;

static int fails = 0;
#define CHECK(c, ...)                                                                                                  \
    do {                                                                                                               \
        if (!(c)) {                                                                                                    \
            std::printf("FAIL %s:%d: ", __FILE__, __LINE__);                                                           \
            std::printf(__VA_ARGS__);                                                                                  \
            std::printf("\n");                                                                                         \
            fails++;                                                                                                   \
        }                                                                                                              \
    } while (0)

struct Stats {
    float peak = 0.0f, rms = 0.0f;
    bool finite = true;
};

static Stats run(Engine &e, int samples, int block = 256)
{
    std::vector<float> L((size_t)block), R((size_t)block);
    Stats s;
    double acc = 0.0;
    long n = 0;
    for (int done = 0; done < samples; done += block) {
        int b = std::min(block, samples - done);
        e.render(L.data(), R.data(), b);
        for (int i = 0; i < b; i++) {
            if (!std::isfinite(L[(size_t)i]) || !std::isfinite(R[(size_t)i]))
                s.finite = false;
            s.peak = std::max(s.peak, std::max(std::fabs(L[(size_t)i]), std::fabs(R[(size_t)i])));
            acc += (double)L[(size_t)i] * L[(size_t)i] + (double)R[(size_t)i] * R[(size_t)i];
            n += 2;
        }
    }
    s.rms = (float)std::sqrt(acc / (double)std::max(1L, n));
    return s;
}

static const ParamDef &pdefq(int k) { return k < 3 * NTONE ? TONE[k % NTONE] : COMMON[k - 3 * NTONE]; }

int main()
{
    auto E = std::make_unique<Engine>();
    Engine &e = *E;
    CHECK(!factoryErrors(), "a factory patch names a parameter that is not there");

    /* every factory patch: a chord, held, let go */
    for (double rate : {44100.0, 48000.0, 96000.0}) {
        e.prepare(rate);
        for (int k = 0; k < NFACTORY + NLEGACY; k++) {
            const Patch &pk = k < NFACTORY ? factory(k) : legacy(k - NFACTORY);
            e.panic();
            e.setPatch(pk);
            e.host(false, 0.0, 120.0, false);
            run(e, 2000);
            e.noteOn(60, 0.8f);
            e.noteOn(64, 0.8f);
            e.noteOn(67, 0.8f);
            Stats a = run(e, (int)(rate * 1.2));
            e.noteOff(60);
            e.noteOff(64);
            e.noteOff(67);
            Stats b = run(e, (int)(rate * 0.5));
            CHECK(a.finite && b.finite, "%s at %.0f: not finite", pk.name, rate);
            CHECK(a.rms > 0.004f, "%s at %.0f: silent (rms %.5f)", pk.name, rate, a.rms);
            CHECK(a.peak < 2.5f, "%s at %.0f: too loud (peak %.2f)", pk.name, rate, a.peak);
            if (rate == 48000.0 && k < NFACTORY + 8)
                std::printf("  %-18s peak %.2f rms %.3f\n", pk.name, a.peak, a.rms);
        }
    }

    /* every wave, variation, filter mode and slope */
    e.prepare(48000.0);
    for (int w = 0; w < NWAVE; w++)
        for (int var = 0; var < 3; var++)
            for (int m = 0; m < NFMODE; m++)
                for (int sl = 0; sl < 2; sl++) {
                    Patch p;
                    patchInit(p);
                    p.tone[0][T_WAVE] = (int16_t)w;
                    p.tone[0][T_VAR] = (int16_t)var;
                    p.tone[0][T_FMODE] = (int16_t)m;
                    p.tone[0][T_SLOPE] = (int16_t)sl;
                    p.tone[0][T_CUTOFF] = 80;
                    p.tone[0][T_RESO] = 127;
                    p.tone[0][T_PW] = 64;
                    p.tone[0][T_PWM] = 64;
                    p.tone[0][T_LFO_AMP] = 40;
                    e.panic();
                    e.setPatch(p);
                    e.noteOn(48, 1.0f);
                    e.noteOn(84, 1.0f);
                    Stats s = run(e, 24000);
                    e.allOff();
                    CHECK(s.finite && s.peak < 3.0f && s.rms > 1e-4f, "wave %d var %d mode %d slope %d: peak %.2f rms %.5f",
                          w, var, m, sl, s.peak, s.rms);
                }

    /* SYNC and RING */
    for (int mm = 1; mm <= 2; mm++) {
        Patch p;
        patchInit(p);
        p.com[C_MOD] = (int16_t)mm;
        p.tone[0][T_PITCH] = 7;
        for (int w : {W_SAW, W_SIN, W_SUPERSAW}) {
            p.tone[1][T_WAVE] = (int16_t)w;
            e.panic();
            e.setPatch(p);
            e.noteOn(60, 1.0f);
            Stats s = run(e, 24000);
            e.allOff();
            CHECK(s.finite && s.rms > 0.003f && s.peak < 2.5f, "mod %d wave %d: peak %.2f rms %.4f", mm, w, s.peak, s.rms);
        }
    }

    /* every effect, its parameters at their ends */
    for (int d = 0; d < 4; d++)
        for (int mf = 0; mf < 4; mf++)
            for (int dl = 0; dl < 3; dl++)
                for (int ext : {0, 127}) {
                    Patch p;
                    patchInit(p);
                    p.com[C_DIST] = (int16_t)d;
                    p.com[C_MODFX] = (int16_t)mf;
                    p.com[C_DELAY] = (int16_t)dl;
                    p.com[C_REVERB] = 1;
                    p.com[C_LOWBOOST] = 1;
                    for (int c = C_DIST_DRIVE; c <= C_LB_AMOUNT; c++)
                        if (COMMON[c].kind == K_NUM || COMMON[c].kind == K_DLTIME)
                            p.com[c] = (int16_t)(ext ? COMMON[c].hi : COMMON[c].lo);
                    p.com[C_RV_TYPE] = (int16_t)(ext ? 2 : 0);
                    e.panic();
                    e.setPatch(p);
                    e.noteOn(57, 1.0f);
                    Stats s = run(e, 30000);
                    e.allOff();
                    Stats t = run(e, 30000);
                    CHECK(s.finite && t.finite && s.peak < (ext ? 9.0f : 3.0f), "fx %d %d %d (%d): peak %.2f", d, mf, dl, ext, s.peak);
                }

    /* the TRANCE GATE: CLASSIC 16THS at 120: open at a step's start, shut at its end */
    {
        Patch p;
        patchInit(p);
        p.tone[0][T_WAVE] = W_SAW;
        p.com[C_GATE_ON] = 1;
        p.com[C_GATE_PAT] = 2;                    /* OFFBEAT 8THS: .X.X.X.X */
        p.com[C_GATE_RATE] = GR_8;
        p.com[C_GATE_ATT] = 0;
        p.com[C_GATE_REL] = 0;
        p.com[C_TEMPO] = 120;
        e.prepare(48000.0);
        e.setPatch(p);
        e.host(false, 0.0, 120.0, false);
        e.noteOn(60, 1.0f);
        /* an eighth at 120: 12000 samples; the first (a rest) quiet, the second loud */
        Stats rest = run(e, 11000, 100);
        run(e, 1500, 100);
        Stats hit = run(e, 9000, 100);
        CHECK(rest.rms < hit.rms * 0.1f, "gate: rest %.4f against hit %.4f", rest.rms, hit.rms);
        e.allOff();
        for (int k = 0; k < NGATEPAT; k++) {
            uint8_t st[GATE_STEPS];
            int n = gatePatternSteps(k, st);
            CHECK(n >= 1 && n <= GATE_STEPS, "gate pattern %d: %d steps", k, n);
        }
    }

    /* the ARPEGGIO: every variation plays notes */
    for (int k = 0; k < NARP; k++) {
        Patch p;
        patchInit(p);
        p.tone[0][T_AENV_R] = 10;
        p.com[C_ARP_ON] = 1;
        p.com[C_ARP_VAR] = (int16_t)k;
        e.panic();
        e.setPatch(p);
        e.host(false, 0.0, 140.0, false);
        e.noteOn(60, 0.9f);
        e.noteOn(63, 0.9f);
        e.noteOn(67, 0.9f);
        Stats s = run(e, 48000);
        e.allOff();
        CHECK(s.finite && s.rms > 0.003f, "arp %d (%s): rms %.4f", k, ARP[k].name, s.rms);
        CHECK(ARP[k].len >= 1 && ARP[k].len <= 16 && (int)std::strlen(ARP[k].rhythm) >= ARP[k].len, "arp %d's rhythm", k);
    }

    /* the PHRASE RECORDER: two bars recorded after the count-in, played back */
    {
        Patch p;
        patchInit(p);
        p.com[C_TEMPO] = 120;
        e.prepare(48000.0);
        e.setPatch(p);
        e.host(false, 0.0, 120.0, false);
        e.phraseRec();
        CHECK(e.phraseState() == PH_STANDBY, "phrase: standby");
        e.phraseLength(2);
        e.phrasePlay();
        CHECK(e.phraseState() == PH_COUNTIN, "phrase: count-in");
        run(e, 96000 + 480);                      /* a bar at 120: 2 s */
        CHECK(e.phraseState() == PH_RECORDING, "phrase: recording (%d)", e.phraseState());
        e.noteOn(60, 0.8f);
        run(e, 12000);
        e.noteOff(60);
        e.setParam(toneIdx(0, T_CUTOFF), 40);
        run(e, 12000);
        e.noteOn(67, 0.8f);
        run(e, 12000);
        e.noteOff(67);
        CHECK(e.phrase(0).n == 5, "phrase: %d events", e.phrase(0).n);
        e.phrasePlay();                            /* stop */
        CHECK(e.phraseState() == PH_IDLE, "phrase: stopped");
        e.setParam(toneIdx(0, T_CUTOFF), 127);
        e.phrasePlay();                            /* play it back */
        Stats s = run(e, 24000);
        CHECK(s.rms > 0.003f, "phrase: playback silent");
        int idx = -1, v = -1, got = 0;
        while (e.pollPlayedParam(idx, v))
            got++;
        CHECK(got == 1 && idx == toneIdx(0, T_CUTOFF) && v == 40, "phrase: the knob played back (%d: %d = %d)", got, idx, v);
        run(e, 200000);                            /* round the loop a few times */
        e.phrasePlay();
        Stats after = run(e, 48000);
        CHECK(after.rms < 0.01f, "phrase: notes left on after stop (%.4f)", after.rms);
    }

    /* CIRCUIT MOD: the voices drift apart, nothing breaks */
    {
        Patch p = legacy(8);
        p.com[C_CMOD] = 1;
        p.com[C_CMOD_AGE] = 127;
        p.com[C_CMOD_DRIFT] = 127;
        p.com[C_CMOD_NOISE] = 127;
        e.prepare(48000.0);
        e.setPatch(p);
        for (int n : {48, 52, 55, 60, 64, 67})
            e.noteOn(n, 0.8f);
        Stats s = run(e, 96000);
        e.allOff();
        CHECK(s.finite && s.rms > 0.01f && s.peak < 2.5f, "circuit mod: peak %.2f rms %.4f", s.peak, s.rms);
    }

    /* the D BEAM: VOLUME, ASSIGN */
    {
        Patch p;
        patchInit(p);
        p.tone[0][T_CUTOFF] = 30;
        p.com[C_DB_MODE] = DB_ASSIGN;
        p.com[C_DB_ASSIGN] = 12;                  /* cutoff */
        e.panic();
        e.setPatch(p);
        e.noteOn(48, 1.0f);
        Stats dark = run(e, 12000);
        e.dbeam(true, 1.0f);
        run(e, 4000);
        Stats bright = run(e, 12000);
        e.dbeam(false, 0.0f);
        e.allOff();
        CHECK(bright.rms > dark.rms * 1.5f, "d beam: cutoff %.4f -> %.4f", dark.rms, bright.rms);
    }

    /* 64 voices, odd block sizes, and the time it takes */
    {
        e.prepare(48000.0);
        e.setVoices(64);
        e.setPatch(legacy(8));                    /* SUPERSAW ANTHEM: three super saws */
        for (int n = 0; n < 64; n++)
            e.noteOn(36 + n, 0.7f);
        auto t0 = std::chrono::steady_clock::now();
        Stats s = run(e, 48000, 37);
        auto t1 = std::chrono::steady_clock::now();
        double sec = std::chrono::duration<double>(t1 - t0).count();
        CHECK(s.finite, "64 voices: not finite");
        std::printf("64 voices of three super saws: %.2f x real time (one core)\n", sec);
        e.allOff();
        e.setVoices(16);
        e.setPatch(legacy(0));
        for (int n = 0; n < 8; n++)
            e.noteOn(48 + n * 3, 0.7f);
        t0 = std::chrono::steady_clock::now();
        run(e, 48000, 512);
        t1 = std::chrono::steady_clock::now();
        std::printf("8 notes of GAIA TRANCE LEAD: %.3f x real time\n", std::chrono::duration<double>(t1 - t0).count());
    }

    /* MPE: a note's own bend and slide (on its channel) move that note only; another channel leaves it alone; with
       MPE off a bend on any channel moves every note, as before */
    {
        auto render = [&](bool mpe, int bendCh, int slideCh) {
            auto ep = std::make_unique<Engine>();
            Engine &e = *ep;
            e.prepare(48000.0); e.setPatch(legacy(0)); e.host(false, 0.0, 120.0, false);
            e.setMpe(mpe);
            e.noteChannel(3);
            e.noteOn(60, 0.8f);
            e.noteChannel(0);
            if (bendCh) e.mpeBend(bendCh, 0.5f);
            if (slideCh) e.mpeSlide(slideCh, 1.0f);
            std::vector<float> L(24000), R(24000);
            for (int i = 0; i < 24000; i += 256) e.render(L.data() + i, R.data() + i, std::min(256, 24000 - i));
            return L;
        };
        auto diff = [](const std::vector<float> &a, const std::vector<float> &b) {
            double d = 0;
            for (size_t i = 0; i < a.size(); i++) d += std::fabs((double)a[i] - b[i]);
            return d;
        };
        auto plain = render(true, 0, 0);
        double other = diff(plain, render(true, 2, 0)) + diff(plain, render(true, 0, 2));
        double own = diff(plain, render(true, 3, 0)), slide = diff(plain, render(true, 0, 3));
        double off = diff(render(false, 0, 0), render(false, 2, 0));
        std::printf("  MPE: own bend %.2f, own slide %.2f, other channel %.6f, MPE off %.2f\n", own, slide, other, off);
        CHECK(other < 1e-6, "MPE: bend/slide on another channel moved the note (%.6f)", other);
        CHECK(own > 1.0, "MPE: the note's own bend did nothing (%.3f)", own);
        CHECK(slide > 0.1, "MPE: the note's own slide did nothing (%.3f)", slide);
        CHECK(off > 1.0, "MPE off: a bend should move every note (%.3f)", off);
    }
    /* VCM: off = the sound as before; on = the voices differ, and the same voice sounds the same again */
    {
        auto grab = [](float amt) {
            auto w = std::make_unique<Engine>();
            w->prepare(48000.0);
            w->setVcm(amt);
            w->setPatch(legacy(0));
            w->host(false, 0.0, 120.0, false);
            w->noteOn(60, 0.8f);
            w->noteOn(64, 0.8f);
            w->noteOn(67, 0.8f);
            std::vector<float> L(24000), R(24000);
            for (int i = 0; i < 24000; i += 256) w->render(L.data() + i, R.data() + i, std::min(256, 24000 - i));
            return L;
        };
        auto a = grab(0.0f), b = grab(1.0f), c = grab(1.0f);
        double d1 = 0, d2 = 0;
        for (size_t i = 0; i < a.size(); i++) { d1 += std::fabs(a[i] - b[i]); d2 += std::fabs(b[i] - c[i]); }
        std::printf("  VCM: off vs on %.3f, on vs on again %.6f\n", d1, d2);
        CHECK(d1 > 0.5, "VCM on must change the sound");
        CHECK(d2 == 0.0, "VCM must be repeatable");
    }
    std::printf(fails ? "%d FAILED\n" : "all passed\n", fails);
    /* a patch change while keys are held: letting go ends every note (Phillix, Discord) */
    e.prepare(48000.0);
    for (int k = 0; k < NLEGACY; k++) {
        e.panic();
        e.setPatch(legacy(k));
        e.host(false, 0.0, 120.0, false);
        e.noteOn(60, 0.8f);
        e.noteOn(64, 0.8f);
        run(e, 4800);
        e.setPatch(legacy((k + 1) % NLEGACY));
        run(e, 2400);
        e.noteOff(60);
        e.noteOff(64);
        run(e, 48000 * 12);
        CHECK(e.voicesSounding() == 0, "patch %d -> %d while held: %d voices still sound", k, (k + 1) % NLEGACY, e.voicesSounding());
    }

    /* the amp envelope's RELEASE all the way up: the note still sounds a second after the key (a release cut short
       was a bug in SUPER GEMEIN - this keeps it from coming back) */
    {
        Engine e;
        e.prepare(44100.0);
        Patch p;
        patchInit(p);
        for (int t = 0; t < 3; t++) { p.tone[t][T_AENV_S] = 127; p.tone[t][T_AENV_R] = 127; }
        e.setPatch(p);
        run(e, 4410);
        e.noteOn(60, 0.8f);
        run(e, 22050);
        e.noteOff(60);
        run(e, 44100);                                   /* one second after the key */
        Stats a = run(e, 4410);
        std::printf("  release max: rms %.4f a second after the key\n", a.rms);
        CHECK(a.rms > 0.001, "amp RELEASE at max: silent a second after the key (%.5f)", a.rms);
    }
#define PSET(p_, k_, v_) ((k_) < 3 * NTONE ? (p_).tone[(k_) / NTONE][(k_) % NTONE] : (p_).com[(k_) - 3 * NTONE]) = (int16_t)(v_)
#define ESET(e_, k_, v_) (e_).setParam(k_, v_)
#define NON(n_) e.noteOn(n_, 0.9f)
#define FACTI(i) legacy(i)

    /* crackle and NaN check (as pluginval does): every parameter at random, programs and automation; a NaN fails */
    {
        uint32_t seed = 0x1234567u;
        auto rnd = [&seed](int lo, int hi) { seed = seed * 1664525u + 1013904223u; return lo + (int)((seed >> 8) % (uint32_t)(hi - lo + 1)); };
        int nanAt = -1;
        std::vector<float> L(64), R(64);
        for (int it = 0; it < 120; it++) {
            Engine e;
            e.prepare(48000.0);
            Patch p = FACTI(it % NLEGACY);
            if (it >= 30)
                for (int k = 0; k < NPATCH; k++) PSET(p, k, rnd(pdefq(k).lo, pdefq(k).hi));
            e.setPatch(p);
            NON(48); NON(55); NON(60); NON(64);
            for (int b = 0; b < 48000 / 64; b++) {
                if (b > 100 && (b % 4) == 0) { int k = rnd(0, NPATCH - 1); ESET(e, k, rnd(pdefq(k).lo, pdefq(k).hi)); }
                e.render(L.data(), R.data(), 64);
                for (int i = 0; i < 64; i++)
                    if ((!std::isfinite(L[i]) || !std::isfinite(R[i])) && nanAt < 0) nanAt = it;
            }
        }
        CHECK(nanAt < 0, "fuzz: NaN or infinity (run %d)", nanAt);
    }
    /* clicks: a switch while a chord sounds (a wave, the effect on/off, its type, a cutoff jump). Measured as the
       hiss of the change (the 2nd difference's energy in 1.3 ms windows) in its first 15 ms against the sound's
       usual (the brighter of before and after: a glide from one to the other is no click) - a click is a burst */
    {
        struct Ev { const char *what; int p, from, to; };
        const Ev evs[] = {
            {"DIST ON", comIdx(C_DIST), 0, 1}, {"DIST DRIVE", comIdx(C_DIST_DRIVE), 0, 127}, {"FUZZ DRIVE", comIdx(C_FUZZ_DRIVE), 0, 127},
            {"WAVE", toneIdx(0, T_WAVE), 0, 2}, {"FX ON", comIdx(C_MODFX), 0, 1}, {"FX OFF", comIdx(C_MODFX), 1, 0},
                          {"FX TYPE", comIdx(C_MODFX), 1, 2}, {"CUTOFF jump", toneIdx(0, T_CUTOFF), 127, 60},
                          {"DELAY ON", comIdx(C_DELAY), 0, 1}, {"DELAY OFF", comIdx(C_DELAY), 1, 0}, {"REVERB ON", comIdx(C_REVERB), 0, 1},
                          {"REVERB OFF", comIdx(C_REVERB), 1, 0}, {"EFFECTS OFF", comIdx(C_FX_ON), 1, 0}};
        float worst = 0.0f;
        const char *worstWhat = "";
        for (const auto &ev : evs) {
            Engine e;
            e.prepare(48000.0);
            Patch p = FACTI(0);
            if (ev.p == comIdx(C_MODFX)) PSET(p, comIdx(C_MODFX), 1);
            if (ev.p == comIdx(C_MODFX) || ev.p == comIdx(C_MODFX)) { PSET(p, comIdx(C_FL_LEVEL), 110); PSET(p, comIdx(C_MODFX), 1); }
            if (ev.p == comIdx(C_MODFX)) PSET(p, comIdx(C_MODFX), ev.from);
            PSET(p, ev.p, ev.from);
            e.setPatch(p);
            NON(48); NON(55); NON(60);
            std::vector<float> L(48000), R(48000);
            const int W = 64;
            auto hf = [&](int w) { double s = 0; for (int i = w * W + 2; i < (w + 1) * W; i++) { float a = L[i] - 2 * L[i - 1] + L[i - 2], b = R[i] - 2 * R[i - 1] + R[i - 2]; s += a * a + b * b; } return s; };
            e.render(L.data(), R.data(), 24000);
            e.render(L.data(), R.data(), 1777);    /* (off the half second: not where an echo of the first notes lands) */
            std::vector<double> before;
            for (int w = 0; w < 1777 / W; w++) before.push_back(hf(w));
            std::nth_element(before.begin(), before.begin() + before.size() / 2, before.end());
            ESET(e, ev.p, ev.to);
            e.render(L.data(), R.data(), 4800);
            double burst = 0;
            for (int w = 0; w < 720 / W + 1; w++) burst = std::max(burst, hf(w));
            std::vector<double> later;
            for (int w = 1440 / W; w < 3840 / W; w++) later.push_back(hf(w));
            std::nth_element(later.begin(), later.begin() + later.size() / 2, later.end());
            double usual = std::max(later[later.size() / 2], before[before.size() / 2]) + 1e-9;
            float ratio = (float)(burst / usual);
            std::printf("  click %-12s %.1f x\n", ev.what, ratio);
            if (ratio > worst) { worst = ratio; worstWhat = ev.what; }
        }
        std::printf("  clicks: worst %s %.1f x the sound's usual hiss\n", worstWhat, worst);
        CHECK(worst < 20.0f, "a click: %s, %.1f x the sound's usual hiss", worstWhat, worst);
    }
#undef PSET
#undef ESET
#undef NON
#undef FACTI
    /* LOW SPLIT: the point C3 by default; under it one bass voice (last key wins), over it the poly voices */
    {
        Engine e;
        Patch p;
        patchInit(p);
        CHECK(p.com[C_SPLIT_PT] == 60 && p.com[C_SPLIT] == 0, "low split: default point %d (C3 = 60), on %d", p.com[C_SPLIT_PT], p.com[C_SPLIT]);
        p.com[C_SPLIT] = 1;
        e.prepare(48000.0);
        e.setPatch(p);
        e.noteOn(40, 1.0f);
        e.noteOn(43, 1.0f);
        e.noteOn(72, 1.0f);
        e.noteOn(76, 1.0f);
        Stats s = run(e, 4800, 100);
        CHECK(e.voicesSounding() == 3, "low split: 2 keys under the split, 2 over: %d voices (want the bass + 2)", e.voicesSounding());
        e.noteOff(43);
        run(e, 4800, 100);
        CHECK(e.voicesSounding() == 3, "low split: the bass back to the key still held");
        e.noteOff(40);
        e.noteOff(72);
        e.noteOff(76);
        run(e, 96000, 100);
        CHECK(s.finite && s.rms > 0.003f && e.voicesSounding() == 0, "low split: rms %.4f, %d voices left", s.rms, e.voicesSounding());
    }
    /* PUMP: the sound ducks on the beat and comes back */
    {
        Engine e, f;
        Patch p;
        patchInit(p);
        p.com[C_TEMPO] = 120;
        e.prepare(48000.0);
        f.prepare(48000.0);
        e.setPatch(p);
        p.com[C_PUMP] = 1;
        p.com[C_PUMP_DEPTH] = 127;
        f.setPatch(p);
        e.host(false, 0.0, 120.0, false);
        f.host(false, 0.0, 120.0, false);
        e.noteOn(60, 1.0f);
        f.noteOn(60, 1.0f);
        run(e, 2400, 100);
        run(f, 2400, 100);
        Stats a = run(e, 2400, 100), b = run(f, 2400, 100);    /* (early in the beat: ducked) */
        CHECK(b.finite && b.rms < a.rms * 0.6f, "pump: %.4f ducked against %.4f", b.rms, a.rms);
    }
    return fails ? 1 : 0;
}
