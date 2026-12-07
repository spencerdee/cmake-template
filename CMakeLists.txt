cmake_minimum_required(VERSION 3.25)

include(cmake/globber.cmake)

# TODO: Change this to your project name
set(ProjectName "Spencer-Template")

# This is your project statement. You should always list languages;
# Listing the version is nice here since it sets lots of useful variables
project(${ProjectName} VERSION 1.0 LANGUAGES CXX)

# find packages
find_package(Threads REQUIRED)

# add library for common code
set(PATTERNS "*.cpp" "*.h" "*.hpp")
globber("${PATTERNS}" "${CMAKE_SOURCE_DIR}/src/common")

add_library(${ProjectName}-Common STATIC ${SOURCE_FILES})
target_include_directories(${ProjectName}-Common INTERFACE ${CMAKE_SOURCE_DIR}/src/common)

# Add server executable
add_executable(${ProjectName}-Server ${CMAKE_SOURCE_DIR}/src/rasping-server/main.cpp)
target_link_libraries(${ProjectName}-Server PUBLIC ${ProjectName}-Common Threads::Threads)

# Add client executable
add_executable(${ProjectName}-Client ${CMAKE_SOURCE_DIR}/src/rasping-client/main.cpp)
target_link_libraries(${ProjectName}-Client PUBLIC ${ProjectName}-Common Threads::Threads)

include(${CMAKE_SOURCE_DIR}/test/CMakeLists.txt)