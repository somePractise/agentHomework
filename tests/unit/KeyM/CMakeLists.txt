add_executable(unit_keym test_keym.c)
target_link_libraries(unit_keym autosar_bsw)
add_test(NAME unit_keym COMMAND unit_keym)
