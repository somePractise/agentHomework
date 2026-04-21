add_executable(unit_stdtypes test_stdtypes.c)
target_include_directories(unit_stdtypes PRIVATE ${CMAKE_SOURCE_DIR}/src)
add_test(NAME unit_stdtypes COMMAND unit_stdtypes)
