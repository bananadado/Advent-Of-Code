cmake_minimum_required(VERSION 3.20)
project(AdventOfCode LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if (MSVC)
    add_compile_options(/W4)
else ()
    add_compile_options(-Wall -Wextra -Wshadow)
    # Debug builds: bounds-check std::vector/string operator[] (libstdc++), catches off-by-one grid bugs
    add_compile_definitions($<$<CONFIG:Debug>:_GLIBCXX_ASSERTIONS>)
endif ()

# One executable per day: <year>/NN.cpp -> target aocYYYY_NN
function(add_aoc_year year)
    file(GLOB days CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/${year}/[0-9][0-9].cpp")
    foreach (src IN LISTS days)
        get_filename_component(day "${src}" NAME_WE)
        set(target "aoc${year}_${day}")
        add_executable(${target} "${src}")
        target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/common")
        target_compile_definitions(${target} PRIVATE
                AOC_INPUT_DIR="${CMAKE_CURRENT_SOURCE_DIR}/${year}/inputs"
                AOC_DAY="${day}")
    endforeach ()
endfunction()

add_aoc_year(2026)
