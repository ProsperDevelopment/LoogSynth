# LoogSynth - Complete UI/UX Design Document

## 1. Layout & Visual Design

### Window Dimensions
- **Default size**: 900 x 520 pixels (fixed aspect ratio)
- **Minimum size**: 720 x 416 pixels (80% scale)
- **Title bar height**: 0 px (custom drawn, no native title bar)

### Section Layout (Left-to-Right Signal Flow)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│  LOOGSYNTH                                    [Preset Name]    [Menu] [+]  │
├─────────────┬─────────────┬───────────────────────┬─────────────────────────┤
│             │             │                       │                         │
│  FM OSC     │   FILTER    │      ENVELOPE         │      OUTPUT             │
│             │             │                       │                         │
│  [OP1]      │   CUTOFF    │    ┌─────────────┐   │   VOL                   │
│  Ratio      │   ───────   │    │  ADSR Graph  │   │   ───────              │
│  Level      │             │    │             │   │   PAN                   │
│             │   RESO      │    │             │   │   ───────              │
│  [OP2]      │   ───────   │    │             │   │                         │
│  Ratio      │             │    └─────────────┘   │   [M] [S]               │
│  Level      │   KEY跟踪   │                       │                         │
│             │   ───────   │    A    D    S    R  │   VOICE MODE            │
│  FM Depth   │             │   ───  ───  ───  ─── │   [Poly][Mono][Legato]  │
│  ───────    │   DRIVE     │                       │                         │
│             │   ───────   │                       │   TUNING                │
│  WAVEFORM   │             │                       │   ───────              │
│  [Saw][Sin] │             │                       │                         │
│             │             │                       │                         │
├─────────────┴─────────────┴───────────────────────┴─────────────────────────┤
│  ┌─────────────────────────────────────────────────────────────────────┐    │
│  │                    MODULATION MATRIX (collapsed by default)         │    │
│  └─────────────────────────────────────────────────────────────────────┘    │
└─────────────────────────────────────────────────────────────────────────────┘
```

### Color Scheme (Dark Theme)

| Element | Color (Hex) | Usage |
|---------|-------------|-------|
| Background | `#1A1A2E` | Main plugin background |
| Panel Background | `#16213E` | Section panels |
| Panel Border | `#0F3460` | Section dividers |
| Accent Primary | `#E94560` | Active controls, highlights |
| Accent Secondary | `#533483` | Modulation indicators |
| Text Primary | `#EAEAEA` | Labels, values |
| Text Secondary | `#8B8B8B` | Dimmed text, units |
| Knob Body | `#2C2C3E` | Rotary knob background |
| Knob Arc | `#E94560` | Value indicator arc |
| Knob Outline | `#3D3D50` | Knob border |
| Slider Track | `#2C2C3E` | Linear slider background |
| Slider Fill | `#E94560` | Active slider portion |
| Button Off | `#2C2C3E` | Toggle button inactive |
| Button On | `#E94560` | Toggle button active |
| Section Header | `#533483` | Section title background |

### Typography

| Element | Font | Size | Weight | Color |
|---------|------|------|--------|-------|
| Plugin Title | Inter / SF Pro | 18px | Bold | `#EAEAEA` |
| Section Headers | Inter / SF Pro | 11px | SemiBold | `#EAEAEA` |
| Parameter Labels | Inter / SF Pro | 9px | Regular | `#8B8B8B` |
| Parameter Values | JetBrains Mono | 10px | Medium | `#EAEAEA` |
| Preset Name | Inter / SF Pro | 12px | Medium | `#EAEAEA` |
| Tooltip Text | Inter / SF Pro | 10px | Regular | `#EAEAEA` |

**Font Fallback Chain**: Inter → SF Pro Display → Roboto → Arial

### Visual Hierarchy

1. **Primary Focus**: Filter Cutoff knob (largest, most prominent)
2. **Secondary Focus**: FM Oscillator section (left-most, signal origin)
3. **Tertiary Focus**: Envelope section (visual ADSR graph)
4. **Quaternary Focus**: Output section (always visible)
5. **Hidden/Expandable**: Modulation matrix (collapsed by default)

---

## 2. Control Design

### Knob vs Slider Decisions

