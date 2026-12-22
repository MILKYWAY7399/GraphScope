
cmake_minimum_required(VERSION 3.16)

project(GraphScope VERSION 1.0 LANGUAGES CXX)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(nlohmann_json CONFIG REQUIRED)
find_package(raylib CONFIG REQUIRED)

# Executable
add_executable(GraphScope
    src/main.cpp
    src/graph.cpp
    src/json_parser.cpp
    src/renderer.cpp
)

# Include directory
target_include_directories(GraphScope PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

# Link dependencies
target_link_libraries(GraphScope PRIVATE
    nlohmann_json::nlohmann_json
    raylib
)

# Compiler warnings
if(MSVC)
    target_compile_options(GraphScope PRIVATE /W4)
else()
    target_compile_options(GraphScope PRIVATE -Wall -Wextra -Wpedantic)
endif()
