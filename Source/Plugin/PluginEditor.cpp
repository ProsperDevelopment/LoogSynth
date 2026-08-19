#include "PluginEditor.h"
#include "PluginProcessor.h"
#include <BinaryData.h>

LoogSynthEditor::LoogSynthEditor(LoogSynthProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    setSize(900, 520);
    setResizable(true, true);
    setResizeLimits(720, 416, 1800, 1040);

    auto& apvts = processorRef.apvts;

    // ── Section headers ─────────────────────────────────────────────────────
    auto setupSectionLabel = [&](juce::Label& lbl, const juce::String& text)
    {
        lbl.setText(text, juce::dontSendNotification);
        lbl.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
        lbl.setColour(juce::Label::textColourId, juce::Colour(0xFFE94560));
        lbl.setJustificationType(juce::Justification::centredLeft);
        addAndMakeVisible(lbl);
    };

    setupSectionLabel(psgSectionLabel, "YM2149 PSG");
    setupSectionLabel(envelopeSectionLabel, "ENVELOPE");
    setupSectionLabel(controlSectionLabel, "CONTROLS");

    // ── PSG Channel controls ────────────────────────────────────────────────

    // Channel 1
    setupKnob(ch1FreqSlider, ch1FreqLabel, "CH1 Freq");
    setupKnob(ch1VolSlider, ch1VolLabel, "CH1 Vol");

    // Channel 2
    setupKnob(ch2FreqSlider, ch2FreqLabel, "CH2 Freq");
    setupKnob(ch2VolSlider, ch2VolLabel, "CH2 Vol");

    // Channel 3
    setupKnob(ch3FreqSlider, ch3FreqLabel, "CH3 Freq");
    setupKnob(ch3VolSlider, ch3VolLabel, "CH3 Vol");

    // Noise
    setupKnob(noisePeriodSlider, noisePeriodLabel, "Noise");

    noiseEnableButton.setColour(juce::ToggleButton::textColourId, juce::Colour(0xFFEAEAEA));
    noiseEnableButton.setColour(juce::ToggleButton::tickColourId, juce::Colour(0xFFE94560));
    noiseEnableLabel.setText("Noise On", juce::dontSendNotification);
    noiseEnableLabel.setFont(juce::Font(juce::FontOptions(9.0f)));
    noiseEnableLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF8B8B8B));
    addAndMakeVisible(noiseEnableButton);
    addAndMakeVisible(noiseEnableLabel);

    // ── Envelope ────────────────────────────────────────────────────────────
    setupKnob(ampAttackSlider, ampAttackLabel, "Attack", "amp_attack");
    ampAttackAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_attack", ampAttackSlider);

    setupKnob(ampDecaySlider, ampDecayLabel, "Decay", "amp_decay");
    ampDecayAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_decay", ampDecaySlider);

    setupKnob(ampSustainSlider, ampSustainLabel, "Sustain", "amp_sustain");
    ampSustainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_sustain", ampSustainSlider);

    setupKnob(ampReleaseSlider, ampReleaseLabel, "Release", "amp_release");
    ampReleaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_release", ampReleaseSlider);

    // ── Controls ────────────────────────────────────────────────────────────
    setupKnob(transposeSlider, transposeLabel, "Transp", "transpose");
    transposeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "transpose", transposeSlider);

    setupKnob(octaveSlider, octaveLabel, "Octave", "octave");
    octaveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "octave", octaveSlider);

    setupKnob(volumeSlider, volumeLabel, "Volume", "volume");
    volumeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "volume", volumeSlider);

    setupKnob(panSlider, panLabel, "Pan", "pan");
    panAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "pan", panSlider);

    // Algorithm selector
    algorithmBox.addItemList({"PSG Mono", "PSG 3-Ch", "PSG + Noise"}, 1);
    algorithmLabel.setText("Mode", juce::dontSendNotification);
    algorithmLabel.setFont(juce::Font(juce::FontOptions(10.0f)));
    algorithmLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF8B8B8B));
    algorithmLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(algorithmBox);
    addAndMakeVisible(algorithmLabel);
    algorithmAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(apvts, "algorithm", algorithmBox);

    // Randomize button
    randomizeButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF533483));
    randomizeButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xFFEAEAEA));
    addAndMakeVisible(randomizeButton);

    // Load background image from BinaryData
    bgImage = juce::ImageCache::getFromMemory(BinaryData::background_jpg, BinaryData::background_jpgSize);
}

LoogSynthEditor::~LoogSynthEditor() {}

void LoogSynthEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xFF1A1A2E));

    auto bounds = getLocalBounds();

    // Draw background image
    if (bgImage.isValid())
    {
        // Draw cropped, slightly tilted in bottom-right
        float imgW = (float)bgImage.getWidth();
        float imgH = (float)bgImage.getHeight();
        float targetW = 400.0f;
        float targetH = targetW * (imgH / imgW);
        float x = (float)bounds.getWidth() - targetW + 50.0f;
        float y = (float)bounds.getHeight() - targetH + 30.0f;

        juce::Graphics::ScopedSaveState state(g);
        g.setOpacity(0.15f); // subtle background
        g.addTransform(juce::AffineTransform::rotation(-0.08f, x + targetW * 0.5f, y + targetH * 0.5f));
        g.drawImageWithin(bgImage, (int)x, (int)y, (int)targetW, (int)targetH,
                          juce::RectanglePlacement::centred);
    }

    // Section dividers
    g.setColour(juce::Colour(0xFF0F3460));
    g.drawLine(320.0f, 50.0f, 320.0f, (float)bounds.getHeight() - 10, 1.0f);
    g.drawLine(620.0f, 50.0f, 620.0f, (float)bounds.getHeight() - 10, 1.0f);

    // Title
    g.setColour(juce::Colour(0xFFEAEAEA));
    g.setFont(juce::Font(juce::FontOptions(20.0f, juce::Font::bold)));
    g.drawText("LOOGSYNTH", 15, 8, 200, 30, juce::Justification::centredLeft);
}

void LoogSynthEditor::resized()
{
    const int knobSize = 52;
    const int largeKnobSize = 64;
    const int labelH = 14;
    const int topY = 55;

    auto placeKnob = [&](juce::Slider& slider, juce::Label& label, int x, int y, int size)
    {
        slider.setBounds(x, y, size, size);
        label.setBounds(x, y + size + 2, size, labelH);
    };

    // ── PSG Section (0-320) ─────────────────────────────────────────────────
    psgSectionLabel.setBounds(10, topY, 150, 20);

    // Channel 1
    placeKnob(ch1FreqSlider, ch1FreqLabel, 15, topY + 30, knobSize);
    placeKnob(ch1VolSlider, ch1VolLabel, 80, topY + 30, knobSize);

    // Channel 2
    placeKnob(ch2FreqSlider, ch2FreqLabel, 15, topY + 110, knobSize);
    placeKnob(ch2VolSlider, ch2VolLabel, 80, topY + 110, knobSize);

    // Channel 3
    placeKnob(ch3FreqSlider, ch3FreqLabel, 15, topY + 190, knobSize);
    placeKnob(ch3VolSlider, ch3VolLabel, 80, topY + 190, knobSize);

    // Noise
    placeKnob(noisePeriodSlider, noisePeriodLabel, 200, topY + 30, knobSize);
    noiseEnableButton.setBounds(200, topY + 110, 80, 24);
    noiseEnableLabel.setBounds(200, topY + 134, 80, 14);

    // ── Envelope Section (320-620) ──────────────────────────────────────────
    envelopeSectionLabel.setBounds(330, topY, 150, 20);

    placeKnob(ampAttackSlider, ampAttackLabel, 340, topY + 30, knobSize);
    placeKnob(ampDecaySlider, ampDecayLabel, 410, topY + 30, knobSize);
    placeKnob(ampSustainSlider, ampSustainLabel, 480, topY + 30, knobSize);
    placeKnob(ampReleaseSlider, ampReleaseLabel, 550, topY + 30, knobSize);

    // Mode selector
    algorithmLabel.setBounds(340, topY + 110, 80, 14);
    algorithmBox.setBounds(340, topY + 125, 120, 22);
    randomizeButton.setBounds(470, topY + 125, 60, 22);

    // ── Controls Section (620+) ─────────────────────────────────────────────
    controlSectionLabel.setBounds(630, topY, 150, 20);

    placeKnob(transposeSlider, transposeLabel, 640, topY + 30, knobSize);
    placeKnob(octaveSlider, octaveLabel, 710, topY + 30, knobSize);
    placeKnob(volumeSlider, volumeLabel, 780, topY + 30, knobSize);
    placeKnob(panSlider, panLabel, 640, topY + 110, knobSize);
}

void LoogSynthEditor::setupKnob(juce::Slider& slider, juce::Label& label, const juce::String& text,
                                 const juce::String& paramId)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 14);
    slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFE94560));
    slider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xFF3D3D50));
    slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xFFEAEAEA));
    slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xFFEAEAEA));
    slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xFF2C2C3E));
    slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xFF3D3D50));
    addAndMakeVisible(slider);

    label.setText(text, juce::dontSendNotification);
    label.setFont(juce::Font(juce::FontOptions(9.0f)));
    label.setColour(juce::Label::textColourId, juce::Colour(0xFF8B8B8B));
    label.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(label);

    if (!paramId.isEmpty())
    {
        auto* attachment = new juce::AudioProcessorValueTreeState::SliderAttachment(processorRef.apvts, paramId, slider);
        (void)attachment;
    }
}
