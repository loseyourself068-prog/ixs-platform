# Direct dependency and license inventory

This inventory covers direct external dependencies used by the host toolkit.
The exact versions below are from the Linux x86-64 validation environment on
2026-12-15; they are not hard pins for every downstream build.

| Dependency | Validated version | Role | License identifier |
|---|---:|---|---|
| OpenSSL | 3.5.7 | EVP digest/signature provider and CSPRNG | Apache-2.0 |
| zlib | 1.3.1 | ICZ NCOM DEFLATE codec | Zlib |
| json-c | 0.18 | Canonical JSON manifest parsing/serialization | MIT |
| CMake | 3.x (system build tool) | Configure/build/install | BSD-3-Clause |
| Python | 3.x (test/reference tooling) | ICZ/IYS independent reference implementation and SDK helper | PSF-2.0 |

IXS does not vendor these dependencies. Downstream distributors must preserve
upstream license notices and comply with the versions actually shipped. The
CycloneDX document in `sbom/` records the direct runtime libraries observed in
the validation environment; it is not a transitive package-manager lockfile.
