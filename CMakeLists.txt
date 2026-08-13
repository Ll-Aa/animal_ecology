cmake_minimum_required(VERSION 3.16)
project(animal_ecology)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Threads REQUIRED)
add_executable(run_main
    main.cpp
    animal.cpp
    chicken.cpp
    dog.cpp
)
target_link_libraries(run_main PRIVATE Threads::Threads)
