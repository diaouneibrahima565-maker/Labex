cmake_minimum_required(VERSION 3.20)

project(Labex LANGUAGES CXX)

add_executable(labex
    main.cpp
    menu.cpp 
    library.cpp 
    storage.cpp
    database.cpp
)

target_compile_features(labex PRIVATE cxx_std_17)

target_compile_options(labex PRIVATE -Wall -Wextra)

# SQLite dependency
find_package(SQLite3 REQUIRED)

# Compatibility with CMake versions older than 4.3
if(NOT TARGET SQLite3::SQLite3)
    add_library(SQLite3::SQLite3 ALIAS SQLite::SQLite3)
endif()

target_link_libraries(labex PRIVATE SQLite3::SQLite3)

# Database search test
add_executable(database_test
        tests/database_test.cpp
)

target_compile_features(database_test PRIVATE cxx_std_17)
target_compile_options(database_test PRIVATE -Wall -Wextra)
target_link_libraries(database_test PRIVATE SQLite3::SQLite3)

# Database insertion test
add_executable(database_insert_test
        tests/database_insert_test.cpp
)

target_compile_features(database_insert_test PRIVATE cxx_std_17)
target_compile_options(database_insert_test PRIVATE -Wall -Wextra)
target_link_libraries(database_insert_test PRIVATE SQLite3::SQLite3)

# Database update test
add_executable(database_update_test
        tests/database_update_test.cpp
)

target_compile_features(database_update_test PRIVATE cxx_std_17)
target_compile_options(database_update_test PRIVATE -Wall -Wextra)
target_link_libraries(database_update_test PRIVATE SQLite3::SQLite3)

# Database deletion test
add_executable(database_delete_test
        tests/database_delete_test.cpp
)

target_compile_features(database_delete_test PRIVATE cxx_std_17)
target_compile_options(database_delete_test PRIVATE -Wall -Wextra)
target_link_libraries(database_delete_test PRIVATE SQLite3::SQLite3)

# Labex graphical interface

option(LABEX_BUILD_GUI "Build Labex graphical interface" OFF)

if(LABEX_BUILD_GUI)

    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    qt_add_executable(labex_gui
            gui/main.cpp
            gui/mainwindow.cpp
            gui/mainwindow.h
    )

    target_compile_features(labex_gui PRIVATE cxx_std_17)

    target_compile_options(labex_gui PRIVATE -Wall -Wextra)

    target_link_libraries(labex_gui PRIVATE Qt6::Widgets)

endif()