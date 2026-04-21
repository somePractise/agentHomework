add_executable(unit_cantp test_cantp.c)
target_link_libraries(unit_cantp autosar_bsw)
add_test(NAME unit_cantp COMMAND unit_cantp)