| Parameter | Control Type | Rationale |
|-----------|--------------|-----------|
| FM Ratio | Rotary Knob | Continuous range, set-and-forget |
| FM Level | Rotary Knob | Continuous range |
| FM Depth | Rotary Knob | Primary performance control |
| Filter Cutoff | **Large Rotary Knob** | Primary performance control, oversized |
| Filter Resonance | Rotary Knob | Continuous range |
| Key Tracking | Rotary Knob | Percentage value |
| Drive | Rotary Knob | Continuous range |
| Attack | Rotary Knob | Time parameter |
| Decay | Rotary Knob | Time parameter |
| Sustain | Rotary Knob | Level parameter |
| Release | Rotary Knob | Time parameter |
| Volume | Rotary Knob | Final output control |
| Pan | Rotary Knob | Stereo position |
| Waveform | **Toggle Buttons** | Discrete choices |
| Voice Mode | **Toggle Buttons** | Discrete choices |
| FM Algorithm | **ComboBox** | Multiple discrete options |
| Oversampling | **ComboBox** | Quality settings |

### Knob Specifications

**Standard Knob**:
- Diameter: 44px
- Center-to-center spacing: 56px minimum
- Label below: 9px font, 4px gap
- Value readout: 10px font, 2px gap below label

**Large Knob** (Filter Cutoff):
- Diameter: 64px
- Center-to-center spacing: 80px
- Thicker arc indicator: 3px stroke

**Small Knob** (secondary parameters):
- Diameter: 32px
- Center-to-center spacing: 44px

### Knob Visual Design

```
        ┌─────────────┐
        │   ╭─────╮   │
        │  ╱       ╲  │    ← Knob body (rounded rectangle or circle)
        │ │    ●    │ │    ← Indicator dot (white, 4px)
        │  ╲       ╱  │
        │   ╰─────╯   │
        │             │
        │  ╭───────╮  │    ← Value arc (colored, shows range)
        │  │ 75%   │  │    ← Readout (appears on hover/drag)
        │  ╰───────╯  │
        └─────────────┘
             LABEL
```

### Visual Feedback for Active Modulation

1. **Modulated Parameter Indicator**:
   - Small colored dot (4px) appears at bottom-right of knob when modulated
   - Color indicates modulation source:
     - LFO: `#533483` (purple)
     - Envelope: `#E94560` (red)
     - Velocity: `#4ECDC4` (teal)
     - Aftertouch: `#FFE66D` (yellow)

2. **Modulation Depth Ring**:
   - Outer arc around knob shows modulation range
   - Semi-transparent fill indicates modulation amount

3. **Hover State**:
   - Knob brightens by 15%
   - Value readout appears below knob
   - Tooltip shows parameter name and current value

4. **Drag State**:
   - Knob arc fills with accent color
   - Value readout updates in real-time
   - Cursor changes to resize arrows

### Parameter Display (Value Readouts)

- **Format**: Center-aligned, below knob
- **Decimal places**: Auto-determined by range
  - 0-100: Integer (e.g., "75")
  - 0-1: Two decimals (e.g., "0.75")
  - Frequency: One decimal + unit (e.g., "1.2 kHz")
  - Time: One decimal + unit (e.g., "0.3 s")
- **Edit mode**: Double-click to type exact value
- **Reset**: Alt+Click resets to default

---

## 3. Section Breakdown

### FM Oscillator Section (Left Panel)

**Width**: 200px
**Background**: `#16213E` with subtle gradient

**Layout**:
```
┌──────────────────────────────┐
│  FM OSCILLATOR               │  ← Section header (11px, SemiBold)
├──────────────────────────────┤
│                              │
│  ALGORITHM                   │  ← ComboBox (full width)
│  [DX7 Style ▼]              │
│                              │
│  ┌─────────┐  ┌─────────┐   │
│  │  OP 1   │  │  OP 2   │   │  ← Operator sub-panels
│  │         │  │         │   │
│  │ Ratio   │  │ Ratio   │   │  ← Rotary knobs
│  │ Level   │  │ Level   │   │
│  │ Detune  │  │ Detune  │   │
│  │         │  │         │   │
│  │ [Saw]   │  │ [Sin]   │   │  ← Waveform toggles
│  │ [Sin]   │  │ [Saw]   │   │
│  │ [Sqr]   │  │ [Sqr]   │   │
│  └─────────┘  └─────────┘   │
│                              │
│  FM DEPTH                    │  ← Large knob (64px)
│  ╭─────────────────────╮     │
│  │                     │     │
│  │        ●            │     │
│  │                     │     │
│  ╰─────────────────────╯     │
│                              │
│  CROSS MOD                   │  ← Small knob (32px)
│  [Level]  [Feedback]        │
│                              │
└──────────────────────────────┘
```

