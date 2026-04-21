cmake_minimum_required(VERSION 3.5)
project(test_KeyM C)

add_executable(test_KeyM test_KeyM.c ${CMAKE_SOURCE_DIR}/src/KeyM/KeyM.c)
target_include_directories(test_KeyM PRIVATE ${CMAKE_SOURCE_DIR}/src/KeyM)

# Optional: add to test runner
if (TARGET ctest)
    add_test(NAME KeyM_test COMMAND test_KeyM)
endif()
