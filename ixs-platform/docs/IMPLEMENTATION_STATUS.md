# IXS Platform implementation status

This file distinguishes executable host-toolkit code from public API declarations. A header declaration is not an implemented service.

## Implemented in the host toolkit

- Bounded little-endian byte reader and checked integer arithmetic.
- IXS v1 header, section, manifest, import and signature-record parsing.
- Header reserved-byte checks, file-range and virtual-range overlap checks, section bounds, entry-point validation, W^X and immutable/write checks.
- Strict UTF-8 validation for manifest input and serialization, including rejection of NUL, overlong encodings, surrogate code points and out-of-range Unicode values.
- Host-side multi-section image builder.
- Manifest typed accessors, safe mutation, deletion and bounded serialization.
- CRC32, SHA-512, Ed25519 key generation, signing and verification through OpenSSL EVP.
- Public-key trust store with duplicate rejection, revoke, bounded binary serialization and CRC validation.
- FNV-1a-64 import hashing, ABI/version-aware export resolver, deterministic highest-compatible-version selection, and required/optional/weak import resolution.
- Generic relocation record parser, serializer, overlap/range checks, and checked absolute/relative 32/64-bit patch application. This is a limited generic subset, not a complete architecture relocation ABI.
- Load-plan description and bounded host-vector image materialization. No operating-system memory mapping occurs.
- Host compatibility and configurable image policy assessment.
- `ProcessBackend` contract and `launch_process` orchestration: preflight before process creation, actual load-base acquisition, fixed-base enforcement for non-PIE images, checked PIE entry rebasing, generic relocation application, import resolution, memory sealing, initial-state setup, start, and abort-on-failure rollback. The backend remains OS-supplied.
- Widget manifest, permission/memory policy, registry, bounded event queue, RGBA canvas primitives, accessibility-node validation, hit testing, focus navigation, weighted layout, quota-limited in-memory storage, and CRC-protected resource bundles.
- Text and JSON diagnostics.
- `ixs-pack`, `ixs-inspect`, `ixs-verify`, `ixs-keygen`, and `ixs-sign` host tools.
- Installable CMake host SDK targets.

## Public declarations without service implementations

- IZS64 headers: 4,063 unique function-like API names counted across the primary public headers. The headers compile in C11 and C++20. This is declaration coverage, not 4,063 implemented services.
- CryptoCore: the IZS64 host provider implements SHA-224/256/384/512, SHA3-224/256/384/512, BLAKE2b-512, BLAKE2s-256, SHAKE128/256, and OpenSSL RAND-backed CSPRNG functions. IXS image signing separately implements Ed25519. AEAD, IZS64 key lifecycle, IZS64 Ed25519 operations, ECDH/RSA/PQ, MAC, password hashing, KDF, certificates, trust services, and secure storage remain unsupported. See `CRYPTOCORE_IMPLEMENTATION_STATUS_V1.md`.
- Platform Sync: the host toolkit implements context lifecycle, provider snapshot ingestion, platform/display queries, adaptation and deny-only target-policy evaluation through the IZS64 C ABI. OS discovery and event subscriptions/change notifications remain OS-provider/broker work; compatibility reports are serialized into managed `izs_data_buffer` values.
- Data Analytics and other IZS64 families: public headers are contracts; implementation status must be audited API family by API family.
- ICZ and IYS: native host package writing, verification and verify-before-extract are implemented for the v1 profile. ICZ supports LUFC deduplication and NCOM zlib chunks; IYS supports multi-architecture code slices, resource sections and verified architecture-slice selection. Publisher authentication and IYS executable loading remain unimplemented.

## Not implemented

- ISS kernel backend implementation: native process/address-space creation, OS memory mapping, hardware page-table manipulation, enforceable W^X, scheduler/process lifecycle, syscall dispatch, isolation, and execution of IXS programs.
- Instruction-specific relocation catalogs, a relocation-table directory in the IXS v1 file format, full dynamic linking, or cross-architecture execution. The implemented generic ABS64/REL64/ABS32/REL32 data relocations have common semantics across the three architecture IDs.
- 32-bit architecture identifiers/backends. The current public architecture enum and architecture-name implementation cover x86-64, ARM64 and RISC-V64 only.
- Complete IZS64 service runtime/provider implementations.
- CryptoCore provider/runtime for the declared algorithm catalogue.
- OS-specific Platform Sync hardware discovery and event provider; the host bridge requires the OS to publish snapshots.
- Publisher authentication for ICZ/IYS; IYS executable mapping/loading and OS sandbox enforcement.
- Desktop widget compositor, enforceable process sandbox, camera/audio device services, full font/text engine, and durable widget storage.
- Private-key encryption, hardware key storage, automatic key rotation, or distributed key revocation.
- Independent review/freeze of the process/syscall/import ABI candidates, golden cross-implementation conformance suite, sustained fuzzing campaign, or external security audit.

## Verification performed for this source snapshot

Environment: Linux x86-64, GCC 14.2, CMake, OpenSSL 3.5.7.

- GCC 14.2 CMake configure and full Release build (library, host tools, examples and test binaries): passed.
- GCC CTest: 22/22 passed.
- Clang CMake build and CTest: 22/22 passed after fixing signedness and checked-gap arithmetic warnings.
- ASan/UBSan targeted process/runtime/relocation suites: 3/3 passed. The full 22-test sanitizer build timed out before completion.
- Python container tests (`python3 sdk/tests/test_container.py`): 7/7 passed.
- IZS64 C11 and C++20 header checks: passed.
- Installed SDK consumer links `IXS::ixs`, `IXS::izs64_headers`, `ICZ::native`, and `IYS::native`: passed.
- Adobe-family C11 and C++20 header checks: passed.
- ICZ/IYS C11 and C++20 header checks: passed.