**Controls**:
- Algorithm selector: `juce::ComboBox` with custom popup
- Operator Ratio: `juce::Slider` (RotaryHorizontalDrag), range 0.5-32.0, skew 0.5
- Operator Level: `juce::Slider` (RotaryHorizontalDrag), range 0-100
- Operator Detune: `juce::Slider` (RotaryHorizontalDrag), range -50 to +50 cents
- Waveform: Three `juce::ToggleButton` in a group (exclusive)
- FM Depth: `juce::Slider` (RotaryHorizontalDrag), range 0-100
- Cross Mod Level: `juce::Slider` (RotaryHorizontalDrag), range 0-100
- Feedback: `juce::Slider` (RotaryHorizontalDrag), range 0-100

### Filter Section (Center-Left)

**Width**: 180px
**Background**: `#16213E` with subtle gradient

**Layout**:
```
┌──────────────────────────────┐
│  FILTER                      │
├──────────────────────────────┤
│                              │
│       ╭─────────────╮        │
│       │             │        │
│       │      ●      │        │  ← Large cutoff knob (64px)
│       │             │        │
│       ╰─────────────╯        │
│       CUTOFF                 │
│                              │
│  ╭───────╮    ╭───────╮      │
│  │       │    │       │      │  ← Resonance + Key Track
│  │   ●   │    │   ●   │      │
│  │       │    │       │      │
│  ╰───────╯    ╰───────╯      │
│  RESO       KEY TRACK        │
│                              │
│  ╭───────╮                   │
│  │       │                   │  ← Drive knob
│  │   ●   │                   │
│  │       │                   │
│  ╰───────╯                   │
│  DRIVE                       │
│                              │
│  TYPE: [LP] [HP] [BP] [NT]  │  ← Filter type toggles
│                              │
│  SLOPE: [12] [24] [36]      │  ← Slope toggles
│                              │
└──────────────────────────────┘
```

**Controls**:
- Cutoff: `juce::Slider` (RotaryHorizontalDrag), range 20-20000 Hz, skew 0.3 (more resolution in low frequencies)
- Resonance: `juce::Slider` (RotaryHorizontalDrag), range 0-100%
- Key Tracking: `juce::Slider` (RotaryHorizontalDrag), range 0-100%
- Drive: `juce::Slider` (RotaryHorizontalDrag), range 0-100%
- Filter Type: Four `juce::ToggleButton` in exclusive group
- Slope: Three `juce::ToggleButton` in exclusive group

### Envelope Section (Center)

**Width**: 260px
**Background**: `#16213E` with subtle gradient

**Layout**:
```
┌──────────────────────────────────────────────┐
│  ENVELOPE                                     │
├──────────────────────────────────────────────┤
│                                              │
│  ┌────────────────────────────────────────┐  │
│  │                                        │  │
│  │           ADSR Visual Graph            │  │  ← Custom drawn envelope shape
│  │                                        │  │
│  │    ╱╲                                  │  │
│  │   ╱  ╲                                 │  │
│  │  ╱    ╲____                            │  │
│  │ ╱         ╲___                         │  │
│  │╱              ╲_____                   │  │
│  │                                        │  │
│  └────────────────────────────────────────┘  │
│                                              │
│  ╭───────╮ ╭───────╮ ╭───────╮ ╭───────╮    │
│  │       │ │       │ │       │ │       │    │
│  │   ●   │ │   ●   │ │   ●   │ │   ●   │    │  ← ADSR knobs
│  │       │ │       │ │       │ │       │    │
│  ╰───────╯ ╰───────╯ ╰───────╯ ╰───────╯    │
│  A          D          S          R           │
│                                              │
│  [Env 1] [Env 2] [Env 3]                    │  ← Multiple envelope slots
│                                              │
└──────────────────────────────────────────────┘
```

