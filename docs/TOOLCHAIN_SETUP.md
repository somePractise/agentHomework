# TOOLCHAIN_SETUP.md

HighTec GCC for TriCore — installation and first build.
Covers the free community tier: the **community build path** per [ADR-002](adr/ADR-002-toolchain.md).
Functional builds only — no ISO 26262 credit. The qualified Safety Compiler tier will be
added in `cmake/toolchain-tricore-hightec-safety.cmake` (Phase 3, ADR-002).

---

## 1. Download

Free tier download: https://free-entry-toolchain.hightec-rt.com/

Registration required (email). Provides:
- Windows installer (.exe) — for host machines running Windows 10/11
- Linux tar.gz — for CI runners (Ubuntu 20.04+, tested)
- macOS is not supported by HighTec (use a Linux VM or CI runner for cross-compile)

**Version to use:** use v4.9.3.x or newer (v4.9+ required for `-mcpu=tc37xx`).
HighTec releases have shipped under two naming conventions:
- Legacy community tier: `vX.Y.Z.W-tricore`, binary prefix `tricore-elf-*`
- Infineon-branded free entry (current): `vX.Y.Z.W-infineon-N.0`, binary prefix `tricore-*` (no `-elf-`)

The CMake toolchain file `cmake/toolchain-tricore-hightec.cmake` auto-detects
whichever prefix is on PATH. Override with `-DTRICORE_TOOLCHAIN_PREFIX=<bin>/<prefix>`
if both are installed or the installer placed the binaries off PATH.

Version pinning will be added to `mcal/TC3xx/` when iLLD integration lands (ADR-001 Phase 2).

---

## 2. Install — Windows

1. Run the downloaded installer as Administrator.
2. Accept the default install path or use `C:\HighTec\toolchains\tricore\v<version>`.
3. When prompted, select **TriCore** as the target architecture.
4. Add to PATH — either via the installer option or manually:
   ```
   C:\HighTec\toolchains\tricore\v<version>\bin
   ```
5. **Set the RLM license environment variable.** The Infineon-branded installer
   ships a valid license file but does NOT export the `RLM_LICENSE` variable on
   its own, so the compiler fails with `error: license check failed` (RLM error
   code -102) on first use. Point the variable at the default licenses folder:
   ```powershell
   # PowerShell, machine-wide
   [Environment]::SetEnvironmentVariable('RLM_LICENSE', 'C:\HighTec\licenses', 'User')
   ```
   or, ad-hoc per session:
   ```powershell
   $env:RLM_LICENSE = 'C:\HighTec\licenses'
   ```
6. Open a new terminal and verify:
   ```
   tricore-gcc --version        # Infineon-branded v4.9.3.x-infineon-*
   # OR
   tricore-elf-gcc --version    # legacy community tier
   ```
   Expected output: `tricore-gcc.exe (HighTec Release HDP-v4.9.3.0-infineon-...) 4.9.4 ...`

---

## 3. Install — Linux (Ubuntu 20.04+)

```bash
# Download (replace <version> and <arch> with actual values from the download page)
wget https://free-entry-toolchain.hightec-rt.com/packages/tricore-elf-gcc-<version>-x86_64-linux.tar.gz

# Extract to /opt
sudo mkdir -p /opt/hightec
sudo tar -xzf tricore-elf-gcc-<version>-x86_64-linux.tar.gz -C /opt/hightec

# Add to PATH (add to ~/.bashrc or /etc/environment for persistence)
export PATH="/opt/hightec/tricore-elf-gcc-<version>/bin:$PATH"

# Verify
tricore-elf-gcc --version
```

---

## 4. First build

```bash
# From the repo root
cmake -B build_tc377 \
      -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-tricore-hightec.cmake \
      -DDISABLE_TARGET_MCAL=OFF \
      -DCMAKE_BUILD_TYPE=Debug

cmake --build build_tc377 2>&1 | tee build_tc377.log

# Verify the output is a TriCore ELF (not a host binary)
tricore-elf-objdump -f build_tc377/app.elf | head -5
# Expected: architecture: tricore, ...
```

**If toolchain is not on PATH**, pass the prefix explicitly:
```bash
cmake -B build_tc377 \
      -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-tricore-hightec.cmake \
      -DTRICORE_TOOLCHAIN_PREFIX="C:/HighTec/toolchains/tricore/v<version>/bin/tricore-elf-" \
      ...
```

**Custom linker script:** the default linker script is `target/tc377/tc377.ld`.
If you have a HighTec-provided or iLLD-provided linker script that matches your exact
board layout, override with:
```bash
-DTRICORE_LINKER_SCRIPT=/path/to/your/tc377_board.ld
```

---

## 5. iLLD integration

iLLD TC3xx integration is planned for ADR-001 Phase 2 (iLLD adapter layer).
CMake does not yet consume an `iLLD_ROOT` variable — do not pass `-DiLLD_ROOT` until
the iLLD CMake integration is implemented.

When ready, iLLD can be downloaded from the Infineon website (search "iLLD TC3xx",
registration required). Read the iLLD license terms before downloading — see ADR-001
licensing verification section.

---

## 6. Phase 1.5 smoke test (required per ADR-002)

Before committing the toolchain file as "working", verify a minimal binary runs on
physical TC377 hardware:

1. Build with the free tier (step 4 above)
2. Flash using HITEX DAVE / Segger J-Link / UDE — see TARGET_VERIFICATION_CHECKLIST.md Steps 1–2
3. Confirm the device reaches `main()` without trap or reset

Only after this passes is the toolchain file considered validated for TC377.

---

## 7. Safety note

**Builds produced with the free community tier carry no ISO 26262 credit.**
Free-tier binaries may not be used as safety evidence, as input to a qualification
dossier, or as release artifacts for any safety-relevant delivery.

For safety builds, obtain the HighTec Safety Compiler (commercial tier) and use
`cmake/toolchain-tricore-hightec-safety.cmake` (to be created in Phase 3 per ADR-002).

---

## 8. Troubleshooting

| Symptom | Likely cause | Fix |
|---|---|---|
| `tricore-gcc: not found` / `tricore-elf-gcc: not found` | Not on PATH | Add `<install>/bin` to PATH |
| `error: license check failed` (RLM -102) | `RLM_LICENSE` env var unset | `setx RLM_LICENSE C:\HighTec\licenses` (or export on Linux) |
| `unrecognized command line option '-mhard-float'` | HighTec v4.9.x doesn't expose this flag | Already removed — FPU ABI follows `-mcpu=tc37xx` implicitly |
| `cannot find -lc` | Missing TriCore newlib | Reinstall HighTec, select all components |
| `unrecognized -mcpu=tc37xx` | Old toolchain version | Upgrade to v4.9+ |
| ELF is x86, not TriCore | Wrong toolchain file used | Verify `-DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-tricore-hightec.cmake` |
| Linker script not found | tc377.ld missing or wrong path | Check `target/tc377/tc377.ld` exists; override with `-DTRICORE_LINKER_SCRIPT=` |
| `No such file or directory` on the linker script with a space | Unquoted path with space | Already fixed — `-Wl,-T,"..."` form in toolchain file |
| Trap on cold start | Wrong startup code or stack init | Verify startup_tc377.S is linked; check `__USTACK0`/`__ISTACK0` in tc377.ld |
