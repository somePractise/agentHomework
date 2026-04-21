add_executable(unit_cannm test_cannm.c)
target_link_libraries(unit_cannm autosar_bsw)
add_test(NAME unit_cannm COMMAND unit_cannm)
