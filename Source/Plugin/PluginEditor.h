#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

class LoogSynthProcessor;

class LoogSynthEditor : public juce::AudioProcessorEditor
{
public:
    LoogSynthEditor(LoogSynthProcessor&);
    ~LoogSynthEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    LoogSynthProcessor& processorRef;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LoogSynthEditor)
};
