cmake_minimum_required(VERSION 3.16)
project(Lab08Hashing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab08
    main.cpp
    Labs/Week08.cpp
    Hash/HashFunctions.cpp
    Hash/HashTableChaining.cpp
    Hash/HashTableOpen.cpp
)

target_compile_options(lab08 PRIVATE -Wall -Wextra -Wpedantic)