**Controls**:
- ADSR Graph: Custom `juce::Component` with `paint()` override
  - Draws filled envelope shape
  - Shows draggable handle points at A/D/S/R corners
  - Updates in real-time as knobs change
- Attack: `juce::Slider` (RotaryHorizontalDrag), range 0.001-10.0 s, skew 0.5
- Decay: `juce::Slider` (RotaryHorizontalDrag), range 0.001-10.0 s, skew 0.5
- Sustain: `juce::Slider` (RotaryHorizontalDrag), range 0-100%
- Release: `juce::Slider` (RotaryHorizontalDrag), range 0.001-10.0 s, skew 0.5
- Envelope slots: Three `juce::ToggleButton` for envelope selection

**ADSR Graph Implementation**:
```cpp
class EnvelopeGraph : public juce::Component {
    void paint(juce::Graphics& g) override {
        // Draw filled polygon representing ADSR shape
        // Use path for smooth curves
        // Add draggable handle points
        // Highlight current envelope slot
    }
    
    void mouseDown(const juce::MouseEvent& e) override {
        // Detect handle hits
        // Start dragging
    }
    
    void mouseDrag(const juce::MouseEvent& e) override {
        // Update A/D/S/R values based on handle position
        // Repaint
    }
};
```

### Output/Master Section (Right Panel)

**Width**: 160px
**Background**: `#16213E` with subtle gradient

**Layout**:
```
┌──────────────────────────────┐
│  OUTPUT                      │
├──────────────────────────────┤
│                              │
│  ╭───────╮    ╭───────╮      │
│  │       │    │       │      │
│  │   ●   │    │   ●   │      │  ← Volume + Pan
│  │       │    │       │      │
│  ╰───────╯    ╰───────╯      │
│  VOL          PAN            │
│                              │
│  ┌─────┐  ┌─────┐           │
│  │  M  │  │  S  │           │  ← Mute + Solo buttons
│  └─────┘  └─────┘           │
│                              │
│  VOICE MODE                  │
│  [Poly] [Mono] [Legato]     │  ← Voice mode toggles
│                              │
│  VOICES: [8 ▼]              │  ← Max voices ComboBox
│                              │
│  TUNING                      │
│  ╭───────╮    ╭───────╮      │
│  │       │    │       │      │
│  │   ●   │    │   ●   │      │  ← Tune + Fine
│  │       │    │       │      │
│  ╰───────╯    ╰───────╯      │
│  TUNE         FINE           │
│                              │
│  GLIDE                       │
│  ╭───────╮                   │
│  │       │                   │
│  │   ●   │                   │  ← Glide time
│  │       │                   │
│  ╰───────╯                   │
│  TIME                        │
│                              │
└──────────────────────────────┘
```

**Controls**:
- Volume: `juce::Slider` (RotaryHorizontalDrag), range 0-100%, default 80%
- Pan: `juce::Slider` (RotaryHorizontalDrag), range -100 to +100 (L/R)
- Mute: `juce::ToggleButton`
- Solo: `juce::ToggleButton`
- Voice Mode: Three `juce::ToggleButton` in exclusive group
- Max Voices: `juce::ComboBox` (1-16)
- Tune: `juce::Slider` (RotaryHorizontalDrag), range -24 to +24 semitones
- Fine: `juce::Slider` (RotaryHorizontalDrag), range -100 to +100 cents
- Glide: `juce::Slider` (RotaryHorizontalDrag), range 0-5000 ms

### Modulation Matrix (Bottom Bar)

**Height**: 60px (collapsed) / 200px (expanded)
**Background**: `#0F3460`

**Layout (Collapsed)**:
```
┌─────────────────────────────────────────────────────────────────────────────┐
│  MOD MATRIX  [Expand ▼]                                                     │
│  Active: 3/8  │  LFO1→Cutoff │  ENV2→FM │  Vel→Filter                      │
└─────────────────────────────────────────────────────────────────────────────┘
```

