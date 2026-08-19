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
        sr = std::clamp(sampleRate, 8000.0, 192000.0);
        ayumi_configure(&ay, 1, 2000000.0, (int)sr);
        ayumi_set_pan(&ay, 0, 0.0, 1);
        ayumi_set_pan(&ay, 1, 0.5, 1);
        ayumi_set_pan(&ay, 2, 1.0, 1);
        reset();
    }

    void reset()
    {
        active = false;
        age = 0.0;
        midiNote = -1;
        envLevel = 0.0;
        state = State::Idle;
        // Flush ayumi state to prevent residual noise
        ayumi_set_volume(&ay, 0, 0);
        ayumi_process(&ay);
        ayumi_remove_dc(&ay);
        ayumi_set_volume(&ay, 0, 0);
        ayumi_process(&ay);
        ayumi_remove_dc(&ay);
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

        // YM2149 clock = 2MHz, period = clock / (freq * 16)
        int period = std::max(1, (int)(2000000.0 / (frequency * 16.0)));
        ayumi_set_tone(&ay, 0, period);
        ayumi_set_mixer(&ay, 0, 0, 1, 0); // tone on, noise off, envelope off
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
                break;
            case State::Release:
                envLevel -= releaseInc;
                if (envLevel <= 0.0)
                {
                    envLevel = 0.0; state = State::Idle; active = false;
                    // Flush ayumi to prevent residual noise
                    ayumi_set_volume(&ay, 0, 0);
                    ayumi_process(&ay);
                    ayumi_remove_dc(&ay);
                    left = 0.0f; right = 0.0f;
                    return;
                }
                break;
        }

        // Set volume BEFORE process (ayumi applies it to current sample)
        int vol = (int)(envLevel * 15.0 * velocityLevel);
        vol = std::clamp(vol, 0, 15);

        // If volume is zero, skip ayumi processing to avoid noise
        if (vol == 0)
        {
            left = 0.0f; right = 0.0f;
            return;
        }

        ayumi_set_volume(&ay, 0, vol);

        ayumi_process(&ay);
        ayumi_remove_dc(&ay);

        left = (float)ay.left;
        right = (float)ay.right;

        age += 1.0;
    }

    bool isActive() const { return active; }
    int getMidiNote() const { return midiNote; }
    double getAge() const { return age; }

    void setAttack(double seconds)
    {
        attackTime = std::max(0.001, seconds);
        attackInc = (sr > 0) ? 1.0 / (attackTime * sr) : 0.01;
    }
    void setDecay(double seconds)
    {
        decayTime = std::max(0.001, seconds);
        double range = std::max(0.001, 1.0 - sustainLevel);
        decayInc = (sr > 0) ? range / (decayTime * sr) : 0.01;
    }
    void setSustain(double level) { sustainLevel = std::clamp(level, 0.0, 1.0); }
    void setRelease(double seconds)
    {
        releaseTime = std::max(0.001, seconds);
        releaseInc = (sr > 0) ? 1.0 / (releaseTime * sr) : 0.01;
    }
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

    double attackTime = 0.01, decayTime = 0.1, sustainLevel = 0.7, releaseTime = 0.3;
    double attackInc = 0.01, decayInc = 0.01, releaseInc = 0.01;

    bool noiseEnabled = false;
    int noisePeriod = 0;
};
