

cmake_minimum_required(VERSION 3.22)

project(SakuraCrush VERSION 1.0.0)

include(FetchContent)

FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(SakuraCrush
    COMPANY_NAME "Sakura Audio"
    BUNDLE_ID "audio.sakura.crush"
    PLUGIN_MANUFACTURER_CODE SkAu
    PLUGIN_CODE SaCr
    FORMATS VST3 Standalone
    PRODUCT_NAME "SAKURA CRUSH"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

# Embed the anime background into the plugin
juce_add_binary_data(SakuraCrushAssets
    NAMESPACE BinaryData
    SOURCES
        Assets/sakura_bg.png
)

target_sources(SakuraCrush PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_features(SakuraCrush PRIVATE cxx_std_17)

target_compile_definitions(SakuraCrush PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(SakuraCrush
    PRIVATE
        SakuraCrushAssets
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

juce_generate_juce_header(SakuraCrush)

