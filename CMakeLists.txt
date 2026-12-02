cmake_minimum_required(VERSION 3.22)
project(Limaille VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(APPLE)
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.15" CACHE STRING "")
endif()

# JUCE : soit un dossier local (-DJUCE_DIR=...), soit téléchargé automatiquement.
set(JUCE_DIR "" CACHE PATH "Dossier JUCE existant (optionnel)")
if(JUCE_DIR)
    add_subdirectory(${JUCE_DIR} juce)
else()
    include(FetchContent)
    FetchContent_Declare(juce
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG 8.0.4
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(juce)
endif()

set(LIMAILLE_FORMATS VST3 Standalone)
if(APPLE)
    list(APPEND LIMAILLE_FORMATS AU)
endif()

juce_add_plugin(Limaille
    COMPANY_NAME "Scarlet92i"
    PRODUCT_NAME "Limaille"
    PLUGIN_MANUFACTURER_CODE Scrl
    PLUGIN_CODE Lmll
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    VST3_CATEGORIES Instrument Synth
    AU_MAIN_TYPE kAudioUnitType_MusicDevice
    COPY_PLUGIN_AFTER_BUILD FALSE
    FORMATS ${LIMAILLE_FORMATS})

target_sources(Limaille PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_include_directories(Limaille PRIVATE Source)

target_compile_definitions(Limaille PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(Limaille
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

# Outil de rendu des démos (sans JUCE)
add_executable(render_demos tools/render_demos.cpp)
target_include_directories(render_demos PRIVATE Source)
