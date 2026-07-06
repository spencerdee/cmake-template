cmake_minimum_required(VERSION 3.25)

include(cmake/globber.cmake)

# TODO: Change this to your project name
set(ProjectName "ProjectName")

# This is your project statement. You should always list languages;
# Listing the version is nice here since it sets lots of useful variables
project(${ProjectName} VERSION 1.0 LANGUAGES CXX)

# find packages
find_package(Threads REQUIRED)

# add library for common code
set(PATTERNS "*.cpp" "*.h" "*.hpp")
globber("${PATTERNS}")

add_library(${ProjectName}-Common STATIC ${SOURCE_FILES})
target_include_directories(${ProjectName}-Common PUBLIC ${CMAKE_SOURCE_DIR}/src/common)

# Add main executable
add_executable(${ProjectName} ${CMAKE_SOURCE_DIR}/src/main.cpp)
target_link_libraries(${ProjectName} PUBLIC ${ProjectName}-Common Threads::Threads ws2_32)

include(${CMAKE_SOURCE_DIR}/test/CMakeLists.txt)