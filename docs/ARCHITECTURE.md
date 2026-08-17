# LoogSynth Architecture Document
## Analog FM Synthesizer VST Plugin

---

## 1. FM Algorithm Design

### 1.1 Operator Count: 4 Operators

A 4-operator design is the recommended sweet spot for LoogSynth:

| Operator Count | Pros | Cons |
|----------------|------|------|
| 2 | Simple, classic | Limited timbral range |
| **4** | **Versatile, manageable** | **Good balance** |
| 6 | Maximum flexibility | Complex UI, CPU-heavy |

### 1.2 Algorithm Topology (6 Algorithms)

```
Algorithm 1: Serial Chain (Classic DX)
┌─────────────────────────────────────┐
│  OP1 ──→ OP2 ──→ OP3 ──→ OP4 ──→ OUT │
│   ↑                                  │
│  └──────────────────────────────────│
└─────────────────────────────────────┘

Algorithm 2: Parallel Carriers
┌─────────────────────────────────────┐
│  OP1 ──→ OUT                         │
│  OP2 ──→ OP3 ──→ OUT                │
│  OP4 ──→ OUT                         │
└─────────────────────────────────────┘

Algorithm 3: Feedback Pair + Carriers
┌─────────────────────────────────────┐
│  OP1 ⇄ OP2 (feedback loop)          │
│  OP3 ──→ OUT                         │
│  OP4 ──→ OUT                         │
└─────────────────────────────────────┘

Algorithm 4: Tree Structure
┌─────────────────────────────────────┐
│  OP1 ──┐                            │
│  OP2 ──┼──→ OP3 ──→ OP4 ──→ OUT     │
│        │                            │
└─────────────────────────────────────┘

Algorithm 5: Dual Parallel Pairs
┌─────────────────────────────────────┐
│  OP1 ──→ OP2 ──→ OUT                │
│  OP3 ──→ OP4 ──→ OUT                │
└─────────────────────────────────────┘

Algorithm 6: All Parallel (Organ-like)
┌─────────────────────────────────────┐
│  OP1 ──→ OUT                        │
│  OP2 ──→ OUT                        │
│  OP3 ──→ OUT                        │
│  OP4 ──→ OUT                        │
└─────────────────────────────────────┘
```

### 1.3 Feedback Configuration

- **Feedback Source:** Operator 4 output → Operator 4 input (configurable)
- **Feedback Range:** 0% to 100% (linear scaling)
- **Feedback Destination Options:**
  - Self-feedback (classic DX7 behavior)
  - Cross-feedback to any other operator

### 1.4 Recommended Frequency Ratios for Musical Timbres

| Timbre | Ratios (OP1→OP2→OP3→OP4) | Notes |
|--------|---------------------------|-------|
| Electric Piano | 1.0 : 1.0 : 1.0 : 1.0 | Rhodes-like |
| Bass | 1.0 : 1.0 : 2.0 : 1.0 | Punchy low end |
| Brass | 1.0 : 2.0 : 3.0 : 4.0 | Bright, harmonics |
| Bell | 1.0 : 1.4 : 3.5 : 4.0 | Inharmonic sparkle |
| Organ | 1.0 : 2.0 : 3.0 : 4.0 | Parallel, additive |
| Pluck | 1.0 : 1.0 : 0.5 : 0.25 | Decaying harmonics |
| Pad | 1.0 : 1.0 : 1.01 : 0.99 | Slight detuning, chorus |
| Metallic | 1.0 : 7.0 : 13.0 : 17.0 | FM bell tones |

---

## 2. Sound Engine Architecture

### 2.1 Oscillator Implementation

**Primary: PolyBLEP (Band-limited with Polynomial Band-Limited Step)**

```
┌────────────────────────────────────────┐
│           Oscillator Block             │
├────────────────────────────────────────┤
│  Wavetable Core                        │
│  ├── Sine (default for FM)             │
│  ├── Saw                               │
│  ├── Square                            │
│  ├── Triangle                          │
│  ├── Custom Wavetable (64 waves)       │
│  └── Noise (White/Pink)                │
│                                        │
│  PolyBLEP Anti-aliasing                │
│  ├── Derivative Limiter               │
│  └── 2x Oversampling (configurable)    │
│                                        │
│  Frequency Modulation Input            │
│  └── Receives: Operator Output × Index │
└────────────────────────────────────────┘
```

