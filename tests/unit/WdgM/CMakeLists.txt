add_executable(unit_wdgm test_wdgm.c)
target_link_libraries(unit_wdgm autosar_bsw)
add_test(NAME unit_wdgm COMMAND unit_wdgm)
