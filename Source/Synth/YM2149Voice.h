#pragma once

extern "C" {
#include "ym2149/ayumi.h"
}
#include <cmath>
#include <algorithm>

class YM2149Voice
{
public:
    YM2149Voice() = default;

    void prepareToPlay(double sampleRate)
    {
        sr = sampleRate;
        // YM2149 clock: 2 MHz typical
        ayumi_configure(&ay, 1, 2000000.0, (int)sr);
        ayumi_set_pan(&ay, 0, 0.5, 1);
        ayumi_set_pan(&ay, 1, 0.5, 1);
        ayumi_set_pan(&ay, 2, 0.5, 1);
        reset();
    }

    void reset()
    {
        active = false;
        age = 0.0;
        midiNote = -1;
        envLevel = 0.0;
        state = State::Idle;
        ayumi_set_volume(&ay, 0, 0);
        ayumi_set_volume(&ay, 1, 0);
        ayumi_set_volume(&ay, 2, 0);
    }

    void noteOn(int note, double velocity)
    {
        midiNote = note;
        frequency = 440.0 * std::pow(2.0, (note - 69) / 12.0);
        velocityLevel = velocity;
        age = 0.0;
        active = true;
        state = State::Attack;
        envLevel = 0.0;

        // Set tone period for channel 0
        // YM2149 clock = 2MHz, period = clock / (freq * 16)
        int period = std::max(1, (int)(2000000.0 / (frequency * 16.0)));
        ayumi_set_tone(&ay, 0, period);
        ayumi_set_mixer(&ay, 0, 0, 1, 1); // tone on, noise off, envelope on
    }

    void noteOff()
    {
        state = State::Release;
    }

    inline void processSample(float& left, float& right)
    {
        if (!active) { left = 0.0f; right = 0.0f; return; }

        // Envelope
        switch (state)
        {
            case State::Idle:
                left = 0.0f; right = 0.0f; active = false;
                return;
            case State::Attack:
                envLevel += attackInc;
                if (envLevel >= 1.0) { envLevel = 1.0; state = State::Decay; }
                break;
            case State::Decay:
                envLevel -= decayInc;
                if (envLevel <= sustainLevel) { envLevel = sustainLevel; state = State::Sustain; }
                break;
            case State::Sustain:
                envLevel = sustainLevel;
                break;
            case State::Release:
                envLevel -= releaseInc;
                if (envLevel <= 0.0) { envLevel = 0.0; state = State::Idle; active = false; }
                break;
        }

        // Map envelope to YM2149 volume (0-15)
        int vol = (int)(envLevel * 15.0 * velocityLevel);
        vol = std::clamp(vol, 0, 15);
        ayumi_set_volume(&ay, 0, vol);

        // Noise
        if (noiseEnabled)
            ayumi_set_noise(&ay, noisePeriod);

        ayumi_process(&ay);
        ayumi_remove_dc(&ay);

        left = (float)ay.left * 0.5f;
        right = (float)ay.right * 0.5f;

        age += 1.0;
    }

    bool isActive() const { return active; }
    int getMidiNote() const { return midiNote; }
    double getAge() const { return age; }

    void setAttack(double seconds) { attackTime = seconds; attackInc = (sr > 0) ? 1.0 / (seconds * sr) : 0.01; }
    void setDecay(double seconds) { decayTime = seconds; decayInc = (sr > 0 && seconds > 0) ? (1.0 - sustainLevel) / (seconds * sr) : 0.01; }
    void setSustain(double level) { sustainLevel = std::clamp(level, 0.0, 1.0); }
    void setRelease(double seconds) { releaseTime = seconds; releaseInc = (sr > 0 && seconds > 0) ? 1.0 / (seconds * sr) : 0.01; }
    void setNoiseEnabled(bool enabled) { noiseEnabled = enabled; }
    void setNoisePeriod(int period) { noisePeriod = std::clamp(period, 0, 31); }

private:
    enum class State { Idle, Attack, Decay, Sustain, Release };

    struct ayumi ay = {};
    double sr = 44100.0;
    double frequency = 0.0;
    double velocityLevel = 1.0;
    double envLevel = 0.0;
    double age = 0.0;
    int midiNote = -1;
    bool active = false;
    State state = State::Idle;

    double attackTime = 0.01, decayTime = 0.1, sustainLevel = 0.7, releaseTime = 0.1;
    double attackInc = 0.01, decayInc = 0.01, releaseInc = 0.01;

    bool noiseEnabled = false;
    int noisePeriod = 0;
};
