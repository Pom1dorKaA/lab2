cmake_minimum_required(VERSION 3.10)
project(thirteen)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror=maybe-uninitialized")

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(thirteen_lib src/thirteen.cpp)
target_include_directories(thirteen_lib PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_executable(${CMAKE_PROJECT_NAME} src/main.cpp)


target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE thirteen_lib)

enable_testing()

add_executable(tests test/tests.cpp)
target_link_libraries(tests thirteen_lib gtest_main)

add_test(NAME MyProjectTests COMMAND tests)