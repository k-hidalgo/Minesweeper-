cmake_minimum_required(VERSION 3.30)
project(project3_minesweeper LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.1
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(project3_minesweeper main.cpp
        WelcomeWindow.cpp
        WelcomeWindow.h
        Tile.h
        Tile.cpp
        GameWindow.h
        GameWindow.cpp
        LeaderboardWindow.h
        LeaderboardWindow.cpp
)
target_compile_features(project3_minesweeper PRIVATE cxx_std_17)
target_link_libraries(project3_minesweeper PRIVATE SFML::Graphics)
