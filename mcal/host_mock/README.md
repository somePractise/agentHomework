Host MCAL mocks
================

This directory contains minimal host mocks for MCAL interfaces to enable host builds and CI without the TriCore toolchain.

Usage
- Build with CMake flag: `-DDISABLE_TARGET_MCAL=ON` to use these mocks instead of `mcal/TC3xx` sources.
