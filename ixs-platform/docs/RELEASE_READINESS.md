# IXS Platform 1.0 release readiness

Current status: **pre-release; not yet approved for stable publication**.
The independent host-SDK release scope is defined in
[`RELEASE_SCOPE_1.0.md`](RELEASE_SCOPE_1.0.md). ISS kernel integration and the
XISS toolchain are explicitly out of scope and are not release blockers.

## Locally verified in this source snapshot

- [x] Clean CMake configure with GCC 14.2 on Linux x86-64.
- [x] Clean Clang build and CTest 22/22 on Linux x86-64.
- [x] Full Release build of library, tools, examples and test binaries.
- [x] CTest: 22/22 passed.
- [x] Python ICZ/IYS reference tests: 7/7 passed.
- [x] IZS64, Adobe-family, ICZ and IYS public headers compile as C11/C++20.
- [x] Native ICZ LUFC/NCOM and IYS multi-architecture package writer,
      verifier and verify-before-extract tests pass.
- [x] Native output interoperability checks against the Python reference tool.
- [x] IXS pack, key generation, signing, trusted verification and inspection
      smoke test documented in the test suite.
- [x] CMake install and separate consumer project validated against `IXS::ixs`, `IXS::izs64_headers`, `ICZ::native`, and `IYS::native`.
- [x] Release scope and implemented-vs-declared boundaries documented.

## Still required before stable publication

- [ ] Execute CI successfully on Windows x64, Linux ARM64 and Linux RISC-V64.
      Workflow definitions exist; configuration is not evidence of a passing run.
- [ ] Add independent golden byte vectors and a second implementation's
      conformance results for IXS, ICZ and IYS.
- [ ] Add sustained parser fuzzing with ASan/UBSan and retain the corpus.
- [x] Record direct dependency/license inventory and a direct-dependency CycloneDX SBOM for the validation environment.
- [ ] Generate and verify a complete build-specific SBOM including transitive system-package dependencies.
- [ ] Verify deterministic/reproducible release artifacts and signing process.
- [ ] Complete recorded security review of parser, extraction, trust and
      backend boundaries.
- [ ] Run final installed-SDK consumer test against the newly exported
      `ICZ::native` and `IYS::native` targets.
- [ ] Generate final checksums, release notes and compatibility policy.

## Explicitly not blockers for this independent host SDK

- ISS kernel/process-manager integration.
- Native execution on ISS hardware.
- XISS compiler, assembler, linker, or other toolchain components.

The host SDK's `ProcessBackend` is an integration contract. It does not itself
create protected OS address spaces or execute arbitrary machine code. The
current IXS v1 format also lacks an on-disk relocation-directory field; callers
supply decoded generic data-relocation records. These limits are part of the
published 1.0 scope and must remain visible in product documentation.

## Security note

No test suite proves absence of vulnerabilities. Do not describe the release
as independently security-audited until an actual review has been completed.
