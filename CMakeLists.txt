set(PROJECT_NAME "proc_world")

cmake_minimum_required(VERSION 3.10)
project(${PROJECT_NAME} LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.c")

add_executable(proc_world ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE "include")

find_package(glfw3 REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)

find_package(Bullet REQUIRED)
target_include_directories(proc_world PRIVATE ${BULLET_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${BULLET_LIBRARIES})

add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        ${CMAKE_BINARY_DIR}/assets
    COMMENT "Copying assets to output directory"
)
