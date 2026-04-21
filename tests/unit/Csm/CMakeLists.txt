add_executable(unit_csm test_csm.c)
target_link_libraries(unit_csm autosar_bsw)
add_test(NAME unit_csm COMMAND unit_csm)
