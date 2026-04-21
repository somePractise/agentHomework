add_executable(unit_stdtypes test_stdtypes.c)
target_link_libraries(unit_stdtypes autosar_bsw)
add_test(NAME unit_stdtypes COMMAND unit_stdtypes)
