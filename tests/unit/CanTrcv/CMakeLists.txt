add_executable(unit_cantrcv test_cantrcv.c)
target_link_libraries(unit_cantrcv autosar_bsw)
add_test(NAME unit_cantrcv COMMAND unit_cantrcv)
