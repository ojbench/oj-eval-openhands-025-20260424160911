

cmake_minimum_required(VERSION 3.10)
project(plagiarism_detection)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O2 -Wall -Wextra -Wpedantic")

# Create executables
add_executable(cheat cheat.cpp)
add_executable(anticheat anticheat.cpp)

# Create submission files
add_custom_command(
    TARGET cheat POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:cheat> ${CMAKE_SOURCE_DIR}/cheat-submit.cpp
    COMMENT "Copying cheat executable to cheat-submit.cpp"
)

add_custom_command(
    TARGET anticheat POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:anticheat> ${CMAKE_SOURCE_DIR}/anticheat-submit.cpp
    COMMENT "Copying anticheat executable to anticheat-submit.cpp"
)

