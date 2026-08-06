cmake_minimum_required(VERSION 3.16)
project(animal_ecology)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(run_main
    main.cpp
    animal.cpp
    chicken.cpp
    dog.cpp
)