**Layout (Expanded)**:
```
┌─────────────────────────────────────────────────────────────────────────────┐
│  MOD MATRIX  [Collapse ▲]                                                   │
├─────────────────────────────────────────────────────────────────────────────┤
│  Source       │  Destination  │  Amount  │  Shape  │  Rate   │  [Active]  │
├───────────────┼───────────────┼──────────┼─────────┼─────────┼────────────┤
│  [LFO 1 ▼]   │  [Cutoff ▼]   │  ═══●═   │  [Sine] │  1.2 Hz │  [On]      │
│  [Env 2 ▼]   │  [FM Depth ▼] │  ═══●═   │  [Env]  │  ---    │  [On]      │
│  [Velocity]  │  [Volume ▼]   │  ═══●═   │  [Env]  │  ---    │  [On]      │
│  [LFO 2 ▼]   │  [Pan ▼]      │  ═══●═   │  [Saw]  │  0.5 Hz │  [Off]     │
│  [Aftertouch]│  [Reso ▼]     │  ═══●═   │  [Env]  │  ---    │  [Off]     │
│  [ModWheel]  │  [Drive ▼]    │  ═══●═   │  [Env]  │  ---    │  [Off]     │
│  [Key Track] │  [Release ▼]  │  ═══●═   │  [Env]  │  ---    │  [Off]     │
│  [Random]    │  [Detune ▼]   │  ═══●═   │  [Env]  │  ---    │  [Off]     │
└─────────────────────────────────────────────────────────────────────────────┘
```

**Controls**:
- Source: `juce::ComboBox` (LFO 1-3, Env 1-3, Velocity, Aftertouch, ModWheel, Key Track, Random)
- Destination: `juce::ComboBox` (All automatable parameters)
- Amount: `juce::Slider` (LinearBar), range -100 to +100
- Shape: `juce::ComboBox` (Sine, Triangle, Saw, Square, Env)
- Rate: `juce::Slider` (LinearBar), range 0.01-100 Hz (for LFO sources)
- Active: `juce::ToggleButton`

---

## 4. Classic Synth References

### Primary Inspirations

1. **Yamaha DX7** (FM Reference)
   - Algorithm visualization
   - Operator ratio/level paradigm
   - Clean, minimal layout

2. **Nord Lead 4** (Layout Reference)
   - Section organization with color-coded panels
   - Real-time parameter display
   - Performance-oriented design

3. **Access Virus TI** (Dark Theme Reference)
   - Deep dark background with vibrant accents
   - Compact but readable
   - Modulation matrix visualization

4. **Moog Sub 37** (Knob Design Reference)
   - Classic knob styling with indicator dots
   - Logical parameter grouping
   - Performance controls prominently placed

5. **Arturia PolyBrute** (Envelope Reference)
   - Visual envelope graph
   - Multiple envelope slots
   - Interactive envelope editing

### Signal Flow Visualization

```
┌─────────────────────────────────────────────────────────────────────────┐
│                                                                         │
│   ┌─────────┐    ┌─────────┐    ┌─────────┐    ┌─────────┐             │
│   │   FM    │───▶│ FILTER  │───▶│ ENVELOPE│───▶│ OUTPUT  │             │
│   │ OSC     │    │         │    │         │    │         │             │
│   └─────────┘    └─────────┘    └─────────┘    └─────────┘             │
│        │              │              │              │                    │
│        └──────────────┴──────────────┴──────────────┘                   │
│                         │                                               │
│                    ┌────▼────┐                                          │
│                    │   MOD   │                                          │
│                    │ MATRIX  │                                          │
│                    └─────────┘                                          │
│                                                                         │
└─────────────────────────────────────────────────────────────────────────┘
```

**Section Dividers**:
- Vertical lines between sections: 1px, color `#0F3460`
- Subtle drop shadow on right side of each divider
- Section headers have colored background strip (4px height)

---

## 5. JUCE Implementation Notes

### Component Architecture

```
PluginEditor (juce::AudioProcessorEditor)
├── HeaderBarComponent
│   ├── LogoComponent
│   ├── PresetDisplayComponent
│   └── MenuButton
├── MainContentComponent
│   ├── OscillatorSectionComponent
│   │   ├── AlgorithmSelectorComponent
│   │   ├── OperatorComponent (x2)
│   │   ├── FMDepthComponent
│   │   └── CrossModComponent
│   ├── FilterSectionComponent
│   │   ├── CutoffKnobComponent
│   │   ├── ResonanceKnobComponent
│   │   ├── FilterTypeComponent
│   │   └── SlopeComponent
│   ├── EnvelopeSectionComponent
│   │   ├── EnvelopeGraphComponent
│   │   ├── ADSRKnobsComponent
│   │   └── EnvelopeSlotComponent
│   └── OutputSectionComponent
│       ├── VolumePanComponent
│       ├── VoiceModeComponent
│       └── TuningComponent
└── ModulationMatrixComponent
    ├── CollapsedViewComponent
    └── ExpandedViewComponent
```

