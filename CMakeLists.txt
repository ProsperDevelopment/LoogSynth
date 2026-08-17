cmake_minimum_required(VERSION 3.22)
project(LoogSynth VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Disable JUCE features that need system libraries we don't have
set(JUCE_USE_CURL OFF CACHE BOOL "" FORCE)
set(JUCE_USE_WEBKIT OFF CACHE BOOL "" FORCE)
set(JUCE_WEBBROWSER OFF CACHE BOOL "" FORCE)
set(JUCE_ALSA OFF CACHE BOOL "" FORCE)
set(JUCE_JACK ON CACHE BOOL "" FORCE)
set(JUCE_USE_ANDROID_OBOE OFF CACHE BOOL "" FORCE)
set(JUCE_USE_WINRT_MIDI OFF CACHE BOOL "" FORCE)
set(JUCE_DISABLE_JUCE_EXTRAS OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.5
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(LoogSynth
    PRODUCT_NAME "LoogSynth"
    COMPANY_NAME "LoogAudio"
    PLUGIN_MANUFACTURER_CODE LgAu
    PLUGIN_CODE LgSy
    FORMATS VST3
    NEEDS_MIDI_INPUT TRUE
    IS_SYNTH TRUE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(LoogSynth PRIVATE
    Source/Plugin/PluginProcessor.cpp
    Source/Plugin/PluginEditor.cpp
    Source/Synth/FMOscillator.cpp
    Source/Synth/Envelope.cpp
    Source/Synth/Voice.cpp
    Source/Synth/SynthEngine.cpp
)

target_compile_features(LoogSynth PRIVATE cxx_std_17)

target_compile_definitions(LoogSynth
    PUBLIC
        JUCE_USE_CURL=0
        JUCE_WEB_BROWSER=0
        JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1
)

target_link_libraries(LoogSynth
    PRIVATE
        juce::juce_audio_basics
        juce::juce_audio_processors
        juce::juce_dsp
        juce::juce_core
        juce::juce_gui_basics
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
        juce::juce_recommended_lto_flags
)

# ── Standalone JACK app (no JUCE audio devices needed) ────────────────────────
find_package(PkgConfig)
pkg_check_modules(JACK REQUIRED jack)

add_executable(LoogSynth_Standalone
    Source/Standalone/main.cpp
    Source/Synth/FMOscillator.cpp
    Source/Synth/Envelope.cpp
    Source/Synth/Voice.cpp
)

target_include_directories(LoogSynth_Standalone PRIVATE
    ${CMAKE_SOURCE_DIR}/Source
    ${JACK_INCLUDE_DIRS}
)

target_link_libraries(LoogSynth_Standalone PRIVATE
    ${JACK_LIBRARIES}
    m
)

target_compile_features(LoogSynth_Standalone PRIVATE cxx_std_17)
