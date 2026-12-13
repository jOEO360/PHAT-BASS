cmake_minimum_required(VERSION 3.22.0)
project(PHAT_BASS VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE is fetched at configure time. JUCE 7 supports Intel Macs and macOS 10.13+.
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7.0.12
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(PHAT_BASS
    COMPANY_NAME "PHAT Audio"
    BUNDLE_ID "audio.phatbass.instrument"
    PLUGIN_MANUFACTURER_CODE Phat
    PLUGIN_CODE PhBs
    FORMATS AU
    PRODUCT_NAME "PHAT BASS"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(PHAT_BASS)

target_sources(PHAT_BASS PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_compile_definitions(PHAT_BASS PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(PHAT_BASS PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

set_target_properties(PHAT_BASS PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER "audio.phatbass.instrument"
)
