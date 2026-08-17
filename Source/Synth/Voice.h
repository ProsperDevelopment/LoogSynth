#pragma once
#include "FMOscillator.h"
#include "Envelope.h"

class Voice
{
public:
    Voice() = default;

    void noteOn(int midiNote, double velocity, double sampleRate);
    void noteOff();
    inline double processSample();
    bool isActive() const;

    void reset();
    void setSampleRate(double sr);

    int getMidiNote() const { return midiNote; }
    double getAge() const { return age; }

    FMOscillator osc;
    Envelope ampEnv;
    Envelope filterEnv;

private:
    static double midiNoteToFrequency(int note);
    static constexpr double A4 = 440.0;

    int midiNote = -1;
    double frequency = 0.0;
    double velocity = 0.0;
    double age = 0.0;
    bool active = false;
};
