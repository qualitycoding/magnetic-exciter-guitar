# magnetic-exciter-guitar — see plan/DECISIONS.md D-001, D-010.
cmake_minimum_required(VERSION 3.22)
project(MagneticExciterGuitar VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(MXG_BUILD_PLUGIN "Build the JUCE VST3 + Standalone plug-in" ON)
option(MXG_BUILD_TESTS "Build the test executables" ON)
option(MXG_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

if(MXG_SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

include(FetchContent)

# --- JUCE-free DSP core (D-010) ---
file(GLOB MXG_CORE_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/core/src/*.cpp)
add_library(mxg_core STATIC ${MXG_CORE_SOURCES})
set_target_properties(mxg_core PROPERTIES POSITION_INDEPENDENT_CODE ON)   # linked into the VST3 shared module
if(MSVC)
  add_compile_definitions(_USE_MATH_DEFINES NOMINMAX)   # M_PI in sources and frozen tests (cold read)
endif()
target_include_directories(mxg_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/core/include)
if(MSVC)
  target_compile_options(mxg_core PRIVATE /W4 /fp:precise)
else()
  target_compile_options(mxg_core PRIVATE -Wall -Wextra -Wpedantic -ffp-contract=off)
endif()

# --- render tool (core only) ---
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tools/render/main.cpp)
  add_executable(mxg_render tools/render/main.cpp)
  target_link_libraries(mxg_render PRIVATE mxg_core)
endif()

# --- level calibration tool (D-019) ---
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tools/calibrate/main.cpp)
  add_executable(mxg_calibrate tools/calibrate/main.cpp)
  target_link_libraries(mxg_calibrate PRIVATE mxg_core)
endif()

# --- tests ---
if(MXG_BUILD_TESTS)
  FetchContent_Declare(Catch2 GIT_REPOSITORY https://github.com/catchorg/Catch2.git GIT_TAG 08092139210881f01a34e60c5f2fd6afa0ea4024)   # v3.16.1 (D-001)
  FetchContent_MakeAvailable(Catch2)
  enable_testing()
  file(GLOB MXG_CORE_TESTS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/core/*.cpp)
  add_executable(mxg_core_tests ${MXG_CORE_TESTS})
  target_include_directories(mxg_core_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
  target_link_libraries(mxg_core_tests PRIVATE mxg_core Catch2::Catch2WithMain)
  add_test(NAME mxg_core_tests COMMAND mxg_core_tests --reporter console --reporter junit::out=${CMAKE_BINARY_DIR}/core-tests.xml)
  add_executable(mxg_rt_tests tests/rt/test_realtime.cpp)
  target_include_directories(mxg_rt_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
  target_link_libraries(mxg_rt_tests PRIVATE mxg_core Catch2::Catch2WithMain)
  add_test(NAME mxg_rt_tests COMMAND mxg_rt_tests)
  add_executable(mxg_perf tests/perf/perf_main.cpp)
  target_link_libraries(mxg_perf PRIVATE mxg_core)
endif()

# --- JUCE plug-in (D-001, D-010) ---
if(MXG_BUILD_PLUGIN)
  FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG ae9ad0d7bc5f7a96d11c69b23c1560132aadb99a)   # 9.0.7 (D-001, amended 2027-01-01, F-007)
  FetchContent_MakeAvailable(JUCE)
  juce_add_plugin(MagneticExciter
    COMPANY_NAME "qualitycoding"
    PLUGIN_MANUFACTURER_CODE Qcod
    PLUGIN_CODE Mxgt
    FORMATS VST3 Standalone
    PRODUCT_NAME "Magnetic Exciter"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)
  target_sources(MagneticExciter PRIVATE src/plugin/PluginProcessor.cpp src/plugin/PluginEditor.cpp)
  target_compile_definitions(MagneticExciter PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
  # juce_audio_utils and mxg_core are PUBLIC so the test executable that links the shared-code target sees
  # the JUCE module headers and the core (D-010).
  target_link_libraries(MagneticExciter PUBLIC mxg_core juce::juce_audio_utils
    juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)
  if(MXG_BUILD_TESTS)
    # Links the plug-in's shared-code target (pattern used by JUCE CMake projects; D-010).
    add_executable(mxg_plugin_tests tests/plugin/test_plugin.cpp tests/plugin/test_plugin_amendments.cpp)
    target_include_directories(mxg_plugin_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/plugin ${CMAKE_CURRENT_SOURCE_DIR}/tests)
    target_link_libraries(mxg_plugin_tests PRIVATE MagneticExciter Catch2::Catch2WithMain)
    add_test(NAME mxg_plugin_tests COMMAND mxg_plugin_tests)
  endif()
endif()
