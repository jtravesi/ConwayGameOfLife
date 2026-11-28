cmake_minimum_required(VERSION 3.28)

project(ConwayGameOfLife VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# SFML 3 is downloaded and built as static libraries by default, so the
# program builds anywhere without installing SFML first. Distro packagers
# can turn this off to link against a system-wide SFML 3 instead.
option(LIFE_USE_SYSTEM_SFML "Use an installed SFML 3 instead of downloading it" OFF)

if(LIFE_USE_SYSTEM_SFML)
    find_package(SFML 3 REQUIRED COMPONENTS Graphics)
else()
    include(FetchContent)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.1.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
    FetchContent_MakeAvailable(SFML)
endif()

add_executable(life
    src/main.cpp
    src/Application.cpp
    src/Board.cpp)

target_link_libraries(life PRIVATE SFML::Graphics)

if(MSVC)
    target_compile_options(life PRIVATE /W4)
else()
    target_compile_options(life PRIVATE -Wall -Wextra -Wpedantic)
endif()

# On Windows, open no console window in release builds.
if(WIN32)
    set_target_properties(life PROPERTIES WIN32_EXECUTABLE $<CONFIG:Release>)
    target_link_libraries(life PRIVATE SFML::Main)
endif()

# The program loads Config/ and Fonts/ from the working directory, so copy
# them next to the executable to run it from the build directory.
add_custom_command(TARGET life POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/Config $<TARGET_FILE_DIR:life>/Config
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/Fonts $<TARGET_FILE_DIR:life>/Fonts)

install(TARGETS life RUNTIME DESTINATION .)
