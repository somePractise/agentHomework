cmake_minimum_required(VERSION 3.15)

# Legacy/alternate build tree under autosar_vs/ defines overlapping unit_* targets.
# Keep it opt-in to avoid target name collisions with tests/unit/.
option(ENABLE_AUTOSAR_VS "Build legacy autosar_vs targets/tests" OFF)

# Unit tests
add_subdirectory(unit)
if(ENABLE_AUTOSAR_VS)
	add_subdirectory(../autosar_vs autosar_vs)
endif()
# add_subdirectory(integration)
# add_subdirectory(system)

