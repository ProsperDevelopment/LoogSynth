#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <juce_dsp/juce_dsp.h>

LoogSynthProcessor::LoogSynthProcessor()
    : AudioProcessor(BusesProperties()
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout())
{
}

LoogSynthProcessor::~LoogSynthProcessor() {}

void LoogSynthProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    synth.prepareToPlay(sampleRate, samplesPerBlock);
}

void LoogSynthProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                       juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    buffer.clear();

    // Process MIDI messages
    for (const auto metadata : midiMessages)
    {
        const auto msg = metadata.getMessage();
        if (msg.isNoteOn())
            synth.noteOn(msg.getNoteNumber(), msg.getFloatVelocity());
        else if (msg.isNoteOff())
            synth.noteOff(msg.getNoteNumber());
    }

    // Update synth parameters from APVTS
    double envRate = 1.0;
    if (auto* rate = apvts.getRawParameterValue("env_rate"))
        envRate = rate->load();
    if (auto* attack = apvts.getRawParameterValue("amp_attack"))
        synth.setAttack(attack->load() / envRate);
    if (auto* decay = apvts.getRawParameterValue("amp_decay"))
        synth.setDecay(decay->load() / envRate);
    if (auto* sus = apvts.getRawParameterValue("amp_sustain"))
        synth.setSustain(sus->load() / 100.0);
    if (auto* rel = apvts.getRawParameterValue("amp_release"))
        synth.setRelease(rel->load() / envRate);

    // Noise control
    if (auto* noiseVol = apvts.getRawParameterValue("op1_level"))
        synth.setNoiseEnabled(noiseVol->load() > 0.0f);
    if (auto* noiseP = apvts.getRawParameterValue("lfo1_rate"))
        synth.setNoisePeriod((int)(noiseP->load()));

    // Render audio
    int numSamples = buffer.getNumSamples();
    float* leftChannel = buffer.getWritePointer(0);
    float* rightChannel = buffer.getNumChannels() > 1
        ? buffer.getWritePointer(1) : leftChannel;

    for (int i = 0; i < numSamples; ++i)
    {
        float l, r;
        synth.processSample(l, r);
        leftChannel[i] = l;
        rightChannel[i] = r;
    }

    // Apply volume
    float volume = 0.75f;
    if (auto* vol = apvts.getRawParameterValue("volume"))
        volume = vol->load() / 100.0f;
    buffer.applyGain(0, 0, numSamples, volume);
    if (buffer.getNumChannels() > 1)
        buffer.applyGain(1, 0, numSamples, volume);
}

juce::AudioProcessorEditor* LoogSynthProcessor::createEditor()
{
    return new LoogSynthEditor(*this);
}

void LoogSynthProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void LoogSynthProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessorValueTreeState::ParameterLayout
LoogSynthProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    constexpr float timeSkew  = 0.3f;
    constexpr float freqSkew  = 0.3f;
    constexpr float ratioSkew = 0.5f;

    // ── Global ──────────────────────────────────────────────────────────────

    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID{"algorithm", 1}, "Algorithm",
        juce::StringArray{"1: Serial", "2: Parallel Carriers",
                          "3: Feedback Pair", "4: Tree",
                          "5: Dual Pairs", "6: All Parallel"}, 0));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"polyphony", 1}, "Polyphony",
        juce::NormalisableRange<float>(1.0f, 32.0f, 1.0f), 16.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"glide", 1}, "Glide",
        juce::NormalisableRange<float>(0.0f, 5.0f, 0.0f, timeSkew), 0.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"bend_range", 1}, "Bend Range",
        juce::NormalisableRange<float>(0.0f, 24.0f, 1.0f), 2.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"transpose", 1}, "Transpose",
        juce::NormalisableRange<float>(-24.0f, 24.0f, 1.0f), 0.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"volume", 1}, "Volume",
        juce::NormalisableRange<float>(0.0f, 100.0f), 75.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"pan", 1}, "Pan",
        juce::NormalisableRange<float>(-100.0f, 100.0f), 0.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"octave", 1}, "Octave",
        juce::NormalisableRange<float>(-3.0f, 3.0f, 1.0f), 0.0f));

    // ── Arpeggiator ──────────────────────────────────────────────────────────

    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID{"arp_type", 1}, "Arp Type",
        juce::StringArray{"Off", "Up", "Down", "UpDown", "Random"}, 0));

    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID{"arp_div", 1}, "Arp Division",
        juce::StringArray{"1/4", "1/8", "1/8T", "1/16", "1/16T", "1/32"}, 3));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"arp_gate", 1}, "Arp Gate",
        juce::NormalisableRange<float>(10.0f, 100.0f), 70.0f));

    // ── Per-Operator (×4) ──────────────────────────────────────────────────

    const juce::StringArray waveforms{"Sine", "Saw", "Square", "Triangle", "Noise"};

    for (int i = 1; i <= 4; ++i)
    {
        const juce::String id = "op" + juce::String(i);

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_ratio"), "OP" + juce::String(i) + " Ratio",
            juce::NormalisableRange<float>(0.5f, 32.0f, 0.0f, ratioSkew), 1.0f));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_fine"), "OP" + juce::String(i) + " Fine Tune",
            juce::NormalisableRange<float>(-100.0f, 100.0f), 0.0f));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_level"), "OP" + juce::String(i) + " Level",
            juce::NormalisableRange<float>(0.0f, 100.0f), 75.0f));

        layout.add(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID(id + "_waveform"), "OP" + juce::String(i) + " Waveform",
            waveforms, 0));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_velocity_sens"), "OP" + juce::String(i) + " Velocity Sens",
            juce::NormalisableRange<float>(0.0f, 200.0f), 100.0f));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_key_track"), "OP" + juce::String(i) + " Key Track",
            juce::NormalisableRange<float>(-100.0f, 100.0f), 100.0f));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_feedback"), "OP" + juce::String(i) + " Feedback",
            juce::NormalisableRange<float>(0.0f, 100.0f), 0.0f));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_pan"), "OP" + juce::String(i) + " Pan",
            juce::NormalisableRange<float>(-100.0f, 100.0f), 0.0f));
    }

    // ── Per-Operator Envelope (×4) ─────────────────────────────────────────

    const juce::StringArray curveTypes{"Linear", "Exponential", "Logarithmic"};

    for (int i = 1; i <= 4; ++i)
    {
        const juce::String id = "op" + juce::String(i);

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_attack"), "OP" + juce::String(i) + " Attack",
            juce::NormalisableRange<float>(0.0001f, 10.0f, 0.0f, timeSkew), 0.01f));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_decay"), "OP" + juce::String(i) + " Decay",
            juce::NormalisableRange<float>(0.0001f, 10.0f, 0.0f, timeSkew), 0.2f));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_sustain"), "OP" + juce::String(i) + " Sustain",
            juce::NormalisableRange<float>(0.0f, 100.0f), 70.0f));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_release"), "OP" + juce::String(i) + " Release",
            juce::NormalisableRange<float>(0.0001f, 10.0f, 0.0f, timeSkew), 0.1f));

        layout.add(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID(id + "_attack_curve"), "OP" + juce::String(i) + " Attack Curve",
            curveTypes, 0));

        layout.add(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID(id + "_decay_curve"), "OP" + juce::String(i) + " Decay Curve",
            curveTypes, 1));
    }

    // ── Filter ──────────────────────────────────────────────────────────────

    const juce::StringArray filterTypes{"LP 12dB", "LP 24dB", "HP 12dB",
                                        "HP 24dB", "Band-Pass", "Notch"};

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"filter_cutoff", 1}, "Filter Cutoff",
        juce::NormalisableRange<float>(20.0f, 20000.0f, 0.0f, freqSkew), 8000.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"filter_resonance", 1}, "Filter Resonance",
        juce::NormalisableRange<float>(0.0f, 100.0f), 20.0f));

    layout.add(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID{"filter_type", 1}, "Filter Type",
        filterTypes, 0));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"filter_key_track", 1}, "Filter Key Track",
        juce::NormalisableRange<float>(0.0f, 100.0f), 50.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"filter_env_depth", 1}, "Filter Envelope Depth",
        juce::NormalisableRange<float>(-100.0f, 100.0f), 0.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"filter_overdrive", 1}, "Filter Overdrive",
        juce::NormalisableRange<float>(0.0f, 100.0f), 0.0f));

    // Filter envelope

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"filter_attack", 1}, "Filter Attack",
        juce::NormalisableRange<float>(0.0001f, 10.0f, 0.0f, timeSkew), 0.005f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"filter_decay", 1}, "Filter Decay",
        juce::NormalisableRange<float>(0.0001f, 10.0f, 0.0f, timeSkew), 0.3f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"filter_sustain", 1}, "Filter Sustain",
        juce::NormalisableRange<float>(0.0f, 100.0f), 60.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"filter_release", 1}, "Filter Release",
        juce::NormalisableRange<float>(0.0001f, 10.0f, 0.0f, timeSkew), 0.2f));

    // ── Amp Envelope ────────────────────────────────────────────────────────

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"amp_attack", 1}, "Amp Attack",
        juce::NormalisableRange<float>(0.0001f, 10.0f, 0.0f, timeSkew), 0.01f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"amp_decay", 1}, "Amp Decay",
        juce::NormalisableRange<float>(0.0001f, 10.0f, 0.0f, timeSkew), 0.5f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"amp_sustain", 1}, "Amp Sustain",
        juce::NormalisableRange<float>(0.0f, 100.0f), 80.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"amp_release", 1}, "Amp Release",
        juce::NormalisableRange<float>(0.0001f, 10.0f, 0.0f, timeSkew), 0.2f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"env_rate", 1}, "Env Rate",
        juce::NormalisableRange<float>(0.1f, 5.0f, 0.01f), 1.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"amp_velocity_to_amp", 1}, "Velocity to Amp",
        juce::NormalisableRange<float>(0.0f, 200.0f), 100.0f));

    // ── Effects ─────────────────────────────────────────────────────────────

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"chorus_rate", 1}, "Chorus Rate",
        juce::NormalisableRange<float>(0.1f, 10.0f), 1.5f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"chorus_depth", 1}, "Chorus Depth",
        juce::NormalisableRange<float>(0.0f, 100.0f), 30.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"chorus_mix", 1}, "Chorus Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f), 20.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"delay_time", 1}, "Delay Time",
        juce::NormalisableRange<float>(0.001f, 2.0f, 0.0f, timeSkew), 0.25f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"delay_feedback", 1}, "Delay Feedback",
        juce::NormalisableRange<float>(0.0f, 90.0f), 40.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"delay_mix", 1}, "Delay Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f), 15.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"reverb_size", 1}, "Reverb Size",
        juce::NormalisableRange<float>(0.0f, 100.0f), 30.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"reverb_mix", 1}, "Reverb Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f), 20.0f));

    // ── LFO (×2) ───────────────────────────────────────────────────────────

    const juce::StringArray lfoWaveforms{"Sine", "Saw", "Square", "S&H"};
    const juce::StringArray lfoDestinations{"Cutoff", "Amp", "Pan", "FM"};

    for (int i = 1; i <= 2; ++i)
    {
        const juce::String id = "lfo" + juce::String(i);

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_rate"), "LFO" + juce::String(i) + " Rate",
            juce::NormalisableRange<float>(0.01f, 20.0f, 0.0f, freqSkew), 1.0f));

        layout.add(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID(id + "_waveform"), "LFO" + juce::String(i) + " Waveform",
            lfoWaveforms, 0));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_depth"), "LFO" + juce::String(i) + " Depth",
            juce::NormalisableRange<float>(0.0f, 100.0f), 0.0f));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_p_depth"), "LFO" + juce::String(i) + " Pitch Depth",
            juce::NormalisableRange<float>(0.0f, 100.0f), 0.0f));

        layout.add(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID(id + "_destination"), "LFO" + juce::String(i) + " Destination",
            lfoDestinations, 0));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(id + "_phase"), "LFO" + juce::String(i) + " Phase",
            juce::NormalisableRange<float>(0.0f, 360.0f), 0.0f));
    }

    // ── Randomize (trigger) ────────────────────────────────────────────────
    layout.add(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID{"randomize", 1}, "Randomize", false));

    return layout;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LoogSynthProcessor();
}
