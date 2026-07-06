# tell CMake where to find googletest
file(TO_CMAKE_PATH $ENV{HOME} HOME_CMAKE)

# append GTest to the CMAKE_PREFIX_PATH and include GTestConfig.cmake to find libraries
list(APPEND CMAKE_PREFIX_PATH "${HOME_CMAKE}/OneDrive/Desktop/Spencer/Projects/opt/googletest/lib/cmake")
include(GoogleTest)

# find GTest
find_package(GTest REQUIRED)

# add tests
enable_testing()

add_executable(UDPTests test/UDPTests.cpp)
target_link_libraries(UDPTests PUBLIC GTest::gtest GTest::gtest_main ${ProjectName}-Common)

# Discover and run tests
gtest_discover_tests(UDPTests)