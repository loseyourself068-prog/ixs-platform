# IXS Platform 0.2.0 Developer Preview

This source snapshot packages the current host-side IXS toolkit and SDK surfaces for public review.

## Included

- C++20 IXS host toolkit and five CLI utilities.
- 4,063 unique function-like IZS64 API names in the public header catalogue.
- CryptoCore and Platform Sync API declarations.
- Python reference tooling for ICZ and IYS containers.
- CMake package exports, examples, C/C++ header checks, CTest suites, and Python reference tests.
- Linux GCC CI workflow, contribution guidance, and security-reporting guidance.

## Verification recorded for this snapshot

- Linux x86-64, GCC 14.2, CMake, OpenSSL 3.5.7.
- CMake configure and full build succeeded.
- CTest: 19/19 passed.
- ICZ/IYS Python reference tests: 7/7 passed.
- CMake installation and independent package-consumer configure/build succeeded.
- End-to-end pack, Ed25519 key generation, signing, trusted verification, and JSON inspection succeeded.

## Not a stable/production release

This preview does not include a complete IZS64 service runtime, CryptoCore provider, Platform Sync runtime, native C/C++ ICZ codec, native IYS executable loader, native IXS execution, IXS-Runner, or ISS kernel integration. The current verification is Linux x86-64 only. See `docs/RELEASE_READINESS.md` for the remaining stable-release gates.
