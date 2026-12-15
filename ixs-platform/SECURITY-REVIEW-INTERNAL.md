# IXS Internal Security Review

Date: 2026-12-15
Scope: host-side ICZ/IYS native extraction and CI/security automation.

## Changes in this revision

- POSIX extraction now walks the destination using directory file descriptors (`openat`/`mkdirat`) and refuses symlinks with `O_NOFOLLOW` at every path component.
- Extracted leaf files are created atomically with `O_CREAT|O_EXCL|O_NOFOLLOW`, restrictive mode `0600`, and synced before success.
- Windows extraction now rejects reparse points in inspected parent components and creates the leaf with `CREATE_NEW` and `FILE_FLAG_OPEN_REPARSE_POINT`; existing targets are never overwritten.
- Added a regression test proving a pre-planted POSIX directory symlink cannot redirect extracted resources outside the destination.
- Added Windows CI coverage for CTest, Python reference tests, SDK installation and a clean consumer build.
- Added ARM64 and RISC-V64 Linux QEMU CI jobs and scheduled CodeQL C/C++ analysis.

## Local verification performed

- GCC Release: 22/22 CTest passed.
- Clang Release: 22/22 CTest passed.
- GCC ASan+UBSan: 22/22 CTest passed.
- Python ICZ/IYS reference suite: 7/7 passed.
- POSIX symlink-redirection regression: passed as part of `ixs-platform-container-tests`.

## Remaining assurance requirements

This document is an internal engineering review, not an independent third-party security audit. Windows and emulated ARM64/RISC-V64 CI jobs have been configured but must execute in GitHub Actions before their results can be considered verified. The Windows path uses Win32 reparse-point checks and atomic leaf creation; it still requires review and race testing on a real Windows runner. No claim of production-grade security or Stable 1.0 approval is made by this document.

Before Stable 1.0, obtain an external review of archive parsing/extraction, run the full CI matrix, review CodeQL findings, and retain the resulting reports with the release artifacts.
