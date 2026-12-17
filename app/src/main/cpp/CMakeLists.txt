cmake_minimum_required(VERSION 3.22.1)
project(native-lib LANGUAGES C CXX)

# Cola nativa do NDK: fornece ANativeActivity_onCreate e chama android_main().
set(GLUE_DIR ${ANDROID_NDK}/sources/android/native_app_glue)
add_library(native_app_glue STATIC ${GLUE_DIR}/android_native_app_glue.c)
target_include_directories(native_app_glue PUBLIC ${GLUE_DIR})

add_library(native-lib SHARED main.cpp)

# Impede o linker de descartar o ponto de entrada usado pelo Android.
target_link_options(native-lib PRIVATE "-Wl,-u,ANativeActivity_onCreate")

target_link_libraries(native-lib PRIVATE
    native_app_glue
    android
    log)