**Why PolyBLEP over Wavetable?**
- Lower memory footprint (no large wavetable lookup)
- CPU-efficient (fewer memory reads)
- Better for real-time FM (wavetable interpolation can cause artifacts)
- Analog warmth via simple clamping curves

### 2.2 Modulation Index Scaling and Envelope Control

```
Modulation Index = Output_Level × Envelope × Velocity_Scale

Per-Operator Parameters:
├── Output Level: 0.0 to 10.0 (linear index)
├── Envelope: 0-100% modulation depth
├── Velocity Sensitivity: 0% to 200%
└── Keyboard Scaling: -100% to +100%
```

**Envelope Types per Operator:**
- ADSR (Attack, Decay, Sustain, Release)
- 4-stage envelope (Attack, Hold, Decay, Release)
- Fixed level (no envelope)

**Index Scaling Formula:**
```
final_index = base_index × envelope_value × (velocity × velocity_sensitivity)
```

### 2.3 Filter Section (Analog Character)

**Type: 4-Pole Ladder Filter with Resonance**

```
┌─────────────────────────────────────┐
│         Filter Section              │
├─────────────────────────────────────┤
│  Type:                               │
│  ├── Low-Pass (12dB/24dB)           │
│  ├── High-Pass (12dB/24dB)          │
│  ├── Band-Pass (12dB)               │
│  └── Notch                           │
│                                      │
│  Parameters:                         │
│  ├── Cutoff: 20Hz - 20kHz           │
│  ├── Resonance: 0% - 100%           │
│  ├── Key Track: 0% - 100%           │
│  ├── Envelope Depth: -100% to +100% │
│  └── Overdrive: 0% - 100%           │
│                                      │
│  Filter Envelope:                    │
│  └── ADSR (separate from amp env)   │
└─────────────────────────────────────┘
```

### 2.4 Amplitude Envelope (per Voice)

```
┌─────────────────────────────────────┐
│         Amplitude Envelope          │
├─────────────────────────────────────┤
│                                     │
│         ▲                           │
│        /│\                          │
│       / │ \____                     │
│      /  │     \_____                │
│     /   │         \____             │
│    /    │              \____        │
│   ──────┼───────────────────────    │
│    Attack Decay  Sustain  Release   │
│                                     │
│  Parameters:                        │
│  ├── Attack: 0.1ms - 10s           │
│  ├── Decay: 0.1ms - 10s            │
│  ├── Sustain: 0% - 100%            │
│  └── Release: 0.1ms - 10s          │
└─────────────────────────────────────┘
```

### 2.5 Voice Polyphony

**Recommended: 16 Voices (with optional 32-voice mode)**

| Polyphony | CPU Load | Memory | Recommendation |
|-----------|----------|--------|----------------|
| 8 | Low | 1MB | Mobile/Embedded |
| **16** | **Medium** | **2MB** | **Default** |
| 32 | High | 4MB | Desktop Power |

**Voice Allocation:**
- Voice stealing: Oldest note first
- Mono/Legato mode: Single voice with glide
- Stack mode: Multiple voices per key (for thick sounds)

---

## 3. Complete Parameter List

### 3.1 Global Parameters

| Parameter | Range | Default | Modulatable |
|-----------|-------|---------|-------------|
| Algorithm | 1-6 | 1 | No |
| Polyphony | 1-32 | 16 | No |
| Glide | 0ms-5s | 0ms | No |
| Bend Range | 0-24 st | 2 | No |
| Transpose | -24 to +24 st | 0 | No |
| Volume | 0-100% | 75% | Yes |
| Pan | L100-R100 | Center | Yes |

### 3.2 Per-Operator Parameters (×4)

| Parameter | Range | Default | Modulatable |
|-----------|-------|---------|-------------|
| Frequency Ratio | 0.5-32 | 1.0 | Yes |
| Fine Tune | -100 to +100 cents | 0 | Yes |
| Output Level | 0-100% | 75% | Yes |
| Waveform | Sin/Saw/Sqr/Tri/Noise | Sin | No |
| Velocity Sens | 0-200% | 100% | Yes |
| Key Track | -100 to +100% | 100% | Yes |
| Feedback | 0-100% | 0% | Yes |
| Pan | L100-R100 | Center | Yes |

