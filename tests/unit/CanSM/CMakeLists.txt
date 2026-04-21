cmake_minimum_required(VERSION 3.5)
project(tests_CanSM C)

add_executable(test_cansm test_cansm.c)

target_include_directories(test_cansm PRIVATE ${CMAKE_SOURCE_DIR}/autosar_vs/include)

# If you have a test framework or linkable CanSM library, link it here.
# target_link_libraries(test_cansm PRIVATE CanSM_lib)
add_executable(unit_cansm test_cansm.c)
target_link_libraries(unit_cansm autosar_bsw)
add_test(NAME unit_cansm COMMAND unit_cansm)
