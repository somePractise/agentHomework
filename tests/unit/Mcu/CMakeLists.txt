add_executable(unit_mcu test_mcu.c)
target_link_libraries(unit_mcu autosar_bsw)
add_test(NAME unit_mcu COMMAND unit_mcu)
