# Changelog

## 0.3.0 pre-release (2026-12-15)

- Added host-side process-launch orchestration through `ProcessBackend`,
  including preflight, checked rebasing, generic data relocations, staged
  initialization, and rollback on backend failure.
- Added candidate process ABI and generic relocation ABI documents.
- Added native ICZ v1 LUFC/NCOM and IYS v1 multi-architecture package writing,
  verification, verify-before-extract, and safe resource extraction.
- Added the IZS64 Platform Sync host C ABI subset for provider-published
  snapshots, queries, adaptation and deny-only target policies.
- Added IZS64 host CryptoCore digest, SHAKE XOF and CSPRNG subset.
- Hardened manifest UTF-8 validation and IXS header reserved-field handling.
- Added Linux sanitizer and cross-platform CI workflows.
- Clarified independent host-SDK release scope, non-goals and support claims.
- Added installed CMake component targets `ICZ::native` and `IYS::native`.
- Fixed signedness and checked-arithmetic issues found during Clang review.

This is a pre-release snapshot. See `docs/RELEASE_READINESS.md` before
publishing a stable release.
