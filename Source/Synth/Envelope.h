#pragma once
#include <cmath>
#include <algorithm>

class Envelope
{
public:
    enum class CurveType { Linear, Exponential };

    enum class State { Idle, Attack, Decay, Sustain, Release };

    Envelope() = default;

    void setAttack(double seconds) { attackTime = seconds; }
    void setDecay(double seconds) { decayTime = seconds; }
    void setSustain(double level) { sustainLevel = std::clamp(level, 0.0, 1.0); }
    void setRelease(double seconds) { releaseTime = seconds; }
    void setSampleRate(double sr) { sampleRate = sr; }
    void setCurve(CurveType type) { curve = type; }

    void noteOn()
    {
        state = State::Attack;
        level = 0.0;
    }

    void noteOff()
    {
        if (state != State::Idle)
            state = State::Release;
    }

    inline double processSample()
    {
        switch (state)
        {
            case State::Idle:
                level = 0.0;
                break;

            case State::Attack:
            {
                double attackInc = 1.0 / (attackTime * sampleRate);
                level += attackInc;
                if (level >= 1.0)
                {
                    level = 1.0;
                    state = State::Decay;
                }
                break;
            }

            case State::Decay:
            {
                double decayInc = (1.0 - sustainLevel) / (decayTime * sampleRate);
                level -= decayInc;
                if (level <= sustainLevel)
                {
                    level = sustainLevel;
                    state = State::Sustain;
                }
                break;
            }

            case State::Sustain:
                level = sustainLevel;
                break;

            case State::Release:
            {
                double releaseInc = level / (releaseTime * sampleRate);
                level -= releaseInc;
                if (level <= 0.0)
                {
                    level = 0.0;
                    state = State::Idle;
                }
                break;
            }
        }

        if (curve == CurveType::Exponential && level > 0.0)
            return level * level;

        return level;
    }

    bool isRunning() const { return state != State::Idle; }

    void reset()
    {
        state = State::Idle;
        level = 0.0;
    }

    State getState() const { return state; }

private:
    double attackTime = 0.01;
    double decayTime = 0.1;
    double sustainLevel = 0.7;
    double releaseTime = 0.3;
    double sampleRate = 44100.0;
    double level = 0.0;
    CurveType curve = CurveType::Linear;
    State state = State::Idle;
};
