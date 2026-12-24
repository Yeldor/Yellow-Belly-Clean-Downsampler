cmake_minimum_required(VERSION 3.22)

# The oldest macOS it runs on: every Apple silicon Mac, and Intel ones back to about 2014. Windows ignores this.
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "Oldest macOS supported")

project(CleanDownsampler VERSION 1.2.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Static MSVC runtime, so the download needs no VC++ redistributable.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# JUCE - local copy, the one next door in MathParameter, or fetch it.
if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
    add_subdirectory(JUCE)
elseif (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../MathParameter/JUCE/CMakeLists.txt")
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../MathParameter/JUCE" JUCE-build)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        8.0.14
        GIT_SHALLOW    TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

include(brandkit/brandkit.cmake)

# The manufacturer and plugin codes are the original Clean Downsampler's. DAWs
# find the plugin by them, so changing either breaks saved projects.
juce_add_plugin(CleanDownsampler
    VERSION                  ${PROJECT_VERSION}
    COMPANY_NAME             "${BRAND}"
    BUNDLE_ID                "com.yeldor.cleandownsampler"
    PLUGIN_MANUFACTURER_CODE CdMf
    PLUGIN_CODE              Cdsr
    FORMATS                  VST3 AU
    PRODUCT_NAME             "${BRAND} Clean Downsampler"
    DESCRIPTION              "Clean sample-rate reducer with a steep anti-alias filter"
    ICON_BIG                 "${CMAKE_CURRENT_SOURCE_DIR}/brandkit/farmer-icon.png"
    IS_SYNTH                 FALSE
    NEEDS_MIDI_INPUT         FALSE
    NEEDS_MIDI_OUTPUT        FALSE
    VST3_CATEGORIES          Fx EQ
    AU_MAIN_TYPE             kAudioUnitType_Effect
    COPY_PLUGIN_AFTER_BUILD  FALSE)

target_sources(CleanDownsampler PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_compile_definitions(CleanDownsampler PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

brandkit_add(CleanDownsampler
    PRODUCT "${BRAND} Clean Downsampler"
    REPO    ${BRAND_SLUG}-Clean-Downsampler
    KEY     clean-downsampler-win64)

target_link_libraries(CleanDownsampler
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
