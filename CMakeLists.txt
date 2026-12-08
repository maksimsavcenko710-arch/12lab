cmake_minimum_required(VERSION 3.14)
project(lab12_tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Тести для lab12_1.cpp
add_executable(test_lab12_1 test_lab12_1.cpp)
target_include_directories(test_lab12_1 PRIVATE "/home/m/Документы/cpp pr/12lab")
target_link_libraries(test_lab12_1 PRIVATE GTest::gtest_main)

# Тести для lab12_2B.cpp
add_executable(test_lab12_2B test_lab12_2B.cpp)
target_include_directories(test_lab12_2B PRIVATE "/home/m/Загрузки")
target_link_libraries(test_lab12_2B PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(test_lab12_1)
gtest_discover_tests(test_lab12_2B)
