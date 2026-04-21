add_executable(test_ComM
    test_ComM.c
    ../../src/ComM/ComM.c
)

target_include_directories(test_ComM PRIVATE
    ../../src/ComM
)

add_test(NAME test_ComM COMMAND test_ComM)
add_executable(unit_comm test_comm.c)
target_link_libraries(unit_comm autosar_bsw)
add_test(NAME unit_comm COMMAND unit_comm)
