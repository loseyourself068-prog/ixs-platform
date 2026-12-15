# IXS process ABI v1 (kernel integration contract)

Status: host-side launch orchestration contract. The OS backend is supplied by
ISS or another conforming operating system; this repository does not implement
an address-space manager, scheduler, syscall dispatcher, or hardware isolation.

## Launch invariants

1. Parse, checksum/signature verification, image policy, architecture/ABI
   compatibility, and bounded materialization complete before process creation.
2. The kernel creates a non-runnable process and chooses an actual load base.
   A non-PIE image must be placed exactly at its preferred base; a PIE image
   may be rebased only when all required relocation records are supplied.
3. The host-side loader applies only the generic base-relocation records defined
   in `RELOCATION_ABI_V1.md` before the bytes are copied into the process.
4. The kernel maps segments with their declared permissions, resolves imports
   against its own export namespace, and enforces W^X and address-space isolation.
5. The kernel seals mappings, initializes the architecture-specific entry state,
   then transitions the process to Running.
6. Any failure after process creation calls `abort`; abort must destroy the
   address space and all acquired kernel resources and must never leave a
   runnable partially initialized process.

## Process entry register contract

The initial stack is 16-byte aligned on all three supported 64-bit targets.
The stack contains, in ascending address order from the initial stack pointer:

- `argc` as a native 64-bit unsigned integer;
- `argv[0..argc-1]` pointers followed by a null pointer;
- `envp` pointers followed by a null pointer;
- an auxiliary vector of 64-bit key/value pairs terminated by `{0, 0}`.

The stack and all pointed-to strings/vectors are read-only to the process until
normal user-space code changes its own writable copies. The kernel must validate
all pointers and bounds before entering user mode.

| Target | Entry register state | Stack pointer |
|---|---|---|
| x86-64 | `RDI=argc`, `RSI=argv`, `RDX=envp` | `RSP` points to the initial stack block |
| ARM64 | `X0=argc`, `X1=argv`, `X2=envp` | `SP` points to the initial stack block |
| RISC-V64 | `A0=argc`, `A1=argv`, `A2=envp` | `SP` points to the initial stack block |

All other general-purpose registers are unspecified at process entry, except
that the kernel must initialize the architecture's user-mode state and clear
privileged execution state. For PIE images, the runtime entry address is
`header.entry + (B - P)`, where `B` is the actual load base and `P` is the
preferred image base. For fixed-base images, `B` must equal `P` and the entry
remains unchanged. Underflow or overflow during rebasing is a hard load failure.

## System-call register convention

The syscall number is `RAX` on x86-64, `X8` on ARM64, and `A7` on RISC-V64.
Arguments 0..5 are passed in `RDI, RSI, RDX, R10, R8, R9` on x86-64;
`X0..X5` on ARM64; and `A0..A5` on RISC-V64. Return values use `RAX`, `X0`,
and `A0` respectively. Negative values in the range `-4095..-1` represent
negated error numbers. The trap instruction is `SYSCALL`, `SVC #0`, and `ECALL`
respectively.

This register convention is a kernel-facing v1 contract, not an assertion that
any particular syscall numbers or IZS64 services are implemented. The syscall
number registry and IZS64 provider remain separately versioned interfaces.

## ABI compatibility

The IXS header's 16-bit ABI field selects this process ABI revision. ABI value
`1` denotes this contract. A kernel must reject unsupported ABI revisions before
creating a process. Architecture IDs remain x86-64=1, ARM64=2, RISC-V64=3.

## Backend conformance requirements

A conforming backend must test: no process creation on malformed/untrusted
input; no execution before sealing; no writable+executable mapping; complete
rollback on every failed stage; correct entry-register state; correct syscall
register marshalling; and no cross-process address-space visibility.

This repository provides launch orchestration and a mock-backend test. Actual
ISS kernel conformance requires implementation and execution tests inside ISS.
