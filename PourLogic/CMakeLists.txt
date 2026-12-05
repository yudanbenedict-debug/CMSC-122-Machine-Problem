cmake_minimum_required(VERSION 3.28)
project(PourLogic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Release by default: the BFS solver is much faster with optimizations on
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

# By default CMake downloads and builds SFML 3 for you (needs internet the first time).
# If you already installed SFML 3, configure with -DPOURLOGIC_SYSTEM_SFML=ON instead.
option(POURLOGIC_SYSTEM_SFML "Use an SFML 3 that's already installed" OFF)

if(POURLOGIC_SYSTEM_SFML)
    find_package(SFML 3 REQUIRED COMPONENTS Graphics Audio)
else()
    include(FetchContent)
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
    set(SFML_BUILD_AUDIO ON CACHE BOOL "" FORCE)
    set(SFML_USE_SYSTEM_DEPS OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(SFML)
endif()

# game logic (no SFML) - can also be tested on its own
add_library(pourlogic_logic
    src/logic/Tube.cpp
    src/logic/Board.cpp
    src/logic/Solver.cpp
    src/logic/StateTable.cpp
    src/logic/Levels.cpp
    src/logic/SaveFile.cpp
    src/logic/GameSession.cpp)
target_include_directories(pourlogic_logic PUBLIC src/logic)

# the game window
add_executable(PourLogic src/main/main.cpp src/gui/Game.cpp src/gui/Ui.cpp)
target_link_libraries(PourLogic PRIVATE pourlogic_logic SFML::Graphics SFML::Audio)

# console tests
add_executable(testing src/main/testing.cpp)
target_link_libraries(testing PRIVATE pourlogic_logic)
add_executable(solverTest src/main/solverTest.cpp)
target_link_libraries(solverTest PRIVATE pourlogic_logic)
add_executable(dataStructuresTest src/main/dataStructuresTest.cpp)
target_link_libraries(dataStructuresTest PRIVATE pourlogic_logic)
add_executable(sessionTest src/main/sessionTest.cpp)
target_link_libraries(sessionTest PRIVATE pourlogic_logic)

if(MSVC)
    target_compile_options(PourLogic PRIVATE /W4 /utf-8)
else()
    target_compile_options(PourLogic PRIVATE -Wall -Wextra)
endif()

# copy fonts next to the exe so it can find them
add_custom_command(TARGET PourLogic POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:PourLogic>/assets)
