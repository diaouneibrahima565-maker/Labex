cmake_minimum_required(VERSION 3.20)

project(Labex LANGUAGES CXX)

add_executable(labex
    main.cpp
    menu.cpp 
    library.cpp 
    storage.cpp  
)

target_compile_features(labex PRIVATE cxx_std_17)

target_compile_options(labex PRIVATE -Wall -Wextra)