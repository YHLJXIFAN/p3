cmake_minimum_required(VERSION 3.10)
project(Snake)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Snake
    main.cpp
    Game.cpp
    Renderer.cpp
    Input.cpp
)

if(WIN32)
    target_link_libraries(Snake PRIVATE user32)
endif()