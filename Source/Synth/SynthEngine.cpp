#include "SynthEngine.h"
#include <juce_dsp/juce_dsp.h>

void SynthEngine::prepareToPlay(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    for (auto& voice : voices)
    {
        voice.reset();
        voice.setSampleRate(sr);
    }
}

void SynthEngine::setSampleRate(double sr)
{
    sampleRate = sr;
}

void SynthEngine::noteOn(int midiNote, double velocity)
{
    for (auto& voice : voices)
    {
        if (voice.isActive() && voice.getMidiNote() == midiNote)
            voice.reset();
    }

    int idx = findFreeVoice();
    if (idx < 0)
        idx = findOldestVoice();

    voices[idx].setSampleRate(sampleRate);
    voices[idx].osc.setModulationIndex(modulationIndex.load());
    voices[idx].osc.setModulatorRatio(modulatorRatio.load());
    voices[idx].osc.setFeedbackAmount(feedbackAmount.load());
    voices[idx].ampEnv.setAttack(attackTime.load());
    voices[idx].ampEnv.setDecay(decayTime.load());
    voices[idx].ampEnv.setSustain(sustainLevel.load());
    voices[idx].ampEnv.setRelease(releaseTime.load());
    voices[idx].filterEnv.setAttack(attackTime.load());
    voices[idx].filterEnv.setDecay(decayTime.load());
    voices[idx].filterEnv.setSustain(sustainLevel.load());
    voices[idx].filterEnv.setRelease(releaseTime.load());
    voices[idx].noteOn(midiNote, velocity, sampleRate);
}

void SynthEngine::noteOff(int midiNote)
{
    for (auto& voice : voices)
    {
        if (voice.isActive() && voice.getMidiNote() == midiNote)
            voice.noteOff();
    }
}

void SynthEngine::processBlock(float** outputBuffers, int numSamples)
{
    juce::ScopedNoDenormals noDenormals;

    float* leftChannel = outputBuffers[0];
    float* rightChannel = (outputBuffers[1] != nullptr) ? outputBuffers[1] : leftChannel;

    for (int i = 0; i < numSamples; ++i)
    {
        double mix = 0.0;
        for (auto& voice : voices)
        {
            if (voice.isActive())
                mix += voice.processSample();
        }

        float sample = static_cast<float>(mix / MaxVoices);
        leftChannel[i] = sample;
        rightChannel[i] = sample;
    }
}

void SynthEngine::setModulationIndex(double index)
{
    modulationIndex.store(index);
}

void SynthEngine::setModulatorRatio(double ratio)
{
    modulatorRatio.store(ratio);
}

void SynthEngine::setFeedbackAmount(double fb)
{
    feedbackAmount.store(fb);
}

void SynthEngine::setAttack(double seconds)
{
    attackTime.store(seconds);
}

void SynthEngine::setDecay(double seconds)
{
    decayTime.store(seconds);
}

void SynthEngine::setSustain(double level)
{
    sustainLevel.store(level);
}

void SynthEngine::setRelease(double seconds)
{
    releaseTime.store(seconds);
}

int SynthEngine::findFreeVoice()
{
    for (int i = 0; i < MaxVoices; ++i)
    {
        if (!voices[i].isActive())
            return i;
    }
    return -1;
}

int SynthEngine::findOldestVoice()
{
    int oldest = 0;
    double oldestAge = voices[0].getAge();

    for (int i = 1; i < MaxVoices; ++i)
    {
        if (voices[i].getAge() > oldestAge)
        {
            oldestAge = voices[i].getAge();
            oldest = i;
        }
    }

    voices[oldest].reset();
    return oldest;
}
