cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_STANDARD 11)

project(Robot_Navigator)

include_directories(include)

add_library(${PROJECT_NAME} STATIC
    src/Coordinates.cpp
    src/Maze.cpp
    src/Robot.cpp
    src/RandomRobot.cpp
    src/WavefrontRobot.cpp
)

add_executable(main src/main.cpp)

target_link_libraries(main ${PROJECT_NAME})