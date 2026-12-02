### Main CMakeLists.txt of the project.
cmake_minimum_required(VERSION 3.30)

# Project declaration.
project(json_parser
  VERSION 0.0
  LANGUAGES CXX
)

# Create the compile_commands.json (mostly for clangd).
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set the c++ version of the project.
set(CPP_VERSION cxx_std_20)

add_subdirectory(src/jparser)

# Main executable of the program.
add_executable(${PROJECT_NAME} src/main.cpp)

# Link with all the necessary units.
target_link_libraries(${PROJECT_NAME} PRIVATE jparser)

# Compilation options.
target_compile_options(${PROJECT_NAME} PRIVATE
  -Wall
  -Wextra 
  -pedantic 
)

# Use the c++20 standard.
target_compile_features(${PROJECT_NAME} PRIVATE ${CPP_VERSION})

# Macro definitions for the program.
target_compile_definitions(${PROJECT_NAME} PRIVATE
  PROJECT_VERSION="${PROJECT_VERSION}" # Version of the program.
)
