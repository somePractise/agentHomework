# BUILD.md — MiniAUTOSAR build reference

Two build paths, both driven by CMake: a **host-mock smoke** (Windows/Linux,
MinGW/GCC, ~30-second rebuild, 23 unit tests) and the **TC377 target build**
(HighTec TriCore GCC, iLLD V1.21.0, produces `app.elf`).

## Prerequisites

| Tool | Version | Source |
|---|---|---|
| CMake | ≥ 3.15 (tested 4.3.1) | `winget install Kitware.CMake` or distro package |
| MinGW gcc | 15.2.0 | `C:\msys64\mingw64\bin` (Windows), distro gcc (Linux) — host builds |
| HighTec TriCore GCC | v4.9.3.0-infineon-1.0 | https://free-entry-toolchain.hightec-rt.com/ — target builds |
| iLLD TC3xx | V1.21.0 @ a6ec6bb | `git clone https://github.com/Infineon/illd_release_tc3x.git` — target builds |

Windows target builds additionally need:
- `RLM_LICENSE` environment variable pointing at the HighTec license folder
  (typically `C:\HighTec\licenses` — the installer does NOT set this automatically
  and the compiler fails with RLM error code -102 without it).
  One-time:
  ```powershell
  setx RLM_LICENSE C:\HighTec\licenses
  ```

## CMake options

| Option | Default | Purpose |
|---|---|---|
| `DISABLE_TARGET_MCAL` | `OFF` | `ON` replaces the target iLLD-backed MCAL sources with host-mock equivalents in `mcal/host_mock/`. Host CI uses this. Target builds of `app.elf` require `OFF`. |
| `ENABLE_COVERAGE` | `OFF` | Adds `-O0 -g --coverage` (gcov). GCC/Clang only. Host CI coverage evidence path. |
| `iLLD_ROOT` | *(unset)* | Absolute path to the iLLD repo root (the one that contains `src/BaseSw/iLLD/TC3xx/...`). **Required** when `DISABLE_TARGET_MCAL=OFF`. A non-empty value is enforced at configure time — empty or stale cache entries fail fast per ADR-003. |
| `CMAKE_TOOLCHAIN_FILE` | *(unset)* | Set to `cmake/toolchain-tricore-hightec.cmake` for TC377 cross-compile. The toolchain file auto-detects the HighTec prefix (`tricore-` for the Infineon-branded distribution, `tricore-elf-` for the legacy community tier). |
| `TRICORE_TOOLCHAIN_PREFIX` | *(auto-detected)* | Override when both HighTec prefixes are installed or the binaries are off PATH. Example: `-DTRICORE_TOOLCHAIN_PREFIX="C:/HighTec/toolchains/tricore/v4.9.3.0-infineon-1.0/bin/tricore-"`. |
| `TRICORE_LINKER_SCRIPT` | `target/tc377/tc377.ld` | Override the TC377 memory map. Use a HighTec-provided or iLLD-provided script for custom boards; otherwise leave alone. |

## Host-mock smoke (CI path)

Windows / PowerShell:
```powershell
cd 'D:\Autosar VSCODe'
$env:Path = 'C:\msys64\mingw64\bin;C:\Program Files\CMake\bin;' + $env:Path

python tools\generate_config.py --input-dir config\modules --output generated
cmake -B build_host -G 'MinGW Makefiles' `
      -DDISABLE_TARGET_MCAL=ON `
      -DCMAKE_C_COMPILER='C:/msys64/mingw64/bin/gcc.exe'
cmake --build build_host
cd build_host; ctest
```
Expected: `100% tests passed, 0 tests failed out of 23` (~30 s).

Linux / bash is equivalent with a normal `Unix Makefiles` generator and the
system `gcc`.

## TC377 target build (produces `app.elf`)

Windows / PowerShell (the HighTec + MinGW dependency-chain paths shown are for
the standard Infineon-branded installer; override per your setup):

```powershell
cd 'D:\Autosar VSCODe'
$env:Path = 'C:\HighTec\toolchains\tricore\v4.9.3.0-infineon-1.0\bin;C:\msys64\mingw64\bin;C:\Program Files\CMake\bin;' + $env:Path
$env:RLM_LICENSE = 'C:\HighTec\licenses'

# One-time: clone iLLD V1.21.0
git clone https://github.com/Infineon/illd_release_tc3x.git third_party/illd_release_tc3x
cd third_party/illd_release_tc3x; git checkout a6ec6bb; cd ../..

cmake -B build_tc377 -G 'MinGW Makefiles' `
      -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-tricore-hightec.cmake `
      -DDISABLE_TARGET_MCAL=OFF `
      -DiLLD_ROOT='D:/Autosar VSCODe/third_party/illd_release_tc3x'
cmake --build build_tc377 --target app
```

Expected: `[100%] Built target app`, `build_tc377/app` present.

Verify the ELF is a TriCore binary:
```powershell
& 'C:\HighTec\toolchains\tricore\v4.9.3.0-infineon-1.0\bin\tricore-objdump.exe' -f build_tc377/app
# architecture: TriCore:V1_6_2, EXEC_P, start 0x80000020
```

Section sizes:
```powershell
& 'C:\HighTec\toolchains\tricore\v4.9.3.0-infineon-1.0\bin\tricore-size.exe' build_tc377/app
# text ~75 KB / data 60 B / bss ~50 KB / total ~125 KB
```

## Troubleshooting

| Symptom | Likely cause | Fix |
|---|---|---|
| `tricore-gcc: not found` / `tricore-elf-gcc: not found` | Not on PATH | Add `<install>/bin` to PATH |
| `error: license check failed` (RLM -102) | `RLM_LICENSE` env var unset | `setx RLM_LICENSE C:\HighTec\licenses` (Windows) / `export RLM_LICENSE=...` (Linux) |
| `unrecognized command line option '-mhard-float'` | Stale toolchain file expecting pre-v4.9 flag | Already removed — FPU ABI follows `-mcpu=tc37xx` implicitly |
| `No such file or directory` on the linker script, path contains a space | Space in `"C:/Autosar VSCODe/..."` splitting the `-Wl,-T,` argument | Already fixed — `-Wl,-T,"..."` quoting in the toolchain file |
| `redeclaration of memory region PFLASH0` / spurious `.cpu2_stubs` overflow | Linker script being added twice to the ld command line | Already fixed — single `set(CACHE)` for `CMAKE_EXE_LINKER_FLAGS_INIT` |
| `error: CMake was unable to find a build program corresponding to "Unix Makefiles"` on Windows | MinGW make not on PATH | Add `C:\msys64\mingw64\bin` to PATH or use `-G 'MinGW Makefiles'` |
| `FATAL_ERROR: DISABLE_TARGET_MCAL=OFF but iLLD_ROOT is not set` | iLLD location not given for target build | Pass `-DiLLD_ROOT=<path>` or switch to `-DDISABLE_TARGET_MCAL=ON` |

## Related documents

- `docs/TOOLCHAIN_SETUP.md` — HighTec toolchain install walkthrough (Windows + Linux).
- `docs/TARGET_VERIFICATION_CHECKLIST.md` — on-hardware validation steps after `app.elf` builds.
- `docs/adr/ADR-001-mcal-strategy.md` — iLLD hybrid decision, why `DISABLE_TARGET_MCAL` exists.
- `docs/adr/ADR-002-toolchain.md` — HighTec vs. Tasking choice.
- `HERE_BE_DRAGONS.md` — known unresolved issues; read before making hardware claims.