This is Linux x86-64 verification only. Windows, ARM64 and RISC-V64 CI jobs have been added but have not yet produced execution results.

## Release caution

The format is a versioned project reference layout, not a frozen public ABI. Passing the current tests does not establish production readiness or prove the absence of defects. Review the binary format, API ABI, cryptographic workflow and security boundaries before production or security-critical deployment.

## Work completed in the two-step implementation pass

- Added `docs/ABI_CONTRACT_V1.md` describing the current v1 on-disk header,
  identifiers, offsets, flags, and compatibility boundaries. It explicitly
  does not claim to freeze IZS64, process, syscall, or relocation ABIs.
- Added `prepare_image`, a single host-side preflight pipeline that parses the
  image, verifies its header/signature state, applies `ImagePolicy`, checks host
  architecture/ABI/feature compatibility, and materializes a bounded byte
  buffer.
- Added positive and negative tests for successful preparation, architecture
  mismatch, required-signature policy, and mapping-size limits.

This is not a native executable loader: it does not allocate executable OS
pages, apply OS page permissions, resolve imports into a live process, create a
process, or execute code. Those remain outside the completed scope of this pass.

## 2026-12-15: IZS64 runtime and CryptoCore initial slice

- Added a host-side IZS64 runtime implementation for `izs_data_buffer_release`,
  digest operations, SHAKE XOF, and CSPRNG functions.
- Implemented digest algorithms are SHA-224/256/384/512, SHA3-224/256/384/512,
  BLAKE2b-512 and BLAKE2s-256. SHAKE128/256 are available through the XOF API.
- CryptoCore uses OpenSSL EVP/RAND and returns explicit unsupported status for
  algorithms outside this implemented subset. The full CryptoCore catalogue,
  including AEAD, asymmetric key lifecycle, KEM, MAC, password hashing, KDF,
  certificates and secure storage, remains unimplemented.
- This is a host runtime slice, not a kernel syscall dispatcher or a frozen
  IZS64 ABI. Status values and opaque context-handle semantics are documented
  in `docs/IZS64_RUNTIME_V1.md` and remain versioned implementation contracts.
- CryptoCore details and the exact supported/unsupported algorithm list are in
  `docs/CRYPTOCORE_IMPLEMENTATION_STATUS_V1.md`.

## 2026-12-15: Platform Sync, native container envelope, widget audit and architecture tests

The initial pass added the provider-neutral C++ Platform Sync model, bounded
ICZ/IYS envelope inspection, widget runtime status documentation and architecture
metadata assertions. The subsequent update below supersedes the earlier limits
for native container writing/verification and the IZS64 Platform Sync bridge.
The widget runtime and cross-architecture testing limitations remain.

## 2026-12-15: Native container validation and IZS64 Platform Sync bridge

- Added native ICZ LUFC/NCOM and IYS multi-architecture package writers, strict
  v1 manifest validation, bounded raw/zlib decoding, SHA-256 checks, and
  verify-before-extract APIs. IYS extraction is resources-only and never
  executes code. Native output was cross-verified by the Python reference tool.
- Added the IZS64 Platform Sync host C ABI implementation for context lifecycle,
  provider-published snapshots, display/platform queries, adaptation and
  deny-only target compatibility. The OS provider remains responsible for
  hardware discovery and event delivery.
- Subscriptions and change events return an explicit unsupported status until
  their OS event-broker contract is implemented.
- Publisher authentication and IYS executable loading are still not implemented.
- Verification: full Linux x86-64 build; CTest 21/21; Python reference tests
  7/7. No Windows, ARM64 or RISC-V64 build is claimed.


## 2026-12-15: Manifest hardening and sanitizer gate

- Corrected the v1 header ABI document so `build_id` is at offset 80, with
  reserved bytes at 76..79 and 88..95, matching the parser and builder.
- Added regression checks for the build identifier offset, reserved bytes and
  the distinction between structural parsing and CRC verification.
- Added strict UTF-8 validation to manifest parsing, mutation and serialization.
- Added `IXS_ENABLE_SANITIZERS` and a Linux ASan/UBSan CI job. The local
  sanitized build and all 21 CTest cases passed.
- These improvements harden the host toolkit; they do not implement a native
  process runtime, freeze the OS ABI, or replace cross-platform and external
  security validation.


## 2026-12-15: Process backend orchestration and relocation ABI candidate

- Added `include/ixs/process.hpp` and `src/runtime/process.cpp` with a target-OS
  `ProcessBackend` interface and `launch_process` transaction.
- Launch preflight validates before process creation. After creation, every
  failure path aborts the partial process. The loader obtains the actual load
  base, rejects rebasing of fixed-base images, applies checked generic data
  relocations, rebases PIE entry addresses, maps segments through the backend,
  resolves imports, seals mappings, initializes entry state and starts.
- Added mock-backend tests for relocation values, PIE entry rebasing, fixed-base
  rejection, load-base/mapping rollback and malformed-file preflight.
- Added candidate process-entry/syscall register conventions and generic
  relocation semantics in `PROCESS_ABI_V1.md` and `RELOCATION_ABI_V1.md`.
- Added Windows MinGW and ARM64/RISC-V64 QEMU CI jobs. They are configured, not
  locally verified; passing workflow results remain a release gate.
- Updated CMake package version to 0.3.0 pre-release.
- Latest verification: full Linux build; CTest 22/22; Python ICZ/IYS 7/7;
  SDK install and separate consumer build pass; targeted ASan/UBSan 3/3.
