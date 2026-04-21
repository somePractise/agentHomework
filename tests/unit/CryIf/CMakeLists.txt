add_executable(unit_cryif test_cryif.c)
target_link_libraries(unit_cryif autosar_bsw)
add_test(NAME unit_cryif COMMAND unit_cryif)
