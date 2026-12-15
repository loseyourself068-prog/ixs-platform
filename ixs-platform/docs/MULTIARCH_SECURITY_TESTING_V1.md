# Multi-architecture and security testing status v1

Architecture constants and metadata tests cover the project's declared 64-bit
target identifiers: x86-64 (1), ARM64 (2), and RISC-V64 (3), each with a
4 KiB minimum page-alignment constant. The current build/test run was performed
on Linux x86-64 only.

No ARM64 or RISC-V64 cross compiler/toolchain was available in the execution
environment, so no cross-compiled binaries or native hardware runs are claimed.
The current security checks include bounded parsing, malformed-input tests,
property tests, signature/hash tests, policy tests, and regression tests.
They do not replace sustained fuzzing, sanitizer matrices, hardware testing,
independent conformance testing, or an external security audit.

Recommended CI matrix before 1.0:

- Linux x86-64, ARM64, RISC-V64 compile + CTest.
- Windows x86-64 and ARM64 compile + tests where supported.
- AddressSanitizer and UndefinedBehaviorSanitizer on supported compilers.
- Coverage-guided fuzzing for IXS, ICZ, IYS, manifest and signature parsers.
- Big-endian parser fixtures and cross-endian serialization tests.
