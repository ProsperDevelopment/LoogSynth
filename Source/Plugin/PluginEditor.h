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
    juce::Label fmSectionLabel, filterSectionLabel, envelopeSectionLabel, outputSectionLabel;

    // FM Oscillator controls
    juce::Slider fmDepthSlider;
    juce::Label fmDepthLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> fmDepthAttachment;

    juce::Slider op1RatioSlider;
    juce::Label op1RatioLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> op1RatioAttachment;

    juce::Slider op1LevelSlider;
    juce::Label op1LevelLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> op1LevelAttachment;

    juce::Slider op2RatioSlider;
    juce::Label op2RatioLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> op2RatioAttachment;

    juce::Slider op2LevelSlider;
    juce::Label op2LevelLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> op2LevelAttachment;

    juce::ComboBox algorithmBox;
    juce::Label algorithmLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> algorithmAttachment;

    // Filter controls
    juce::Slider cutoffSlider;
    juce::Label cutoffLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> cutoffAttachment;

    juce::Slider resonanceSlider;
    juce::Label resonanceLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> resonanceAttachment;

    juce::Slider filterOverdriveSlider;
    juce::Label filterOverdriveLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> filterOverdriveAttachment;

    // Amp Envelope controls
    juce::Slider ampAttackSlider;
    juce::Label ampAttackLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ampAttackAttachment;

    juce::Slider ampDecaySlider;
    juce::Label ampDecayLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ampDecayAttachment;

    juce::Slider ampSustainSlider;
    juce::Label ampSustainLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ampSustainAttachment;

    juce::Slider ampReleaseSlider;
    juce::Label ampReleaseLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ampReleaseAttachment;

    // Output controls
    juce::Slider volumeSlider;
    juce::Label volumeLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> volumeAttachment;

    juce::Slider panSlider;
    juce::Label panLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> panAttachment;

    void setupRotarySlider(juce::Slider& slider, juce::Label& label, const juce::String& text,
                           const juce::String& paramId);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LoogSynthEditor)
};
