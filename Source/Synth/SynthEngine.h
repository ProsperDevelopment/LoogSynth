#pragma once
#include "Voice.h"
#include <array>
#include <atomic>

static constexpr int MaxVoices = 16;

class SynthEngine
{
public:
    SynthEngine() = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock);
    void setSampleRate(double sr);

    void noteOn(int midiNote, double velocity);
    void noteOff(int midiNote);
    void processBlock(float** outputBuffers, int numSamples);

    void setModulationIndex(double index);
    void setModulatorRatio(double ratio);
    void setFeedbackAmount(double fb);
    void setAttack(double seconds);
    void setDecay(double seconds);
    void setSustain(double level);
    void setRelease(double seconds);

private:
    int findFreeVoice();
    int findOldestVoice();

    std::array<Voice, MaxVoices> voices;
    double sampleRate = 44100.0;

    std::atomic<double> modulationIndex{0.0};
    std::atomic<double> modulatorRatio{1.0};
    std::atomic<double> feedbackAmount{0.0};
    std::atomic<double> attackTime{0.01};
    std::atomic<double> decayTime{0.1};
    std::atomic<double> sustainLevel{0.7};
    std::atomic<double> releaseTime{0.3};
};
