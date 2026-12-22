cmake_minimum_required(VERSION 3.22)
project(FilthyRich VERSION 0.3.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(FILTHYRICH_BUILD_TESTS "Build FilthyRich DSP unit tests" ON)
option(FILTHYRICH_COPY_AFTER_BUILD "Copy built plugin bundles to ~/Library/Audio/Plug-Ins" ON)
option(FILTHYRICH_ENABLE_LTO "Enable link-time optimization for Release builds" ON)

add_subdirectory(JUCE)

if(APPLE)
    set(FILTHYRICH_FORMATS VST3 AU)
else()
    set(FILTHYRICH_FORMATS VST3)
endif()

juce_add_plugin(FilthyRich
    COMPANY_NAME "Shaped Audio"
    BUNDLE_ID "com.shapedaudio.FilthyRich"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD ${FILTHYRICH_COPY_AFTER_BUILD}
    PLUGIN_MANUFACTURER_CODE Joey
    PLUGIN_CODE fIrI
    FORMATS ${FILTHYRICH_FORMATS}
    PRODUCT_NAME "FilthyRich"
)

target_sources(FilthyRich
    PRIVATE
        src/PluginProcessor.cpp
        src/PluginEditor.cpp
)

target_compile_definitions(FilthyRich
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(FilthyRich
    PUBLIC
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)

if(FILTHYRICH_ENABLE_LTO)
    target_link_libraries(FilthyRich PUBLIC juce::juce_recommended_lto_flags)
endif()

if(FILTHYRICH_BUILD_TESTS)
    enable_testing()

    add_executable(FilthyRichTests
        tests/FilthyRichTests.cpp
    )

    target_include_directories(FilthyRichTests
        PRIVATE
            src
    )

    target_link_libraries(FilthyRichTests
        PRIVATE
            FilthyRich
            juce::juce_recommended_config_flags
            juce::juce_recommended_warning_flags
    )

    if(FILTHYRICH_ENABLE_LTO)
        target_link_libraries(FilthyRichTests PRIVATE juce::juce_recommended_lto_flags)
    endif()

    add_test(NAME FilthyRichDSPTests COMMAND FilthyRichTests)
endif()
