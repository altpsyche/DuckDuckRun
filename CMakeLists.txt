cmake_minimum_required(VERSION 3.21)
project(DuckDuckRun LANGUAGES CXX)

# The installed engine. Give its folder once: cmake -S . -B build -DCMAKE_PREFIX_PATH=<folder of the package>
find_package(VizPsyche 1.0 REQUIRED)

vizpsyche_add_game(DuckDuckRun DuckDuckRun.vizproject src/DuckDuckRun.cpp)