### 3.3 Per-Operator Envelope (×4)

| Parameter | Range | Default | Modulatable |
|-----------|-------|---------|-------------|
| Attack | 0.1ms-10s | 10ms | No |
| Decay | 0.1ms-10s | 200ms | No |
| Sustain | 0-100% | 70% | No |
| Release | 0.1ms-10s | 100ms | No |
| Attack Curve | Linear/Exp/Log | Linear | No |
| Decay Curve | Linear/Exp/Log | Exponential | No |

### 3.4 Filter Parameters

| Parameter | Range | Default | Modulatable |
|-----------|-------|---------|-------------|
| Cutoff | 20Hz-20kHz | 8kHz | Yes |
| Resonance | 0-100% | 20% | Yes |
| Filter Type | LP/HP/BP/Notch | LP 24dB | No |
| Key Track | 0-100% | 50% | Yes |
| Envelope Depth | -100 to +100% | 0% | Yes |
| Overdrive | 0-100% | 0% | Yes |
| Filter Attack | 0.1ms-10s | 5ms | No |
| Filter Decay | 0.1ms-10s | 300ms | No |
| Filter Sustain | 0-100% | 60% | No |
| Filter Release | 0.1ms-10s | 200ms | No |

### 3.5 Amp Envelope

| Parameter | Range | Default | Modulatable |
|-----------|-------|---------|-------------|
| Attack | 0.1ms-10s | 10ms | No |
| Decay | 0.1ms-10s | 500ms | No |
| Sustain | 0-100% | 80% | No |
| Release | 0.1ms-10s | 200ms | No |
| Velocity to Amp | 0-200% | 100% | No |

### 3.6 Effects Section

| Parameter | Range | Default | Modulatable |
|-----------|-------|---------|-------------|
| Chorus Rate | 0.1-10Hz | 1.5Hz | Yes |
| Chorus Depth | 0-100% | 30% | Yes |
| Chorus Mix | 0-100% | 20% | Yes |
| Delay Time | 1ms-2s | 250ms | Yes |
| Delay Feedback | 0-90% | 40% | No |
| Delay Mix | 0-100% | 15% | Yes |
| Reverb Size | 0-100% | 30% | Yes |
| Reverb Mix | 0-100% | 20% | Yes |

### 3.7 LFO Parameters (×2)

| Parameter | Range | Default | Modulatable |
|-----------|-------|---------|-------------|
| Rate | 0.01-20Hz | 1Hz | Yes |
| Waveform | Sin/Saw/Sqr/S&H | Sin | No |
| Depth | 0-100% | 0% | Yes |
| Destination | Cutoff/Amp/Pan/FM | Cutoff | No |
| Phase | 0-360° | 0° | No |

### 3.8 Modulation Matrix

| Parameter | Range | Default |
|-----------|-------|---------|
| Sources | None/LFO1/LFO2/Env1/Env2/Vel/Mod/PB | None |
| Destinations | Any parameter | - |
| Amount | -100% to +100% | 0% |

---

## 4. Signal Flow Diagram (Text-based)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                              LoogSynth Signal Flow                          │
└─────────────────────────────────────────────────────────────────────────────┘

                           ┌─────────────────┐
                           │   MIDI INPUT     │
                           └────────┬────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│                           VOICE ALLOCATION                                  │
