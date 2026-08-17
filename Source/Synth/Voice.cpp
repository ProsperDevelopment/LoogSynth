#include "Voice.h"

void Voice::noteOn(int note, double vel, double sampleRate)
{
    midiNote = note;
    velocity = vel;
    frequency = midiNoteToFrequency(note);
    age = 0.0;
    active = true;

    osc.reset();
    osc.setFrequency(frequency, sampleRate);
    ampEnv.noteOn();
    filterEnv.noteOn();
}

void Voice::noteOff()
{
    ampEnv.noteOff();
    filterEnv.noteOff();
}

double Voice::processSample()
{
    if (!active)
        return 0.0;

    double oscOut = osc.processSample();
    double filterEnvVal = filterEnv.processSample();
    double ampEnvVal = ampEnv.processSample();

    if (!ampEnv.isRunning() && !filterEnv.isRunning())
    {
        active = false;
        return 0.0;
    }

    age += 1.0;

    return oscOut * filterEnvVal * ampEnvVal * velocity;
}

bool Voice::isActive() const
{
    return active;
}

void Voice::reset()
{
    osc.reset();
    ampEnv.reset();
    filterEnv.reset();
    midiNote = -1;
    frequency = 0.0;
    velocity = 0.0;
    age = 0.0;
    active = false;
}

void Voice::setSampleRate(double sr)
{
    ampEnv.setSampleRate(sr);
    filterEnv.setSampleRate(sr);
}

double Voice::midiNoteToFrequency(int note)
{
    return A4 * std::pow(2.0, (note - 69) / 12.0);
}
