# IXS Platform host toolkit / IXS SDK 0.3.0 Pre-release

IXS is the executable-container and host-side platform toolkit for the XISS ecosystem. This repository currently provides an IXS v1 parser and builder, structural and policy validation, Ed25519 signing and verification tools, import resolution, generic relocation handling, bounded host-side image materialization, widget-support foundations, public IZS64 headers, and Python reference tools for ICZ/IYS containers.

> **Release scope:** this is a pre-release host toolkit, not a production-ready operating-system runtime. It now provides a `ProcessBackend` contract and `launch_process` orchestration for an OS-owned process manager. It does not itself implement the ISS kernel process manager, hardware page tables, scheduler, syscall dispatcher, isolation, or native execution backend.

## What's included

- **IXS host toolkit (C++20):** parser, builder, validation, manifest handling, import resolution, generic data relocations, bounded image materialization, process-launch orchestration, and widget foundations.
- **Host CLI:** `ixs-pack`, `ixs-inspect`, `ixs-verify`, `ixs-keygen`, and `ixs-sign`.
- **IZS64 SDK headers:** 4,063 unique function-like API names across the public header catalogue. These are API declarations/contracts, not 4,063 implemented services. See `docs/IMPLEMENTATION_STATUS.md` and `sdk/docs/API_CATALOG_STATUS.md`.
- **CryptoCore and Platform Sync:** CryptoCore has a documented partial host implementation. Platform Sync has a host C ABI subset for provider-published snapshots, display queries, adaptation and target-policy evaluation; OS discovery/events remain provider work.
- **ICZ and IYS:** native C++ v1 writers, verifiers and verify-before-extract APIs, plus independent Python reference tooling. ICZ supports LUFC and NCOM; IYS supports multi-architecture code slices and resource sections. IYS execution and publisher authentication are not included.
- **IXS-Runner:** planned separately for Windows and Linux. No Runner executable is included.
- **SDK integration:** CMake package targets, C/C++ examples, Python build helper, and tests.

## Implemented host toolkit

- 96-byte little-endian IXS v1 header, section records, manifest, imports, and Ed25519 signature record.
- Checked integer arithmetic, bounded reads, file/virtual-range overlap checks, reserved-field validation, W^X checks, immutable/write checks, and executable entry-point validation.
- Multi-section image builder and bounded manifest parser/serializer.
- CRC32, SHA-512, Ed25519 key generation/signing/verification through OpenSSL EVP.
- Public-key trust store with add/revoke, bounded serialization, and CRC validation.
- FNV-1a-64 import identifiers and ABI/version-aware required/optional/weak import resolution.
- Generic ABS64/REL64/ABS32/REL32 data-relocation parsing/serialization and checked patch application, with common byte semantics tested across x86-64, ARM64 and RISC-V64. Instruction-specific relocations and an on-disk relocation-table directory are not yet implemented.
- Bounded image materialization into a host-owned byte vector, plus `ProcessBackend`/`launch_process` staged orchestration, checked rebasing and rollback. The backend must be implemented by the target OS; the host toolkit does not map hardware pages or execute the image itself.
- Native ICZ LUFC/NCOM and IYS multi-architecture package writing, strict verification, safe resource extraction, and architecture-specific IYS code-slice selection.
- IZS64 Platform Sync host C ABI subset for provider-published platform snapshots, display queries, UI adaptation, target policy, and JSON compatibility reports.
- Widget manifest/policy, registry, bounded event queue, RGBA canvas primitives, accessibility-node validation, hit testing, focus navigation, weighted layout, quota-limited in-memory storage, and CRC-protected resource bundles.

## Build and test

Requirements: CMake 3.20+, a C11/C++20 toolchain, OpenSSL 3.x, zlib, and json-c (all discovered as system dependencies).

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
python3 sdk/tests/test_container.py
cmake --install build --prefix ./sdk-install
```

A small helper is also provided:

```sh
python3 sdk/tools/ixs-sdk.py doctor
python3 sdk/tools/ixs-sdk.py configure
python3 sdk/tools/ixs-sdk.py build
python3 sdk/tools/ixs-sdk.py test
python3 sdk/tools/ixs-sdk.py install --prefix ./sdk-install
```

For CMake consumers, use `find_package(IXS CONFIG REQUIRED)` and link `IXS::ixs`. Native package operations can be linked through `ICZ::native` and `IYS::native`; header-only metadata targets are `IXS::izs64_headers`, `IXS::icz_headers`, and `IXS::iys_headers`.

## Architecture scope

The current C++ host-toolkit architecture enum covers x86-64, ARM64, and RISC-V64. The Python ICZ/IYS container reference tools can encode architecture identifiers for x86-64, ARM32, ARM64, RISC-V32, and RISC-V64; that container metadata support does not mean the host toolkit, ABI, relocation engine, or native runtime supports all five architectures.

## Known limitations

- Most IZS64 service families remain declarations only. Platform Sync implements a host-side subset; it does not replace the ISS OS provider or event broker.
- The IZS64 CryptoCore host subset implements SHA-224/256/384/512, SHA3-224/256/384/512, BLAKE2b-512, BLAKE2s-256, SHAKE128/256, and OpenSSL-backed CSPRNG operations. IXS image signing separately implements Ed25519. Other CryptoCore declarations remain unsupported; see `docs/CRYPTOCORE_IMPLEMENTATION_STATUS_V1.md`.
- Platform Sync hardware discovery and event subscriptions require an OS-specific provider/broker; the host bridge only accepts externally published snapshots.
- Native ICZ/IYS writers and verifiers are available through the C++ host library. Publisher authentication is not part of v1 integrity validation.
- IYS code slices are packaged and validated as data. The toolkit does not map or execute IYS code.
- IXS v1 format and process ABI documents are candidates; independent review and conformance vectors remain necessary.
- The IXS v1 file format does not yet carry a relocation-table directory. The launch API receives decoded generic relocation records from its caller.
- Instruction-specific relocation catalogs, a complete dynamic linker, ISS process backend, enforceable memory mapping/W^X, syscall dispatch, and hardware execution remain unimplemented.
- Windows and ARM64/RISC-V64 CI jobs are configured but have not yet produced passing evidence. Current locally verified build/test evidence is Linux x86-64 only.

Passing the current tests does not establish production readiness or prove the absence of defects. See [`docs/RELEASE_SCOPE_1.0.md`](docs/RELEASE_SCOPE_1.0.md), [`docs/IMPLEMENTATION_STATUS.md`](docs/IMPLEMENTATION_STATUS.md), and [`docs/RELEASE_READINESS.md`](docs/RELEASE_READINESS.md) for the exact independent host-SDK scope and remaining publication evidence.

## API catalogue milestones

The API catalogue grew through several historical expansions: Office and base APIs, Adobe-oriented declarations, infrastructure APIs, specialist modules v5/v6, and expansions v7/v8. The current count is recorded as 4,063 unique function-like names in the primary public headers. Historical milestone counts are not additive to the current count. All catalogue entries remain declarations unless explicitly listed as implemented in the implementation-status document.

## License

Original IXS Platform code is licensed under GPL-2.0-or-later. See `COPYING`, `LICENSE`, and `LICENSES/GPL-2.0-or-later.txt`. External dependencies retain their own licenses; OpenSSL, zlib and json-c are discovered as system dependencies and are not vendored here.
