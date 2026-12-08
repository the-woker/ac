cmake_minimum_required(VERSION 3.10)
project(ac)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(ac src/main.cpp)

target_compile_features(ac PRIVATE cxx_std_20)

target_include_directories(ac
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

install(TARGETS ac DESTINATION bin)
