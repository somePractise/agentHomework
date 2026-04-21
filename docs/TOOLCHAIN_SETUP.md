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

**Version to use:** pin the version recorded in `mcal/TC3xx/.iLLD_version` comments.
HighTec releases are versioned as `vX.Y.Z.W-tricore` (e.g. `v4.9.3.0-tricore`).

---

## 2. Install — Windows

1. Run the downloaded installer as Administrator.
2. Accept the default install path or use `C:\HighTec\toolchains\tricore\v<version>`.
3. When prompted, select **TriCore** as the target architecture.
4. Add to PATH — either via the installer option or manually:
   ```
   C:\HighTec\toolchains\tricore\v<version>\bin
   ```
5. Open a new terminal and verify:
   ```
   tricore-elf-gcc --version
   ```
   Expected output: `tricore-elf-gcc (GCC) X.Y.Z ...`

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
      -DiLLD_ROOT=/path/to/iLLD_TC3xx \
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

iLLD TC3xx must be present before `DISABLE_TARGET_MCAL=OFF` builds will link.
See ADR-001 for the integration strategy. The `-DiLLD_ROOT` CMake variable must
point to the root of the extracted iLLD package (the directory containing `iLLD/`).

iLLD download: https://www.infineon.com/cms/en/product/microcontroller/32-bit-tricore-microcontroller/
(search for "iLLD TC3xx", registration required)

Read the iLLD license terms before downloading — see ADR-001 licensing verification section.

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
| `tricore-elf-gcc: not found` | Not on PATH | Add `<install>/bin` to PATH |
| `cannot find -lc` | Missing TriCore newlib | Reinstall HighTec, select all components |
| `unrecognized -mcpu=tc37xx` | Old toolchain version | Upgrade to v4.9+ |
| ELF is x86, not TriCore | Wrong toolchain file used | Verify `-DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-tricore-hightec.cmake` |
| Linker script not found | tc377.ld missing or wrong path | Check `target/tc377/tc377.ld` exists; override with `-DTRICORE_LINKER_SCRIPT=` |
| Trap on cold start | Wrong startup code or stack init | Verify startup_tc377.S is linked; check _estack in tc377.ld |
