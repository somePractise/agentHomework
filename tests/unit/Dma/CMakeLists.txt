add_executable(unit_dma test_dma.c)
target_link_libraries(unit_dma autosar_bsw)
add_test(NAME unit_dma COMMAND unit_dma)
