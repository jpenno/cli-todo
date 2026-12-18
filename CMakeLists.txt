cmake_minimum_required(VERSION 3.25)

project(cpp23_starter
    VERSION 0.1.0
    DESCRIPTION "A small C++23 starter project"
    LANGUAGES CXX
)

include(CTest)

option(MY_PROJECT_ENABLE_SANITIZERS "Enable AddressSanitizer and UBSan" OFF)
option(MY_PROJECT_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

add_library(project_options INTERFACE)
target_compile_features(project_options INTERFACE cxx_std_23)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(project_options INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
    )

    if(MY_PROJECT_WARNINGS_AS_ERRORS)
        target_compile_options(project_options INTERFACE -Werror)
    endif()

    if(MY_PROJECT_ENABLE_SANITIZERS)
        target_compile_options(project_options INTERFACE
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
        )
        target_link_options(project_options INTERFACE
            -fsanitize=address,undefined
        )
    endif()
endif()

add_library(cpp23_starter_lib
    src/cli.cpp
    src/storage.cpp
    src/task_manager.cpp
)

target_include_directories(cpp23_starter_lib
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(cpp23_starter_lib
    PUBLIC project_options
)

add_executable(cpp23_starter
    src/main.cpp
)

target_link_libraries(cpp23_starter
    PRIVATE cpp23_starter_lib
)

if(BUILD_TESTING)
    find_package(Catch2 3 REQUIRED)

    add_executable(unit_tests
        tests/storage_test.cpp
        tests/task_manager_test.cpp
        tests/cli_test.cpp
    )

    target_link_libraries(unit_tests
        PRIVATE
            cpp23_starter_lib
            Catch2::Catch2WithMain
    )

    include(Catch)
    catch_discover_tests(unit_tests)
endif()
