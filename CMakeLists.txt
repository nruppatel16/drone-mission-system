cmake_minimum_required(VERSION 3.16)
project(DroneMissionSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SQLite3 REQUIRED)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(drone_mission ${SOURCES})

target_include_directories(drone_mission PRIVATE src)
target_link_libraries(drone_mission SQLite::SQLite3)

add_custom_command(TARGET drone_mission POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/logs)
