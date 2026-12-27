cmake_minimum_required(VERSION 3.21)
project(DuckDuckRun LANGUAGES C CXX)

# The folder of the engine. Give it once: cmake -S . -B build -DVIZPSYCHE_DIR=<path to vis-psyche>
set(VIZPSYCHE_DIR "" CACHE PATH "Folder of the VizPsyche repository")

# On Windows, a program finds the engine library only in its own folder
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_subdirectory(${VIZPSYCHE_DIR} vis-psyche)

vizpsyche_add_game(DuckDuckRun DuckDuckRun.vizproject src/DuckDuckRun.cpp)
