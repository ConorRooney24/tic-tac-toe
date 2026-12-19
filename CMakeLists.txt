cmake_minimum_required(VERSION 3.16)

project(tic-tac-toe LANGUAGES CXX)

option(BUILD_FOR_WINDOWS "Build a Windows x86_64 executable (configure with the MinGW toolchain)" OFF)

if(BUILD_FOR_WINDOWS AND NOT CMAKE_SYSTEM_NAME STREQUAL "Windows")
    message(FATAL_ERROR
        "BUILD_FOR_WINDOWS requires the MinGW toolchain file. "
        "Configure with -DCMAKE_TOOLCHAIN_FILE=cmake/toolchains/windows-x86_64.cmake.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)

set(CMAKE_AUTOMOC ON)

add_executable(tic-tac-toe
    main.cpp

    components/squarebutton.cpp
    components/squarebutton.hpp

    models/gamemodel.cpp
    models/gamemodel.hpp

    presenters/gamepresenter.cpp
    presenters/gamepresenter.hpp

    helpers/audioplayer.cpp
    helpers/audioplayer.hpp

    screens/gamescreen.cpp
    screens/gamescreen.hpp
)

target_link_libraries(tic-tac-toe PRIVATE Qt6::Widgets Qt6::Multimedia)

