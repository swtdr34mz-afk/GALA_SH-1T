/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (GALA SH-1T) */
/* A picture of the editor (a PNG), without a window: for checking the panel's drawing; and the processor driven as a
 * host would (a note, its state out and back in).
 *   GalaShot out.png [scale] [patch] */
#include <cstdlib>
#include "PluginProcessor.h"
#include "PluginEditor.h"

int main(int argc, char **argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    juce::String out = argc > 1 ? argv[1] : "shot.png";
    float scale = argc > 2 ? (float)std::atof(argv[2]) : 1.0f;
    int prog = argc > 3 ? std::atoi(argv[3]) : 0;
    auto proc = std::make_unique<GalaProcessor>();
    proc->setCurrentProgram(prog);
    proc->uiScale = 1.0f;
    {
        proc->setPlayConfigDetails(0, 2, 48000.0, 512);
        proc->prepareToPlay(48000.0, 512);
        juce::AudioBuffer<float> buf(2, 512);
        float peak = 0.0f;
        for (int b = 0; b < 200; b++) {
            juce::MidiBuffer m;
            if (b == 2) {
                m.addEvent(juce::MidiMessage::noteOn(1, 60, (juce::uint8)100), 10);
                m.addEvent(juce::MidiMessage::noteOn(1, 64, (juce::uint8)100), 10);
            }
            if (b == 150) {
                m.addEvent(juce::MidiMessage::noteOff(1, 60), 0);
                m.addEvent(juce::MidiMessage::noteOff(1, 64), 0);
            }
            buf.clear();
            proc->processBlock(buf, m);
            peak = juce::jmax(peak, buf.getMagnitude(0, 512));
        }
        juce::MemoryBlock st;
        proc->getStateInformation(st);
        proc->setStateInformation(st.getData(), (int)st.getSize());
        std::printf("processed: peak %.3f, state %d bytes, %d programs\n", peak, (int)st.getSize(), proc->getNumPrograms());
    }
    std::unique_ptr<juce::AudioProcessorEditor> ed(proc->createEditor());
    ed->setSize(GalaPanel::W, GalaPanel::H);
    for (auto *c : ed->getChildren())
        for (auto *k : c->getChildren())
            if (auto *lv = dynamic_cast<GalaPanel::Live *>(k))
                lv->poll();
    if (std::getenv("GALA_NOCLICK") == nullptr) {
        /* a right-click (and a right-drag) on every control: the host's menu, never a new value
           (GALA_NOCLICK=1 skips it, for a clean picture without the popups it opens) */
        std::vector<float> before;
        for (auto *q : proc->getParameters())
            before.push_back(q->getValue());
        int clicked = 0;
        for (auto *c : ed->getChildren())
            for (auto *k : c->getChildren()) {
                if (dynamic_cast<juce::MidiKeyboardComponent *>(k))
                    continue;
                auto mods = juce::ModifierKeys(juce::ModifierKeys::rightButtonModifier);
                auto at = k->getLocalBounds().getCentre().toFloat();
                auto t = juce::Time::getCurrentTime();
                juce::MouseEvent down(juce::Desktop::getInstance().getMainMouseSource(), at, mods, 1.0f, 0, 0, 0, 0, k, k, t, at, t, 1, false);
                juce::MouseEvent drag(juce::Desktop::getInstance().getMainMouseSource(), at.translated(0, -40), mods, 1.0f, 0, 0, 0, 0, k, k, t, at, t, 1, false);
                k->mouseDown(down);
                k->mouseDrag(drag);
                k->mouseUp(drag);
                clicked++;
            }
        int changed = 0;
        auto params = proc->getParameters();
        for (int i = 0; i < params.size(); i++)
            if (params[i]->getValue() != before[(size_t)i]) {
                std::printf("right-click changed %s\n", params[i]->getName(40).toRawUTF8());
                changed++;
            }
        std::printf("right-click on %d controls: %d values changed\n", clicked, changed);
        if (changed)
            return 1;
    }
    auto img = ed->createComponentSnapshot(ed->getLocalBounds(), true, scale);
    juce::File f = juce::File::getCurrentWorkingDirectory().getChildFile(out);
    f.deleteFile();
    juce::FileOutputStream os(f);
    juce::PNGImageFormat().writeImageToStream(img, os);
    std::printf("wrote %s (%d x %d)\n", f.getFullPathName().toRawUTF8(), img.getWidth(), img.getHeight());
    ed.reset();
    return 0;
}
