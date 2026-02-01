set(PROJECT_NAME "ProcWorld")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

cmake_minimum_required(VERSION 3.10)
project(proc_world)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_COMPILER g++)

include_directories(include)
file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.c")

add_executable(proc_world ${SOURCES})

find_package(glfw3 REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)

add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        ${CMAKE_BINARY_DIR}/assets
    COMMENT "Copying assets to output directory"
)
