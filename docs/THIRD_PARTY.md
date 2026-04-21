# THIRD_PARTY.md

Quick-reference index of MiniAUTOSAR external dependencies.
Full license text and compliance analysis: see [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).

---

| Component | Version | Source | License | Integration model |
|---|---|---|---|---|
| Infineon iLLD TC3xx | V1.21.0 | github.com/Infineon/illd_release_tc3x | BSL-1.0 | External build dependency — not redistributed. See mcal/TC3xx/.iLLD_version for pinned commit. |

---

## How to obtain iLLD

iLLD TC3xx is available from:
- GitHub: https://github.com/Infineon/illd_release_tc3x (BSL-1.0, free)
- Infineon Developer Center: https://www.infineon.com/design-resources/platforms/aurix-software-tools/aurix-embedded-sw/aurix-illd-drivers (may require registration)

For MiniAUTOSAR builds, clone or download **V1.21.0** (tag: check `.iLLD_version` file
in mcal/TC3xx/ for exact pinned version) and set `-DiLLD_ROOT=<path>` in CMake.

## Safety note

iLLD is not ISO 26262-qualified. Do not use it as a qualified component in a safety case.
For production ASIL B builds, see Infineon MC-ISAR (commercial). See
[THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) §Safety qualification for the full treatment.

Last updated: 2026-04-21
