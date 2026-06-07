cmake_minimum_required(VERSION 3.22)

project(WWYT VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Helpful for editor tooling and static analysis in VS Code.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(third_party/JUCE)

juce_add_plugin(WWYT
    COMPANY_NAME "Wiggler"
    BUNDLE_ID com.wiggler.wwyt
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Wwyt
    PLUGIN_CODE Wwyt
    FORMATS VST3 Standalone
    PRODUCT_NAME "WWYT"
)

juce_generate_juce_header(WWYT)

target_sources(WWYT
    PRIVATE
        src/FifoManager.cpp
        src/FifoBuffer.cpp
        src/hpss_test_center2.cpp
        src/odf_ecki.cpp
        src/overlapadd.cpp
        src/psychomat.cpp
        src/psyfilt.cpp
        src/PluginProcessor.cpp
        src/PluginEditor.cpp
        src/FifoManager.h
        src/FifoBuffer.h
        src/Params.h
        src/odf_ecki.h
        src/overlapadd.h
        src/psycho.h
        src/PluginProcessor.h
        src/PluginEditor.h
)

target_include_directories(WWYT
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_definitions(WWYT
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(WWYT
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
