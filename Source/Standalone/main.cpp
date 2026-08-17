#include <jack/jack.h>
#include <jack/midiport.h>
#include <cstring>
#include <cmath>
#include <atomic>
#include <csignal>
#include <cstdio>
#include <array>

#include "Synth/FMOscillator.h"
#include "Synth/Envelope.h"
#include "Synth/Voice.h"

static std::atomic<bool> running{true};
static jack_port_t* audioOutputLeft = nullptr;
static jack_port_t* audioOutputRight = nullptr;
static jack_port_t* midiInputPort = nullptr;
static double sampleRate = 44100.0;

static constexpr int MaxVoices = 16;
static std::array<Voice, MaxVoices> voices;

static int findFreeVoice()
{
    for (int i = 0; i < MaxVoices; ++i)
        if (!voices[i].isActive()) return i;
    return -1;
}

static int findOldestVoice()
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

static void noteOn(int midiNote, double velocity)
{
    for (auto& v : voices)
        if (v.isActive() && v.getMidiNote() == midiNote)
            v.reset();

    int idx = findFreeVoice();
    if (idx < 0) idx = findOldestVoice();

    voices[idx].setSampleRate(sampleRate);
    voices[idx].noteOn(midiNote, velocity, sampleRate);
}

static void noteOff(int midiNote)
{
    for (auto& v : voices)
        if (v.isActive() && v.getMidiNote() == midiNote)
            v.noteOff();
}

static int processCallback(jack_nframes_t nframes, void*)
{
    void* midiBuf = jack_port_get_buffer(midiInputPort, nframes);
    float* left = static_cast<float*>(jack_port_get_buffer(audioOutputLeft, nframes));
    float* right = static_cast<float*>(jack_port_get_buffer(audioOutputRight, nframes));

    jack_midi_event_t event;
    jack_nframes_t eventCount = jack_midi_get_event_count(midiBuf);

    for (jack_nframes_t i = 0; i < eventCount; ++i)
    {
        jack_midi_event_get(&event, midiBuf, i);
        if (event.size >= 3)
        {
            int status = event.buffer[0] & 0xF0;
            int note = event.buffer[1];
            int vel = event.buffer[2];

            if (status == 0x90 && vel > 0)
                noteOn(note, vel / 127.0);
            else if (status == 0x80 || (status == 0x90 && vel == 0))
                noteOff(note);
        }
    }

    for (jack_nframes_t i = 0; i < nframes; ++i)
    {
        double mix = 0.0;
        for (auto& v : voices)
            if (v.isActive()) mix += v.processSample();

        float s = static_cast<float>(mix / MaxVoices);
        left[i] = s;
        right[i] = s;
    }

    return 0;
}

static void signalHandler(int) { running = false; }

int main()
{
    signal(SIGINT, signalHandler);
    signal(SIGTERM, signalHandler);

    jack_client_t* client = jack_client_open("LoogSynth", JackNoStartServer, nullptr);
    if (!client)
    {
        fprintf(stderr, "Failed to connect to JACK. Is it running?\n  jackd -d alsa -d hw:0\n");
        return 1;
    }

    audioOutputLeft = jack_port_register(client, "out_L", JACK_DEFAULT_AUDIO_TYPE, JackPortIsOutput, 0);
    audioOutputRight = jack_port_register(client, "out_R", JACK_DEFAULT_AUDIO_TYPE, JackPortIsOutput, 0);
    midiInputPort = jack_port_register(client, "midi_in", JACK_DEFAULT_MIDI_TYPE, JackPortIsInput, 0);

    if (!audioOutputLeft || !audioOutputRight || !midiInputPort)
    {
        fprintf(stderr, "Failed to register JACK ports\n");
        jack_client_close(client);
        return 1;
    }

    jack_set_process_callback(client, processCallback, nullptr);

    sampleRate = jack_get_sample_rate(client);
    jack_nframes_t bufSize = jack_get_buffer_size(client);

    for (auto& v : voices)
    {
        v.reset();
        v.setSampleRate(sampleRate);
    }

    if (jack_activate(client))
    {
        fprintf(stderr, "Failed to activate JACK client\n");
        jack_client_close(client);
        return 1;
    }

    printf("LoogSynth running! SR: %.0f Hz, Buffer: %d\n", sampleRate, bufSize);
    printf("Connect MIDI: jack_connect <your_midi_device> LoogSynth:midi_in\n");
    printf("Press Ctrl+C to quit.\n");

    while (running)
    {
        struct timespec ts = {0, 100000000};
        nanosleep(&ts, nullptr);
    }

    jack_deactivate(client);
    jack_client_close(client);
    printf("\nLoogSynth stopped.\n");
    return 0;
}
