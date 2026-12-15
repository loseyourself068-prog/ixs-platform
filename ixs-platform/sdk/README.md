# IXS / IZS64 SDK 0.3.0 Pre-release

This package provides the IXS C++20 host toolkit, public C headers, CMake package integration, command-line utilities, examples, and native ICZ/IYS v1 package operations. It is a host SDK and package toolkit, not a complete operating-system runtime.

## Implemented package surfaces

- **IXS host toolkit:** bounded parser/builder, image validation, signing and verification, import resolution, generic data relocations, bounded image materialization, host process-launch orchestration through an OS-supplied backend, and widget foundations.
- **Native ICZ v1:** LUFC chunk deduplication and NCOM zlib compression, strict manifest and path validation, SHA-256 integrity checks, verify-before-extract, and safe extraction.
- **Native IYS v1:** multi-architecture code-slice packaging, resource packaging, validation, verify-before-extract, and inert code-slice selection. IYS code is not mapped or executed. Publisher authentication is not part of this v1 profile.
- **IZS64 C headers:** 4,063 unique function-like declarations across the current catalogue. This is a declaration catalogue, not 4,063 implemented services.
- **IZS64 host runtime subset:** managed data-buffer release; SHA-2/SHA-3/BLAKE2 digest operations; SHAKE XOF; CSPRNG; and Platform Sync context/snapshot/query/adaptation/target-policy operations. Other declarations explicitly remain unsupported.
- **Widget foundation:** bounded event queue, canvas primitives, accessibility-node validation, hit testing, focus traversal, weighted layout, quota-limited in-memory storage, and resource bundles. This is not a compositor or sandbox.

## Requirements

- CMake 3.20+
- C11 and C++20 compiler
- OpenSSL 3.x
- zlib
- json-c and pkg-config
- Python 3 for reference interoperability tests and SDK helper

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
python3 sdk/tests/test_container.py
cmake --install build --prefix ./sdk-install
```

## CMake consumption

```cmake
find_package(IXS CONFIG REQUIRED)
target_link_libraries(my_host_tool PRIVATE IXS::ixs)
# For native ICZ/IYS package operations:
target_link_libraries(my_package_tool PRIVATE ICZ::native IYS::native)
```

Header-only metadata targets are `IXS::izs64_headers`, `IXS::icz_headers`, and `IXS::iys_headers`. Native package APIs are declared in `ixs/native_containers.hpp` and linked through `ICZ::native` / `IYS::native`.

## Explicit 1.0 boundaries

The host SDK does not implement a native executable memory mapper, target-OS process manager, hardware page tables, scheduler, syscall dispatcher, or code execution backend. The `ProcessBackend` contract and `launch_process` orchestration are integration interfaces, not an execution environment. The IXS v1 file format has no relocation-directory field; callers supply decoded generic relocation records. Instruction-specific relocations and a complete dynamic linker are not included.

The full IZS64 declaration catalogue is not a set of live services. CryptoCore supports only the algorithms and operations listed in `docs/IZS64_RUNTIME_V1.md`; Platform Sync requires an external provider to publish platform snapshots, and change subscriptions are unsupported. Widget code execution, compositor integration, durable storage, and OS-enforced sandboxing are not included.

ISS kernel integration and the XISS toolchain are intentionally out of scope for this independent host-SDK release. Windows, ARM64, and RISC-V64 support must be claimed only after their CI jobs pass; local verification in this snapshot is Linux x86-64. External security review and sustained fuzzing are not replaced by the included tests.

See `docs/RELEASE_SCOPE_1.0.md`, `docs/IMPLEMENTATION_STATUS.md`, and `docs/RELEASE_READINESS.md` for the precise support matrix.

## License

GPL-2.0-or-later for original IXS code. Third-party dependencies retain their own licenses.
