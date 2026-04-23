cmake_minimum_required(VERSION 3.10)
project(KineticFacadeSimulator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add all source files
file(GLOB SOURCES "src/*.cpp")

add_executable(KineticFacadeSimulator ${SOURCES})