│  ┌──────────────────────────────────────────────────────────────────────┐   │
│  │  ┌─────┐ ┌─────┐ ┌─────┐ ┌─────┐      ┌─────┐ ┌─────┐ ┌─────┐    │   │
│  │  │ V1  │ │ V2  │ │ V3  │ │ V4  │ ...  │ V15 │ │ V16 │ │ V17+│    │   │
│  │  └──┬──┘ └──┬──┘ └──┬──┘ └──┬──┘      └──┬──┘ └──┬──┘ └──┬──┘    │   │
│  └─────┼───────┼───────┼───────┼─────────────┼───────┼───────┼────────┘   │
│        └───────┴───────┴───────┴─────────────┴───────┴───────┘            │
│                                    │                                        │
│                                    ▼                                        │
└───────────────────────────────────┼─────────────────────────────────────────┘
                                    │
        ┌───────────────────────────┼───────────────────────────┐
        │                           ▼                           │
        │                ┌─────────────────────┐               │
        │                │   FM ALGORITHM BUS   │               │
        │                │   (Per-Voice Signal) │               │
        │                └─────────────────────┘               │
        │                           │                           │
        │      ┌────────────────────┼────────────────────┐     │
        │      ▼                    ▼                    ▼     │
        │ ┌──────────┐        ┌──────────┐        ┌──────────┐│
        │ │  OP 1    │        │  OP 2    │        │  OP 3    ││
        │ │ Osc+Env  │───────▶│ Osc+Env  │───────▶│ Osc+Env  ││
        │ │          │        │          │        │          ││
        │ └──────────┘        └──────────┘        └──────────┘│
        │      │                    │                    │     │
        │      │                    │                    ▼     │
        │      │                    │               ┌──────────┐│
        │      │                    │               │  OP 4    ││
        │      │                    │               │ Osc+Env  ││
        │      │                    │               │ +Feedback││
        │      │                    │               └──────────┘│
        │      │                    │                    │     │
        │      └────────────────────┼────────────────────┘     │
        │                           │                           │
        │                           ▼                           │
        │              ┌─────────────────────────┐             │
        │              │      FM ALGORITHM       │             │
        │              │  (User-selected routing)│             │
        │              └────────────┬────────────┘             │
        │                           │                           │
        └───────────────────────────┼───────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│                           FILTER SECTION                                    │
│  ┌──────────────────────────────────────────────────────────────────────┐   │
│  │  ┌─────────────┐    ┌─────────────┐    ┌─────────────┐             │   │
│  │  │  Filter      │    │  Resonance  │    │  Envelope   │             │   │
│  │  │  Cutoff      │───▶│  Control    │───▶│  Modulation │             │   │
│  │  └─────────────┘    └─────────────┘    └─────────────┘             │   │
│  └──────────────────────────────────────────────────────────────────────┘   │
│                                    │                                        │
│                                    ▼                                        │
└───────────────────────────────────┼─────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│                        AMPLITUDE ENVELOPE                                   │
│  ┌──────────────────────────────────────────────────────────────────────┐   │
│  │           ┌────┐                                                     │   │
│  │          /│    │\                                                    │   │
│  │         / │    │ \                                                   │   │
│  │        /  │    │  \____                                              │   │
│  │       /   │    │       \_____                                        │   │
│  │      /    │    │            \_____                                    │   │
│  │  ────     │    │                 \_____                               │   │
│  │   A       D    S                    R                                 │   │
│  └──────────────────────────────────────────────────────────────────────┘   │
│                                    │                                        │
│                                    ▼                                        │
└───────────────────────────────────┼─────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│                          EFFECTS SECTION                                    │
│  ┌──────────────────────────────────────────────────────────────────────┐   │
│  │                                                                     │   │
│  │   ┌──────────┐    ┌──────────┐    ┌──────────┐                     │   │
│  │   │  Chorus  │───▶│  Delay   │───▶│  Reverb  │                     │   │
│  │   └──────────┘    └──────────┘    └──────────┘                     │   │
│  │                                                                     │   │
│  └──────────────────────────────────────────────────────────────────────┘   │
│                                    │                                        │
│                                    ▼                                        │
└───────────────────────────────────┼─────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│                          OUTPUT SECTION                                     │
│  ┌──────────────────────────────────────────────────────────────────────┐   │
│  │                                                                     │   │
│  │   ┌──────────┐    ┌──────────┐    ┌──────────┐                     │   │
│  │   │   Pan    │───▶│  Volume  │───▶│  Stereo  │                     │   │
│  │   └──────────┘    └──────────┘    │  Output  │                     │   │
│  │                                   └──────────┘                     │   │
│  └──────────────────────────────────────────────────────────────────────┘   │
│                                    │                                        │
│                                    ▼                                        │
│                         ┌─────────────────────┐                            │
│                         │   AUDIO OUTPUT       │                            │
│                         │   (44.1kHz / 48kHz) │                            │
│                         └─────────────────────┘                            │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 5. DSP Considerations

