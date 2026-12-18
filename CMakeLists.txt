cmake_minimum_required(VERSION 3.16)

project(tic-tac-toe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)

add_executable(tic-tac-toe
    main.cpp

    models/gamemodel.cpp
    models/gamemodel.hpp

    presenters/gamepresenter.cpp
    presenters/gamepresenter.hpp

    screens/gamescreen.cpp
    screens/gamescreen.hpp
)

target_link_libraries(tic-tac-toe PRIVATE Qt6::Widgets)

