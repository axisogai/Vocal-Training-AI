cmake_minimum_required(VERSION 3.22.1)
project(vocal_audio_engine LANGUAGES CXX)

find_package(oboe REQUIRED CONFIG)

add_library(vocal_audio SHARED
    audio_engine.cpp
    pitch_detector.cpp
    jni_bridge.cpp
)

target_compile_features(vocal_audio PRIVATE cxx_std_20)
target_compile_options(vocal_audio PRIVATE -Wall -Wextra -Werror=return-type)
target_link_libraries(vocal_audio PRIVATE oboe::oboe log)
