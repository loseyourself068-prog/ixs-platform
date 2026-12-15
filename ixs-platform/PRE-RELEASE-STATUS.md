# IXS pre-release validation snapshot

Date: 2026-12-15

This is the latest source snapshot after ABI-documentation correction, strict
manifest UTF-8 validation, process-backend launch orchestration, generic
relocation tests, and multi-platform CI workflow additions.

## Verified locally

- Linux x86-64, GCC 14.2: configure and full build passed.
- CTest: 22/22 passed.
- Python ICZ/IYS reference tests: 7/7 passed.
- ASan/UBSan targeted process, runtime, and relocation suites: 3/3 passed.
- A full 22-test sanitizer build did not finish within the execution window;
  full-suite sanitizer status is therefore pending.
- Windows, ARM64, and RISC-V64 workflows have been added but have not yet
  executed in this environment.

## What the process-runtime work provides

- `ProcessBackend` contract for an OS-owned process manager.
- `launch_process` preflight and staged launch orchestration.
- Actual load-base acquisition, checked entry rebasing, generic data-relocation
  application, import resolution, memory sealing, initial-state setup, start,
  and rollback on failure.
- Mock-backend tests covering success, relocation, load-base failure, mapping
  failure, and malformed input rejection before process creation.
- Candidate process ABI and generic relocation ABI documents.

## What is still not implemented

This repository does not implement the ISS kernel backend. Actual process
address spaces, hardware page tables, enforceable W^X, scheduler/process
lifecycle, syscall dispatch, isolation, and execution on target hardware must
be implemented and tested inside ISS.

The IXS v1 on-disk format also does not yet contain a relocation-table
 directory. The launch API accepts decoded relocation records from its caller.
The implemented ABS64, REL64, ABS32, and REL32 operations are generic data
relocations with identical byte semantics across x86-64, ARM64, and RISC-V64.
They are not instruction-specific relocation families or complete dynamic
linker support.

## Stable-release decision

**Not approved for IXS 1.0.** The current result is a more complete host toolkit
and an OS integration interface, not a self-contained executable platform.
Remaining release gates include ISS backend implementation and hardware tests,
relocation-directory format design, independent ABI review and golden vectors,
IZS64 provider scope, CryptoCore/Platform Sync provider completion, ICZ/IYS
publisher trust, widget isolation, passing cross-platform CI, sustained fuzzing,
external security review, dependency/license audit, SBOM, and signed reproducible
release artifacts.

CMake package version is `0.3.0` to avoid presenting this pre-release snapshot
as a stable `1.0.0` package.
