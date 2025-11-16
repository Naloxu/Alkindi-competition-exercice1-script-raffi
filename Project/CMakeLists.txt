cmake_minimum_required(VERSION 3.10)
project(Project C)

file(GLOB SOURCES "${PROJECT_SOURCE_DIR}/Src/*.c")

add_executable(Project ${SOURCES})
target_include_directories(Project PRIVATE "${PROJECT_SOURCE_DIR}/Inc")

if (WIN32)
    target_link_libraries(Project PRIVATE user32)
endif()
