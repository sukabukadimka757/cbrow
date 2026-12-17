cmake_minimum_required(VERSION 3.18)
project(cppbrowser_jni LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(cppbrowser_jni SHARED
    jni_bridge.cpp
    ../../../../../core/browser_core.cpp
)

target_include_directories(cppbrowser_jni PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../../../../core
)

find_library(log-lib log)
target_link_libraries(cppbrowser_jni ${log-lib})