### Custom LookAndFeel

```cpp
class LoogSynthLookAndFeel : public juce::LookAndFeel_V4 {
public:
    LoogSynthLookAndFeel() {
        // Set colour scheme
        setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFE94560));
        setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xFF3D3D50));
        setColour(juce::Slider::thumbColourId, juce::Colour(0xFFEAEAEA));
        setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xFFEAEAEA));
        setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xFF2C2C3E));
        setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xFF3D3D50));
        
        setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF2C2C3E));
        setColour(juce::ComboBox::textColourId, juce::Colour(0xFFEAEAEA));
        setColour(juce::ComboBox::arrowColourId, juce::Colour(0xFF8B8B8B));
        
        setColour(juce::ToggleButton::textColourId, juce::Colour(0xFFEAEAEA));
        setColour(juce::ToggleButton::tickColourId, juce::Colour(0xFFE94560));
    }
    
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider& slider) override {
        // Custom knob drawing
        // - Draw knob body (rounded rectangle with gradient)
        // - Draw indicator arc (colored, shows value)
        // - Draw indicator dot (white, at current position)
        // - Draw modulation ring (if modulated)
    }
    
    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                          bool shouldDrawButtonAsHighlighted,
                          bool shouldDrawButtonAsDown) override {
        // Custom toggle button drawing
        // - Rounded rectangle background
        // - Color changes when active
        // - Text centered
    }
};
```

### Custom Widget Recommendations

1. **RotarySliderWithLabels** (Recommended)
   - Extends `juce::Slider`
   - Adds label below knob
   - Adds value readout that appears on hover
   - Custom `paint()` for knob appearance

```cpp
class RotarySliderWithLabels : public juce::Slider {
public:
    RotarySliderWithLabels(const juce::String& name,
                           const juce::String& label,
                           const juce::String& suffix = "")
        : juce::Slider(name), label(label), suffix(suffix) {
        setSliderStyle(juce::Slider::RotaryHorizontalDrag);
        setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    }
    
    void paint(juce::Graphics& g) override {
        // Draw custom knob
        // Draw label below
        // Draw value on hover
    }
    
    juce::String getTextFromValue(double value) override {
        return juce::String(value, getNumDecimalPlacesToDisplay()) + suffix;
    }
    
private:
    juce::String label;
    juce::String suffix;
};
```

2. **EnvelopeGraphComponent**
   - Custom `juce::Component`
   - Draws ADSR shape with filled polygon
   - Draggable handle points at corners
   - Updates parameter values on drag

3. **ModulationAmountSlider**
   - Extends `juce::Slider`
   - Custom `paint()` for bipolar indicator
   - Shows modulation depth visually
   - Color indicates modulation source

4. **ToggleButtonGroup**
   - Custom component managing exclusive selection
   - Manages multiple `juce::ToggleButton`
   - Provides single selection API
   - Custom drawing for group appearance

### Colour Constants

```cpp
namespace Colours {
    // Backgrounds
    static const juce::Colour Background(0xFF1A1A2E);
    static const juce::Colour PanelBackground(0xFF16213E);
    static const juce::Colour PanelBorder(0xFF0F3460);
    
    // Accents
    static const juce::Colour AccentPrimary(0xFFE94560);
    static const juce::Colour AccentSecondary(0xFF533483);
    
    // Text
    static const juce::Colour TextPrimary(0xFFEAEAEA);
    static const juce::Colour TextSecondary(0xFF8B8B8B);
    
    // Controls
    static const juce::Colour KnobBody(0xFF2C2C3E);
    static const juce::Colour KnobArc(0xFFE94560);
    static const juce::Colour KnobOutline(0xFF3D3D50);
    
    // Modulation indicators
    static const juce::Colour ModLFO(0xFF533483);
    static const juce::Colour ModEnvelope(0xFFE94560);
    static const juce::Colour ModVelocity(0xFF4ECDC4);
    static const juce::Colour ModAftertouch(0xFFFFE66D);
}
```

