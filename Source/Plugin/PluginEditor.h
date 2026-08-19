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

    // Section labels
    juce::Label psgSectionLabel, envelopeSectionLabel, controlSectionLabel;

    // ── PSG Controls (YM2149 channels) ──────────────────────────────────────
    // Channel 1
    juce::Slider ch1FreqSlider, ch1VolSlider;
    juce::Label ch1FreqLabel, ch1VolLabel;

    // Channel 2
    juce::Slider ch2FreqSlider, ch2VolSlider;
    juce::Label ch2FreqLabel, ch2VolLabel;

    // Channel 3
    juce::Slider ch3FreqSlider, ch3VolSlider;
    juce::Label ch3FreqLabel, ch3VolLabel;

    // Noise
    juce::Slider noisePeriodSlider;
    juce::Label noisePeriodLabel;
    juce::ToggleButton noiseEnableButton;
    juce::Label noiseEnableLabel;

    // ── Envelope ────────────────────────────────────────────────────────────
    juce::Slider envRateSlider, ampAttackSlider, ampDecaySlider, ampSustainSlider, ampReleaseSlider;
    juce::Label envRateLabel, ampAttackLabel, ampDecayLabel, ampSustainLabel, ampReleaseLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> envRateAttachment, ampAttackAttachment, ampDecayAttachment, ampSustainAttachment, ampReleaseAttachment;

    // ── Controls ────────────────────────────────────────────────────────────
    juce::Slider transposeSlider, octaveSlider, volumeSlider, panSlider;
    juce::Label transposeLabel, octaveLabel, volumeLabel, panLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> transposeAttachment, octaveAttachment, volumeAttachment, panAttachment;

    juce::ComboBox algorithmBox;
    juce::Label algorithmLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> algorithmAttachment;

    juce::TextButton randomizeButton{"RND"};

    juce::Image bgImage;

    void setupKnob(juce::Slider& slider, juce::Label& label, const juce::String& text,
                   const juce::String& paramId = "");

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LoogSynthEditor)
};
