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
target_link_libraries(UDPTests PUBLIC GTest::gtest GTest::gtest_main GTest::gmock ${ProjectName}-Common)

add_executable(BaseClassThreadTests test/BaseClassThreadTests.cpp)
target_link_libraries(BaseClassThreadTests PUBLIC GTest::gtest GTest::gtest_main GTest::gmock ${ProjectName}-Common)

add_executable(CountingSemaphoreTests test/CountingSemaphoreTests.cpp)
target_link_libraries(CountingSemaphoreTests PUBLIC GTest::gtest GTest::gtest_main GTest::gmock ${ProjectName}-Common)

add_executable(RingQueueTests test/RingQueueTests.cpp)
target_link_libraries(RingQueueTests PUBLIC GTest::gtest GTest::gtest_main GTest::gmock ${ProjectName}-Common)

add_executable(SemaphoredMultiplexerTests test/SemaphoredMultiplexerTests.cpp)
target_link_libraries(SemaphoredMultiplexerTests PUBLIC GTest::gtest GTest::gtest_main GTest::gmock ${ProjectName}-Common)

set(ALL_TEST_LIST UDPTests BaseClassThreadTests CountingSemaphoreTests RingQueueTests SemaphoredMultiplexerTests)
set(ALL_TEST_RUN "")

foreach(TEST IN LISTS ALL_TEST_LIST)
    gtest_discover_tests(${TEST})
    list(APPEND ALL_TEST_RUN COMMAND $<TARGET_FILE:${TEST}>)
endforeach()

add_custom_target(${ProjectName}-Tests
    ${ALL_TEST_RUN}
    DEPENDS ${ALL_TEST_LIST}
    COMMENT "Running all tests"
    VERBATIM
)