### Theme Setup

```cpp
// In PluginEditor constructor
setLookAndFeel(&loogSynthLookAndFeel);

// Apply theme to all child components
for (auto* child : getChildren()) {
    child->setLookAndFeel(&loogSynthLookAndFeel);
}

// Store lookAndFeel as member variable
LoogSynthLookAndFeel loogSynthLookAndFeel;
```

### Layout Implementation

```cpp
void PluginEditor::resized() {
    auto bounds = getLocalBounds();
    
    // Header bar: full width, 40px height
    headerBar.setBounds(bounds.removeFromTop(40));
    
    // Modulation matrix: full width, 60px height (collapsed)
    modMatrix.setBounds(bounds.removeFromBottom(60));
    
    // Main content: remaining space
    auto mainContent = bounds;
    
    // Section widths
    const int oscillatorWidth = 200;
    const int filterWidth = 180;
    const int envelopeWidth = 260;
    const int outputWidth = mainContent.getWidth() - oscillatorWidth - filterWidth - envelopeWidth;
    
    oscillatorSection.setBounds(mainContent.removeFromLeft(oscillatorWidth));
    filterSection.setBounds(mainContent.removeFromLeft(filterWidth));
    envelopeSection.setBounds(mainContent.removeFromLeft(envelopeWidth));
    outputSection.setBounds(mainContent);
}
```

### Accessibility

- All knobs should support keyboard navigation (arrow keys)
- Value readouts should be accessible via screen readers
- Tooltips on hover for all parameters
- Keyboard shortcuts for common operations:
  - `Cmd+Z`: Undo
  - `Cmd+Shift+Z`: Redo
  - `Cmd+C`: Copy preset
  - `Cmd+V`: Paste preset
  - `Cmd+S`: Save preset
  - `Cmd+O`: Open preset browser

### Performance Considerations

1. **Repaint Optimization**:
   - Use `juce::CachedComponentImage` for static elements
   - Only repaint changed regions
   - Use `setRepaintsFloodBlocked(true)` during parameter changes

2. **Component Count**:
   - Aim for < 200 components total
   - Use custom drawing instead of multiple small components
   - Batch similar controls

3. **HiDPI Support**:
   - Use `getDesktopScaleFactor()` for scaling
   - Vector-based graphics where possible
   - Test at 100%, 150%, 200% scaling

---

## 6. Implementation Priority

### Phase 1: Core Layout (Week 1-2)
1. Plugin editor window setup
2. Section components with basic layout
3. Custom LookAndFeel skeleton
4. Basic knob rendering

### Phase 2: Controls (Week 3-4)
1. RotarySliderWithLabels widget
2. ToggleButtonGroup widget
3. Parameter binding
4. Value readouts

### Phase 3: Visual Polish (Week 5-6)
1. Custom knob drawing
2. Envelope graph component
3. Modulation indicators
4. Hover/drag states

### Phase 4: Advanced Features (Week 7-8)
1. Modulation matrix
2. Preset browser
3. Keyboard shortcuts
4. Accessibility

---

## 7. File Structure

```
Source/
├── Plugin/
│   ├── PluginEditor.h/.cpp
│   └── PluginProcessor.h/.cpp
├── UI/
│   ├── LookAndFeel/
│   │   ├── LoogSynthLookAndFeel.h/.cpp
│   │   └── Colours.h
│   ├── Widgets/
│   │   ├── RotarySliderWithLabels.h/.cpp
│   │   ├── ToggleButtonGroup.h/.cpp
│   │   ├── EnvelopeGraph.h/.cpp
│   │   └── ModulationAmountSlider.h/.cpp
│   ├── Sections/
│   │   ├── HeaderBarComponent.h/.cpp
│   │   ├── OscillatorSectionComponent.h/.cpp
│   │   ├── FilterSectionComponent.h/.cpp
│   │   ├── EnvelopeSectionComponent.h/.cpp
│   │   ├── OutputSectionComponent.h/.cpp
│   │   └── ModulationMatrixComponent.h/.cpp
│   └── Utils/
│       ├── LayoutConstants.h
│       └── AccessibilityUtils.h
└── DSP/
    └── (Existing DSP code)
```
