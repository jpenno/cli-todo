cmake_minimum_required(VERSION 3.25)

project(cli_todo
    VERSION 0.1.0
    DESCRIPTION "A command-line todo application"
    LANGUAGES CXX
)

include(FetchContent)
include(CTest)
find_package(SQLite3 REQUIRED)

# UUID
FetchContent_Declare(
    stduuid
    GIT_REPOSITORY https://github.com/mariusbancila/stduuid.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

set(UUID_USING_CXX20_SPAN ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(stduuid)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler options
add_library(project_options INTERFACE)

target_compile_options(project_options INTERFACE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wsign-conversion
    -Wshadow
    -Wformat=2
)

# Treat warnings as errors
option(
    PROJECT_WARNINGS_AS_ERRORS
    "Treat compiler warnings as errors"
    OFF
)

if(PROJECT_WARNINGS_AS_ERRORS)
    target_compile_options(project_options INTERFACE
        -Werror
    )
endif()

# Sanitizers
if(ENABLE_SANITIZERS)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(project_options INTERFACE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )
        target_link_options(project_options INTERFACE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )
    else()
        message(FATAL_ERROR "ENABLE_SANITIZERS requires Clang or GCC")
    endif()
endif()

# Project library
add_library(${PROJECT_NAME}_lib
    src/cli.cpp
    src/storage/memory_storage.cpp
    src/storage/local_storage.cpp
    src/storage/sqlite_storage.cpp
    src/task_manager.cpp
)

target_include_directories(${PROJECT_NAME}_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME}_lib
    PUBLIC
    project_options
    stduuid
    SQLite3::SQLite3
)

# Application
add_executable(${PROJECT_NAME}
    src/main.cpp
)

file(GENERATE
    OUTPUT "${CMAKE_BINARY_DIR}/run-path.txt"
    CONTENT "$<TARGET_FILE:${PROJECT_NAME}>\n"
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE ${PROJECT_NAME}_lib
)

# Tests
if(BUILD_TESTING)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.8.1
        GIT_SHALLOW TRUE
    )

    FetchContent_MakeAvailable(Catch2)

    add_executable(${PROJECT_NAME}_tests
        tests/cli_test.cpp
        tests/storage_test.cpp
        tests/sqlite_storage_test.cpp
        tests/task_manager_test.cpp
    )

    target_link_libraries(${PROJECT_NAME}_tests
        PRIVATE
            ${PROJECT_NAME}_lib
            Catch2::Catch2WithMain
    )

    include(Catch)
    catch_discover_tests(
        ${PROJECT_NAME}_tests
        EXTRA_ARGS --verbosity high
    )
endif()
