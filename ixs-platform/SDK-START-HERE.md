# IXS SDK 0.3.0 Pre-release

Start with `sdk/README.md` for requirements, build commands, installation, examples, and support boundaries.

Quick build:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
python3 sdk/tests/test_container.py
cmake --install build --prefix ./sdk-install
```

Included:
- IXS C++20 host toolkit and five CLI utilities.
- Native ICZ v1 LUFC/NCOM writer, verifier and safe extraction APIs.
- Native IYS v1 multi-architecture package writer, verifier, resource extraction and inert code-slice selection.
- IZS64 public C declaration catalogue plus a documented, limited host implementation subset.
- Platform Sync host bridge and widget foundations.
- CMake package, C/C++ examples, Python reference tooling and tests.

Not included: ISS kernel integration, native executable memory mapping or execution backend, complete dynamic linker, complete IZS64 OS service provider, full CryptoCore catalogue, hardware Platform Sync provider/event broker, widget compositor/sandbox, and XISS toolchain. These are explicit non-goals of the independent host-SDK release, not capabilities implied by the API catalogue.

See `docs/RELEASE_SCOPE_1.0.md` and `docs/RELEASE_READINESS.md`. License: GPL-2.0-or-later (`COPYING`).
