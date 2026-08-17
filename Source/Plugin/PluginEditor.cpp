#include "PluginEditor.h"
#include "PluginProcessor.h"

LoogSynthEditor::LoogSynthEditor(LoogSynthProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    setSize(900, 520);
    setResizable(true, true);
    setResizeLimits(720, 416, 1800, 1040);

    auto& apvts = processorRef.apvts;

    auto setupSectionLabel = [&](juce::Label& lbl, const juce::String& text)
    {
        lbl.setText(text, juce::dontSendNotification);
        lbl.setFont(juce::Font(14.0f, juce::Font::bold));
        lbl.setColour(juce::Label::textColourId, juce::Colour(0xFFE94560));
        lbl.setJustificationType(juce::Justification::centredLeft);
        addAndMakeVisible(lbl);
    };

    setupSectionLabel(fmSectionLabel, "FM OSCILLATOR");
    setupSectionLabel(filterSectionLabel, "FILTER");
    setupSectionLabel(envelopeSectionLabel, "ENVELOPE");
    setupSectionLabel(outputSectionLabel, "OUTPUT");

    // FM controls
    auto setupKnob = [&](juce::Slider& slider, juce::Label& label, const juce::String& text,
                         const juce::String& paramId)
    {
        slider.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 16);
        slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFE94560));
        slider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xFF3D3D50));
        slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xFFEAEAEA));
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xFFEAEAEA));
        slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xFF2C2C3E));
        slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xFF3D3D50));
        addAndMakeVisible(slider);

        label.setText(text, juce::dontSendNotification);
        label.setFont(juce::Font(10.0f));
        label.setColour(juce::Label::textColourId, juce::Colour(0xFF8B8B8B));
        label.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(label);
    };

    setupKnob(fmDepthSlider, fmDepthLabel, "FM Depth", "op1_level");
    fmDepthAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "op1_level", fmDepthSlider);

    setupKnob(op1RatioSlider, op1RatioLabel, "OP1 Ratio", "op1_ratio");
    op1RatioAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "op1_ratio", op1RatioSlider);

    setupKnob(op1LevelSlider, op1LevelLabel, "OP1 Level", "op1_level");
    op1LevelAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "op1_level", op1LevelSlider);

    setupKnob(op2RatioSlider, op2RatioLabel, "OP2 Ratio", "op2_ratio");
    op2RatioAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "op2_ratio", op2RatioSlider);

    setupKnob(op2LevelSlider, op2LevelLabel, "OP2 Level", "op2_level");
    op2LevelAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "op2_level", op2LevelSlider);

    algorithmBox.addItemList({"1: Serial", "2: Parallel", "3: Feedback", "4: Tree", "5: Dual Pairs", "6: All Parallel"}, 1);
    algorithmLabel.setText("Algorithm", juce::dontSendNotification);
    algorithmLabel.setFont(juce::Font(11.0f));
    algorithmLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF8B8B8B));
    addAndMakeVisible(algorithmBox);
    addAndMakeVisible(algorithmLabel);
    algorithmAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, "algorithm", algorithmBox);

    // Filter controls
    setupKnob(cutoffSlider, cutoffLabel, "Cutoff", "filter_cutoff");
    cutoffAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "filter_cutoff", cutoffSlider);

    setupKnob(resonanceSlider, resonanceLabel, "Resonance", "filter_resonance");
    resonanceAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "filter_resonance", resonanceSlider);

    setupKnob(filterOverdriveSlider, filterOverdriveLabel, "Drive", "filter_overdrive");
    filterOverdriveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "filter_overdrive", filterOverdriveSlider);

    // Amp Envelope controls
    setupKnob(ampAttackSlider, ampAttackLabel, "Attack", "amp_attack");
    ampAttackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_attack", ampAttackSlider);

    setupKnob(ampDecaySlider, ampDecayLabel, "Decay", "amp_decay");
    ampDecayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_decay", ampDecaySlider);

    setupKnob(ampSustainSlider, ampSustainLabel, "Sustain", "amp_sustain");
    ampSustainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_sustain", ampSustainSlider);

    setupKnob(ampReleaseSlider, ampReleaseLabel, "Release", "amp_release");
    ampReleaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_release", ampReleaseSlider);

    // Output controls
    setupKnob(volumeSlider, volumeLabel, "Volume", "volume");
    volumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "volume", volumeSlider);

    setupKnob(panSlider, panLabel, "Pan", "pan");
    panAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "pan", panSlider);
}

LoogSynthEditor::~LoogSynthEditor() {}

void LoogSynthEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xFF1A1A2E));

    auto bounds = getLocalBounds();

    // Section dividers
    g.setColour(juce::Colour(0xFF0F3460));
    g.drawLine(200.0f, 50.0f, 200.0f, (float)bounds.getHeight() - 10, 1.0f);
    g.drawLine(380.0f, 50.0f, 380.0f, (float)bounds.getHeight() - 10, 1.0f);
    g.drawLine(640.0f, 50.0f, 640.0f, (float)bounds.getHeight() - 10, 1.0f);

    // Title
    g.setColour(juce::Colour(0xFFEAEAEA));
    g.setFont(juce::Font(20.0f, juce::Font::bold));
    g.drawText("LOOGSYNTH", 15, 8, 200, 30, juce::Justification::centredLeft);
}

void LoogSynthEditor::resized()
{
    const int knobSize = 56;
    const int largeKnobSize = 72;
    const int labelH = 16;

    auto placeKnob = [&](juce::Slider& slider, juce::Label& label, int x, int y, int size)
    {
        slider.setBounds(x, y, size, size);
        label.setBounds(x, y + size + 2, size, labelH);
    };

    // FM Section
    fmSectionLabel.setBounds(10, 40, 180, 20);
    algorithmLabel.setBounds(10, 62, 80, 16);
    algorithmBox.setBounds(10, 78, 180, 24);

    placeKnob(op1RatioSlider, op1RatioLabel, 15, 115, knobSize);
    placeKnob(op1LevelSlider, op1LevelLabel, 80, 115, knobSize);
    placeKnob(op2RatioSlider, op2RatioLabel, 15, 205, knobSize);
    placeKnob(op2LevelSlider, op2LevelLabel, 80, 205, knobSize);
    placeKnob(fmDepthSlider, fmDepthLabel, 45, 300, largeKnobSize);

    // Filter Section
    filterSectionLabel.setBounds(210, 40, 160, 20);
    placeKnob(cutoffSlider, cutoffLabel, 240, 100, largeKnobSize);
    placeKnob(resonanceSlider, resonanceLabel, 240, 210, knobSize);
    placeKnob(filterOverdriveSlider, filterOverdriveLabel, 320, 210, knobSize);

    // Envelope Section
    envelopeSectionLabel.setBounds(390, 40, 240, 20);
    placeKnob(ampAttackSlider, ampAttackLabel, 400, 100, knobSize);
    placeKnob(ampDecaySlider, ampDecayLabel, 470, 100, knobSize);
    placeKnob(ampSustainSlider, ampSustainLabel, 540, 100, knobSize);
    placeKnob(ampReleaseSlider, ampReleaseLabel, 470, 200, knobSize);

    // Output Section
    outputSectionLabel.setBounds(650, 40, 240, 20);
    placeKnob(volumeSlider, volumeLabel, 680, 100, knobSize);
    placeKnob(panSlider, panLabel, 760, 100, knobSize);
}
