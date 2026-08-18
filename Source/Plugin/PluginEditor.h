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
    juce::Label editSectionLabel, controlSectionLabel;

    // ── Edit Parameters ─────────────────────────────────────────────────────
    // Modulator envelope
    juce::Slider modAttackSlider, modDecaySlider;
    juce::Label modAttackLabel, modDecayLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> modAttackAttachment, modDecayAttachment;

    // Carrier envelope
    juce::Slider carAttackSlider, carDecaySlider;
    juce::Label carAttackLabel, carDecayLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> carAttackAttachment, carDecayAttachment;

    // LFO
    juce::Slider lfoRateSlider, lfoPDepthSlider;
    juce::Label lfoRateLabel, lfoPDepthLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> lfoRateAttachment, lfoPDepthAttachment;

    // Algorithm
    juce::ComboBox algorithmBox;
    juce::Label algorithmLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> algorithmAttachment;

    // Randomize
    juce::TextButton randomizeButton{"RND"};

    // ── Controls ────────────────────────────────────────────────────────────
    juce::Slider transposeSlider, velocitySlider, octaveSlider;
    juce::Label transposeLabel, velocityLabel, octaveLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> transposeAttachment, velocityAttachment, octaveAttachment;

    juce::ComboBox arpTypeBox, arpDivBox;
    juce::Label arpTypeLabel, arpDivLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> arpTypeAttachment, arpDivAttachment;

    juce::Slider chorusMixSlider, reverbMixSlider;
    juce::Label chorusMixLabel, reverbMixLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> chorusMixAttachment, reverbMixAttachment;

    // ── Existing controls (kept) ────────────────────────────────────────────
    juce::Slider fmDepthSlider, volumeSlider, panSlider;
    juce::Label fmDepthLabel, volumeLabel, panLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> fmDepthAttachment, volumeAttachment, panAttachment;

    juce::Slider cutoffSlider, resonanceSlider, filterOverdriveSlider;
    juce::Label cutoffLabel, resonanceLabel, filterOverdriveLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> cutoffAttachment, resonanceAttachment, filterOverdriveAttachment;

    juce::Slider ampAttackSlider, ampDecaySlider, ampSustainSlider, ampReleaseSlider;
    juce::Label ampAttackLabel, ampDecayLabel, ampSustainLabel, ampReleaseLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ampAttackAttachment, ampDecayAttachment, ampSustainAttachment, ampReleaseAttachment;

    std::unique_ptr<juce::Drawable> logoDrawable;
    juce::Path logoPath;

    void setupKnob(juce::Slider& slider, juce::Label& label, const juce::String& text,
                   const juce::String& paramId);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LoogSynthEditor)
};
