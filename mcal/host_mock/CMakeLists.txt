cmake_minimum_required(VERSION 3.15)

# This CMakeLists file is intentionally minimal. The top-level CMakeLists.txt
# will include the files globbed from mcal/host_mock when -DDISABLE_TARGET_MCAL=ON.

add_library(mcal_host_mock STATIC
    Can_mock.c
    Port_mock.c
    Mcu_mock.c
)

target_include_directories(mcal_host_mock PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/mcal/include   # Can_Arch.h, Mcu_Arch.h, Port_Arch.h seam headers
    ${CMAKE_SOURCE_DIR}/include        # Std_Types.h
)
