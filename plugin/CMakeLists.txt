cmake_minimum_required(VERSION 3.22)
project(HarmonyMaker VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE: use a local checkout if JUCE_DIR is given, otherwise download it.
if(DEFINED JUCE_DIR)
    add_subdirectory(${JUCE_DIR} JUCE)
    set(HM_JUCE_ROOT ${JUCE_DIR})
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE
        GIT_TAG 8.0.10
        GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
    set(HM_JUCE_ROOT ${juce_SOURCE_DIR})
endif()

juce_add_plugin(HarmonyMaker
    COMPANY_NAME "Yonssu"
    BUNDLE_ID com.yonssu.harmonymaker
    PLUGIN_MANUFACTURER_CODE Ysoo
    PLUGIN_CODE Hmk1
    FORMATS VST3 Standalone
    PRODUCT_NAME "Harmony Maker"
    VERSION 0.1.0
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx Tools
    NEEDS_WEB_BROWSER TRUE
    NEEDS_WEBVIEW2 TRUE)

juce_add_binary_data(HarmonyMakerWeb
    SOURCES
        ../index.html
        ${HM_JUCE_ROOT}/modules/juce_gui_extra/native/javascript/index.js
        ${HM_JUCE_ROOT}/modules/juce_gui_extra/native/javascript/check_native_interop.js)

target_sources(HarmonyMaker PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_compile_definitions(HarmonyMaker PUBLIC
    JUCE_WEB_BROWSER=1
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1)

if(MSVC)
    target_compile_options(HarmonyMaker PRIVATE /utf-8)
endif()

target_link_libraries(HarmonyMaker
    PRIVATE
        HarmonyMakerWeb
        juce::juce_audio_utils
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
