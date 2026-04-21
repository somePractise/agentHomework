add_executable(unit_crypto test_crypto.c)
target_link_libraries(unit_crypto autosar_bsw)
add_test(NAME unit_crypto COMMAND unit_crypto)
