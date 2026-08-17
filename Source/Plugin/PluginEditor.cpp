#include "PluginEditor.h"
#include "PluginProcessor.h"

LoogSynthEditor::LoogSynthEditor(LoogSynthProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    setSize(900, 520);
    setResizable(true, true);
    setResizeLimits(720, 416, 1800, 1040);
}

LoogSynthEditor::~LoogSynthEditor() {}

void LoogSynthEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xFF1A1A2E));
}

void LoogSynthEditor::resized()
{
}
