cmake_minimum_required(VERSION 3.14)
project(uva_cpp)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
add_compile_options(-Wall -Wextra)

enable_testing()

file(GLOB mains CONFIGURE_DEPENDS src/uva/uhunt/c*/g*/p*/main.cpp)
foreach(main ${mains})
    get_filename_component(dir ${main} DIRECTORY)
    get_filename_component(problem ${dir} NAME)
    add_executable(${problem} ${main})

    file(GLOB inputs CONFIGURE_DEPENDS ${dir}/testcase/*.i)
    foreach(input ${inputs})
        get_filename_component(case ${input} NAME_WE)
        add_test(NAME ${problem}/${case}
                COMMAND ${CMAKE_COMMAND}
                -DEXE=$<TARGET_FILE:${problem}>
                -DIN=${input}
                -DANS=${dir}/testcase/${case}.o
                -DOUT=${CMAKE_BINARY_DIR}/results/${problem}/${case}.out
                -P ${CMAKE_SOURCE_DIR}/cmake/judge.cmake)
    endforeach()
endforeach()
