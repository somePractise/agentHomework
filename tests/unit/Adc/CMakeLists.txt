add_executable(unit_adc test_adc.c)
target_link_libraries(unit_adc autosar_bsw)
add_test(NAME unit_adc COMMAND unit_adc)
