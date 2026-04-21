add_executable(unit_dio test_dio.c)
target_link_libraries(unit_dio autosar_bsw)
add_test(NAME unit_dio COMMAND unit_dio)