### 5.1 Anti-Aliasing Strategy

**Primary Method: PolyBLEP (Polynomial Band-Limited Step)**

```
PolyBLEP Algorithm:
├── Applied to discontinuities in waveforms (saw, square)
├── 2-sample correction window
├── Polynomial function: p(x) = 2x - x² - 1.0
├── CPU cost: ~2 cycles per sample
└── Memory: Negligible (no tables)

Oversampling Strategy:
├── Default: 2x oversampling for FM operators
├── Optional: 4x for extreme modulation
└── Decimation filter: Linear phase FIR
```

**Why PolyBLEP over Others?**

| Method | Pros | Cons | Recommended |
|--------|------|------|-------------|
| PolyBLEP | Fast, low memory | Slight ringing | ✓ Primary |
| BLIT | Perfect band-limit | Complex | Secondary |
| Wavetable | Fast lookup | Memory, interpolation | Optional |
| Antiderivative | Excellent quality | CPU-heavy | High quality mode |

### 5.2 Denormal Handling

**Strategy: Flush-to-Zero (FTZ)**

```cpp
// On every audio processing loop:
inline float avoid_denormal(float sample) {
    return (std::abs(sample) < 1e-15) ? 0.0f : sample;
}

// Or use SSE intrinsic for SIMD:
// _mm_setzero_ps() for denormalized values
```

**Where to Apply:**
- After every filter computation
- After feedback loop calculations
- In delay line read/write operations
- In chorus/flanger comb filters

**CPU Flag Setting (on x86):**
```cpp
// Set DAZ (Denormals-Are-Zero) and FTZ (Flush-to-Zero)
_mm_setcsr(_mm_getcsr() | 0x8040);
```

### 5.3 Memory Allocation Concerns

**Strategy: Pre-allocate Everything at Plugin Init**

```
Memory Budget (per voice):
├── Oscillator state: 64 bytes
├── Filter state: 128 bytes
├── Envelopes (×6): 384 bytes
├── LFOs (×2): 64 bytes
├── Delay line buffer: 4096 bytes (1s @ 4kHz)
├── Modulation matrix: 256 bytes
└── Total per voice: ~5KB

Total for 16 voices: ~80KB
Total for 32 voices: ~160KB

Additional:
├── Wavetable storage: 64 waves × 2048 samples × 4 bytes = 512KB
├── Preset storage: ~1MB (for 256 presets)
└── Overall budget: ~2MB typical
```

**Allocation Rules:**
1. **NEVER** allocate in audio thread
2. Use lock-free ring buffers for parameter changes
3. Pool allocator for voice objects
4. No dynamic memory in process() function
5. Cache-aligned structures (64-byte boundary)

### 5.4 Thread Safety Requirements

**Threading Model:**

```
┌─────────────────────────────────────────────────────────────┐
│                     THREAD ARCHITECTURE                      │
├─────────────────────────────────────────────────────────────┤
│                                                              │
│  ┌──────────────────┐                                       │
│  │   GUI Thread      │                                       │
│  │   (UI Rendering)  │                                       │
│  └────────┬─────────┘                                       │
│           │                                                  │
│           │  Lock-free parameter queue                       │
│           │  (SPSC ring buffer)                              │
│           ▼                                                  │
│  ┌──────────────────┐                                       │
│  │  Audio Thread     │                                       │
│  │  (Real-time DSP)  │                                       │
│  └────────┬─────────┘                                       │
│           │                                                  │
│           │  Voice allocation                                │
│           ▼                                                  │
│  ┌──────────────────┐                                       │
│  │  Voice Threads    │                                       │
│  │  (Optional SIMD)  │                                       │
│  └──────────────────┘                                       │
│                                                              │
└─────────────────────────────────────────────────────────────┘
```

**Synchronization Primitives:**

| Shared Resource | Method | Notes |
|----------------|--------|-------|
| Parameter changes | Lock-free SPSC queue | GUI → Audio |
| Voice allocation | Atomic compare-and-swap | No locks |
| Memory pool | Lock-free allocator | Pre-allocated |
| Buffer writes | Spin-lock (brief) | Audio → Buffer |

