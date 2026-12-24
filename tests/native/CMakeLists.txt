cmake_minimum_required(VERSION 3.22)
project(vocal_pitch_tests LANGUAGES CXX)

enable_testing()
add_executable(pitch_detector_test
    pitch_detector_test.cpp
    ../../android/app/src/main/cpp/pitch_detector.cpp
)
target_compile_features(pitch_detector_test PRIVATE cxx_std_20)
target_include_directories(pitch_detector_test PRIVATE ../../android/app/src/main/cpp)
add_test(NAME pitch_detector_test COMMAND pitch_detector_test)

# Keep assert-based regression checks active in Release CI builds.
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(pitch_detector_test PRIVATE -UNDEBUG)
endif()
