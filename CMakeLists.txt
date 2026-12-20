cmake_minimum_required(VERSION 3.20)
project(CarServiceSolution LANGUAGES CXX)

if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

add_library(core STATIC
    include/Service.h src/Service.cpp
    include/ServiceCatalog.h src/ServiceCatalog.cpp
    include/Date.h src/Date.cpp
    include/Repair.h src/Repair.cpp
    include/Painting.h src/Painting.cpp
    include/Washing.h src/Washing.cpp
    include/DryCleaning.h src/DryCleaning.cpp
    include/Tuning.h src/Tuning.cpp
    include/Person.h src/Person.cpp
    include/Master.h src/Master.cpp
    include/Work.h src/Work.cpp
    include/Car.h src/Car.cpp
    include/Client.h src/Client.cpp
    include/CarService.h src/CarService.cpp
)
target_include_directories(core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE core)

include(FetchContent)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_Declare(googletest
    URL https://codeload.github.com/google/googletest/zip/refs/tags/v1.17.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(tests test/test.cpp)
target_link_libraries(tests PRIVATE core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(tests)

foreach(target core main tests)
    if(MSVC)
        target_compile_options(${target} PRIVATE /utf-8 /W4 /permissive-)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endforeach()
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT main)
