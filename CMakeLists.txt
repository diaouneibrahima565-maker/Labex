cmake_minimum_required(VERSION 3.20)

project(Labex LANGUAGES CXX)

add_executable(labex
    main.cpp
    menu.cpp
    library.cpp
    storage.cpp
)

target_compile_features(labex PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(labex PRIVATE /W4)
else()
    target_compile_options(labex PRIVATE -Wall -Wextra)
endif()

include(CTest)
if(BUILD_TESTING)
    add_test(NAME library_smoke
        COMMAND "${CMAKE_COMMAND}" "-DLABEX=$<TARGET_FILE:labex>"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/library_smoke.cmake")
endif()
