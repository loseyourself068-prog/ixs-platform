# IXS Platform 1.0 independent host-SDK release scope

Status: release-scope proposal for the independent host-SDK product. This scope
intentionally excludes ISS kernel integration and the XISS toolchain.

## Product definition

IXS Platform 1.0 in this release is a native C++20 host toolkit and SDK for
building, parsing, validating, signing, inspecting, and packaging IXS-family
artifacts. It is not a general-purpose operating system, a kernel, or a native
execution environment. The word “platform” describes the reusable format,
SDK, package, policy, and host-runtime components in this release.

## Included and supported in this release scope

- IXS v1 file parsing/building and structural validation for x86-64, ARM64, and
  RISC-V64 architecture identifiers.
- Header CRC32 verification, Ed25519 signatures, caller-supplied trusted-key
  verification, and the serialized public-key trust store.
- Manifest parsing/serialization, checked ranges and arithmetic, import
  metadata and host-side symbol resolution.
- Generic ABS64, REL64, ABS32, and REL32 data relocation records. These are
  architecture-neutral data relocations, not instruction relocations.
- Bounded host-vector image materialization and compatibility/policy checks.
- Process-launch orchestration through the documented `ProcessBackend`
  interface. A target OS supplies the backend; the host SDK does not execute
  machine code itself.
- Native ICZ v1 LUFC and NCOM package writing, verification, and safe
  verify-before-extract operations.
- Native IYS v1 multi-architecture package writing, verification, resource
  extraction, and inert code-slice selection.
- Host IZS64 subset exactly as enumerated in `IZS64_RUNTIME_V1.md` and
  `PLATFORM_SYNC_RUNTIME_V1.md`.
- Widget foundations exactly as enumerated in `WIDGET_RUNTIME_STATUS_V1.md`.
- Five host CLI utilities, installable CMake SDK, C/C++ examples, Python
  interoperability reference tools, and automated tests.

## Explicitly outside this release

These are not hidden promises or release blockers for this deliberately scoped
host SDK. They must not be marketed as available 1.0 capabilities:

- ISS kernel integration, native page-table management, scheduler, process
  manager, syscall dispatch, kernel isolation, or hardware execution.
- XISS toolchain, compiler, assembler, linker, or IXS-Runner.
- Full native executable execution, complete dynamic linking, instruction-
  specific x86-64/ARM64/RISC-V64 relocation families, and an on-disk relocation
  directory in the IXS v1 format.
- The 4,063-entry IZS64 declaration catalogue as a whole. Only functions listed
  in the host-runtime status documents are implemented. Other declarations are
  catalog/API proposals and may return no implementation at link or runtime.
- Full CryptoCore: AEAD, key lifecycle, signatures through IZS64 key handles,
  KEM, MAC, password hashing, KDF, certificate validation, trust services, and
  hardware-backed secure storage are outside the current host provider.
- Platform Sync hardware discovery and event subscriptions. A provider must
  publish snapshots; event subscriptions are currently unsupported.
- Widget code execution, compositor integration, durable storage, font/text
  shaping, device services, and OS-enforced sandboxing.
- IYS publisher authentication and execution. Package hashes establish
  integrity, not publisher identity.

## Evidence required before publishing this scope as stable 1.0

1. Linux x86-64 release build and complete test suite pass from a clean tree.
2. Windows x64, Linux ARM64, and Linux RISC-V64 CI jobs pass, or those targets
   are removed from the supported-host claim for 1.0.
3. Independent golden vectors validate IXS, ICZ, and IYS format interoperability.
4. Fuzz targets for untrusted IXS/ICZ/IYS parsers run in CI with a documented
   corpus and sanitizer coverage.
5. Dependency and license inventory is reviewed; an SBOM is generated.
6. Release artifacts are reproducible, checksummed, and signed; release notes
   and upgrade/compatibility policy are complete.
7. A security review of parser boundaries, path extraction, signature trust,
   key handling, and process-backend contract is completed and recorded.

Passing local tests is necessary but does not substitute for external review or
CI evidence. If a target or capability has no passing evidence, narrow the 1.0
support claim rather than imply it is verified.