**Forbidden in Audio Thread:**
- `malloc()` / `free()`
- `new` / `delete`
- `std::mutex` / `std::lock_guard`
- Any system call that may block
- File I/O
- Floating-point exceptions

**Lock-Free Ring Buffer Example:**
```cpp
// For parameter updates from GUI to Audio
template<typename T, size_t Size>
class SPSCQueue {
    std::array<T, Size> buffer;
    std::atomic<size_t> head{0};
    std::atomic<size_t> tail{0};
    
    bool push(const T& item) {
        size_t next = (head.load() + 1) % Size;
        if (next == tail.load()) return false; // Full
        buffer[head.load()] = item;
        head.store(next);
        return true;
    }
    
    bool pop(T& item) {
        if (head.load() == tail.load()) return false; // Empty
        item = buffer[tail.load()];
        tail.store((tail.load() + 1) % Size);
        return true;
    }
};
```

---

## 6. Implementation Recommendations

### 6.1 Recommended Tech Stack

| Component | Recommendation | Rationale |
|-----------|----------------|-----------|
| Language | C++ (17/20) | Performance, VST3 SDK |
| DSP Library | JUCE or iPlug2 | Cross-platform, VST3 support |
| SIMD | SSE2/AVX2 | Vectorized oscillator processing |
| Build | CMake | Modern, cross-platform |
| Testing | Google Test | Unit testing DSP code |

### 6.2 Development Phases

1. **Phase 1 (Weeks 1-2):** Core DSP engine, single voice
2. **Phase 2 (Weeks 3-4):** Polyphony, voice allocation
3. **Phase 3 (Weeks 5-6):** UI design, parameter management
4. **Phase 4 (Weeks 7-8):** Effects, modulation matrix
5. **Phase 5 (Weeks 9-10):** Presets, testing, optimization
6. **Phase 6 (Weeks 11-12):** Polish, beta testing, release

### 6.3 Key Metrics to Monitor

| Metric | Target | Critical Threshold |
|--------|--------|-------------------|
| CPU (16 voices) | <15% | >25% |
| Latency | <5ms | >10ms |
| Memory | <4MB | >10MB |
| Polyphony | 16 | <8 |
| Parameter updates | <100μs | >500μs |

---

## 7. Preset Format

```json
{
  "name": "LoogSynth Preset",
  "version": "1.0",
  "algorithm": 1,
  "operators": [
    {
      "ratio": 1.0,
      "fine": 0,
      "level": 75,
      "waveform": "sine",
      "velocity": 100,
      "keytrack": 100,
      "feedback": 0,
      "pan": 0,
      "envelope": {
        "attack": 10,
        "decay": 200,
        "sustain": 70,
        "release": 100,
        "attack_curve": "linear",
        "decay_curve": "exponential"
      }
    }
  ],
  "filter": {
    "type": "lowpass24",
    "cutoff": 8000,
    "resonance": 20,
    "keytrack": 50,
    "env_depth": 0,
    "overdrive": 0,
    "envelope": {
      "attack": 5,
      "decay": 300,
      "sustain": 60,
      "release": 200
    }
  },
  "amp": {
    "attack": 10,
    "decay": 500,
    "sustain": 80,
    "release": 200,
    "velocity": 100
  },
  "effects": {
    "chorus": { "rate": 1.5, "depth": 30, "mix": 20 },
    "delay": { "time": 250, "feedback": 40, "mix": 15 },
    "reverb": { "size": 30, "mix": 20 }
  },
  "lfo1": {
    "rate": 1.0,
    "waveform": "sine",
    "depth": 0,
    "destination": "cutoff"
  }
}
```

---

## 8. References

- **DX7 Technical Manual** - Yamaha (FM algorithm design)
- **Musical Applications of Microprocessors** - Hal Chamberlin
- **Designing Software Synthesizer Plug-Effects** - Fons Adriaensen
- **The Audio Programming Book** - Boulanger & Lazzarini
- **VST3 SDK Documentation** - Steinberg

---

*Document Version: 1.0*
*Last Updated: 2026-08-17*
*Status: Architecture Complete*
