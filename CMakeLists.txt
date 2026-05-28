cmake_minimum_required(VERSION 3.14)
project(Boid_sim)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
)

FetchContent_MakeAvailable(raylib)

add_executable(Boid_sim Main.cpp
        Entity.cpp
        Boid.cpp
        Predator.cpp
)

target_link_libraries(Boid_sim PRIVATE raylib)