#pragma once
#include <cmath>
#include <algorithm>

class FMOscillator
{
public:
    FMOscillator() = default;

    void setFrequency(double freq, double sampleRate)
    {
        phaseIncrement = freq / sampleRate;
    }

    void setModulationIndex(double index) { modulationIndex = index; }
    void setModulatorRatio(double ratio) { modulatorRatio = ratio; }
    void setFeedbackAmount(double fb) { feedbackAmount = fb; }

    inline double processSample()
    {
        double modulatorPhase = phase * modulatorRatio;
        double modulatorOutput = std::sin(2.0 * M_PI * modulatorPhase);

        double feedback = feedbackAmount * lastOutput;

        double modulatedPhase = phase
            + modulationIndex * modulatorOutput
            + feedback;

        double output = std::sin(2.0 * M_PI * modulatedPhase);

        output += polyBLEP(phase, phaseIncrement);

        lastOutput = output;

        phase += phaseIncrement;
        if (phase >= 1.0)
            phase -= 1.0;

        return output;
    }

    void reset()
    {
        phase = 0.0;
        lastOutput = 0.0;
        modulationIndex = 0.0;
        modulatorRatio = 1.0;
        feedbackAmount = 0.0;
    }

private:
    double polyBLEP(double t, double dt) const
    {
        if (t < dt)
        {
            t /= dt;
            return t + t - t * t - 1.0;
        }
        else if (t > 1.0 - dt)
        {
            t = (t - 1.0) / dt;
            return t * t + t + t + 1.0;
        }
        return 0.0;
    }

    double phase = 0.0;
    double phaseIncrement = 0.0;
    double modulationIndex = 0.0;
    double modulatorRatio = 1.0;
    double feedbackAmount = 0.0;
    double lastOutput = 0.0;
};
