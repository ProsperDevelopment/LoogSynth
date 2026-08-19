#pragma once

#include "YM2149Voice.h"
#include <array>
#include <atomic>

static constexpr int YM2149MaxVoices = 16;

class YM2149Engine
{
public:
    YM2149Engine() = default;

    void prepareToPlay(double sampleRate, int /*samplesPerBlock*/)
    {
        sr = sampleRate;
        for (auto& voice : voices)
            voice.prepareToPlay(sampleRate);
    }

    void noteOn(int midiNote, double velocity)
    {
        // Re-trigger if same note
        for (auto& voice : voices)
            if (voice.isActive() && voice.getMidiNote() == midiNote)
                voice.reset();

        int idx = findFreeVoice();
        if (idx < 0) idx = findOldestVoice();

        voices[idx].setAttack(attackTime.load());
        voices[idx].setDecay(decayTime.load());
        voices[idx].setSustain(sustainLevel.load());
        voices[idx].setRelease(releaseTime.load());
        voices[idx].setNoiseEnabled(noiseEnabled.load());
        voices[idx].setNoisePeriod(noisePeriod.load());
        voices[idx].noteOn(midiNote, velocity);
    }

    void noteOff(int midiNote)
    {
        for (auto& voice : voices)
            if (voice.isActive() && voice.getMidiNote() == midiNote)
                voice.noteOff();
    }

    inline void processSample(float& left, float& right)
    {
        // Apply parameter changes to all active voices every sample
        double atk = attackTime.load();
        double dec = decayTime.load();
        double sus = sustainLevel.load();
        double rel = releaseTime.load();
        bool noise = noiseEnabled.load();
        int noiseP = noisePeriod.load();

        for (auto& voice : voices)
        {
            if (voice.isActive())
            {
                voice.setAttack(atk);
                voice.setDecay(dec);
                voice.setSustain(sus);
                voice.setRelease(rel);
                voice.setNoiseEnabled(noise);
                voice.setNoisePeriod(noiseP);
            }
        }

        float mixL = 0.0f, mixR = 0.0f;
        int activeCount = 0;

        for (auto& voice : voices)
        {
            if (voice.isActive())
            {
                float vL, vR;
                voice.processSample(vL, vR);
                mixL += vL;
                mixR += vR;
                activeCount++;
            }
        }

        if (activeCount > 0)
        {
            float scale = 1.0f / std::sqrt((float)activeCount);
            left = mixL * scale;
            right = mixR * scale;
        }
        else
        {
            left = 0.0f;
            right = 0.0f;
        }
    }

    void setAttack(double seconds) { attackTime.store(seconds); }
    void setDecay(double seconds) { decayTime.store(seconds); }
    void setSustain(double level) { sustainLevel.store(level); }
    void setRelease(double seconds) { releaseTime.store(seconds); }
    void setNoiseEnabled(bool enabled) { noiseEnabled.store(enabled); }
    void setNoisePeriod(int period) { noisePeriod.store(period); }

private:
    int findFreeVoice()
    {
        for (int i = 0; i < YM2149MaxVoices; ++i)
            if (!voices[i].isActive()) return i;
        return -1;
    }

    int findOldestVoice()
    {
        int oldest = 0;
        double oldestAge = voices[0].getAge();
        for (int i = 1; i < YM2149MaxVoices; ++i)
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

    std::array<YM2149Voice, YM2149MaxVoices> voices;
    double sr = 44100.0;

    std::atomic<double> attackTime{0.01};
    std::atomic<double> decayTime{0.1};
    std::atomic<double> sustainLevel{0.7};
    std::atomic<double> releaseTime{0.3};
    std::atomic<bool> noiseEnabled{false};
    std::atomic<int> noisePeriod{0};
};
