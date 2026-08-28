cmake_minimum_required(VERSION 3.20)

project(my_best_shot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(my_best_shot
    main.cpp
    PhotoAnalyzer.cpp
)

target_link_libraries(my_best_shot
    PRIVATE
    ${OpenCV_LIBS}
)