/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (GALA SH-1T) */
/* The look of a GAIA SH-01, made new: a white body round a charcoal panel, the sections framed in their colours (the
 * LFO blue, OSC / FILTER / AMP amber, the TRANCE GATE cyan), black knobs with a white line, long faders with black
 * caps, light grey rubber buttons that light red, green, amber or cyan, small LEDs. The fonts are embedded (Fira
 * Sans, Anonymous Pro: SIL OFL, fonts/). */
#pragma once
#include <juce_audio_utils/juce_audio_utils.h>

namespace glui
{
namespace col
{
/* (facelift 12.12.2026: one light for everything that glows - cyan; the frames and the print in quiet greys, as on
   the original) */
const juce::Colour body{0xff17181b}, panel{0xff24262a}, panelDark{0xff1b1c1f}, section{0xff2c323b}, legend{0xffe9ebee},
    dim{0xff9aa0a8}, frame{0xff5b6067}, amber{0xffc3c7cd}, blue{0xffc3c7cd}, glow{0xff2ee6ff}, cyan{0xff2ee6ff},
    red{0xff2ee6ff}, green{0xff2ee6ff}, orange{0xff2ee6ff}, lcdBg{0xff0b1016}, lcd{0xff9fe7ff}, lcdDim{0xff3e6a7c};
}

/* the sections' print colours, as on the original's panel (muted, so the cyan light stays the only bright one) */
namespace sec
{
const juce::Colour grey{0xff8d939b}, blue{0xff5f8fc4}, orange{0xffc98a4a}, red{0xffc2605a}, green{0xff7fa760},
    cyan{0xff4fb8c6}, yellow{0xffc9b25a}, pink{0xffbd6f9a};
}

enum class Face { label, title, logo, mono };

/* the fonts and the tag: they live while an editor is open (a SharedResourcePointer in each) */
struct UiResources
{
    UiResources() = default;
    ~UiResources();
};
juce::Font font(Face f, float height);

class Look : public juce::LookAndFeel_V4
{
public:
    Look();
    juce::Typeface::Ptr getTypefaceForFont(const juce::Font &) override;
    juce::Font getPopupMenuFont() override { return font(Face::label, 16.0f); }
    void drawPopupMenuBackground(juce::Graphics &, int w, int h) override;
};

void drawBody(juce::Graphics &, juce::Rectangle<float> r);          /* the white body and the charcoal panel in it */
void drawSection(juce::Graphics &, juce::Rectangle<float> r, const juce::String &title, juce::Colour accent);
void drawLegend(juce::Graphics &, const juce::String &, juce::Rectangle<float>, float size = 13.0f,
                juce::Colour c = col::legend, juce::Justification j = juce::Justification::centred);
/* a knob in r (square): pos 0..1; bipolar: a centre mark */
void drawKnob(juce::Graphics &, juce::Rectangle<float> r, float pos, bool bipolar, int seed = 0);
/* a fader: its slot and scale in r, the cap at pos 0..1. seed: this fader's own small faults (the cap a little off
 * centre or askew, its white line higher or lower, shorter, worn; the scale printed a hair off) */
void drawFader(juce::Graphics &, juce::Rectangle<float> r, float pos, bool bipolar, int seed = 0);
/* a rubber button, lit in a colour (transparent: dark) */
void drawButton(juce::Graphics &, juce::Rectangle<float> r, juce::Colour lit, bool down, bool over, int seed = 0);
/* the surface you would feel under a finger, lit from the top left, over a region in device pixels (no transform):
 * kind 0 the panel's stippled paint, 1 the body's orange-peel lacquer; sc: the pixels a panel unit */
void drawSurface(juce::Graphics &, const juce::Path &deviceRegion, int kind, float sc, float strength);
void drawLed(juce::Graphics &, juce::Point<float> c, float size, juce::Colour colour, float level);
void drawTag(juce::Graphics &, juce::Rectangle<float> r);
/* a relic job, on the body and the panel (under the controls): checked lacquer, worn through at the edges, the paint
 * polished thin where hands rest, the frames' paint chipped, the print rubbed where fingers went (worn: those legends) */
void drawAgingUnder(juce::Graphics &, juce::Rectangle<float> r, const std::vector<juce::Rectangle<float>> &worn,
                    const std::vector<juce::Rectangle<float>> &frames);
/* ... and over everything (a warm tone, fine scratch clusters, a few dings): drawn once into an image */
void drawAgingOver(juce::Graphics &, juce::Rectangle<float> r);
void drawScrew(juce::Graphics &, juce::Point<float> c, float r, int seed);
} // namespace glui
