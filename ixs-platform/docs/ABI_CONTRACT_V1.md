# IXS Binary ABI Contract v1 (candidate)

Status: implementation contract for the current v1 file format. This document
freezes only the on-disk container layout described by the current parser and
builder. It does **not** freeze the IZS64 system-call ABI, process ABI, dynamic
linker ABI, or architecture-specific relocation ABI.

## Fixed identifiers

- Magic: four bytes `IXS\x01`.
- Format version: `1`.
- Fixed header size: `96` bytes.
- Section record size: `48` bytes.
- Import record size: `24` bytes.
- Signature record size: `96` bytes.
- Integer encoding: little-endian.
- Supported architecture identifiers: `1` = x86-64, `2` = ARM64,
  `3` = RISC-V64.

## Header fields

| Offset | Width | Field |
|---:|---:|---|
| 0 | 4 | Magic |
| 4 | 2 | Header size |
| 6 | 2 | Format version |
| 8 | 4 | Image flags |
| 12 | 2 | Architecture |
| 14 | 2 | ABI revision |
| 16 | 8 | Entry virtual address |
| 24 | 8 | Preferred image base |
| 32 | 8 | Total file size |
| 40 | 4 | Section table offset |
| 44 | 4 | Section count |
| 48 | 4 | Manifest offset |
| 52 | 4 | Manifest size |
| 56 | 4 | Import table offset |
| 60 | 4 | Import count |
| 64 | 4 | Signature record offset |
| 68 | 4 | Signature record size |
| 72 | 4 | Header CRC32 |
| 76 | 4 | Reserved, must be zero |
| 80 | 8 | Build identifier |
| 88 | 8 | Reserved, must be zero |

## Flags

Image flags: `PIE=1`, `SIGNED=2`, `SYSTEM_APP=4`.
Section flags: `Read=1`, `Write=2`, `Execute=4`, `ZeroFill=8`,
`Immutable=16`. Import flags: `Required=1`, `Optional=2`, `Weak=4`.
Unknown bits are rejected. Writable+executable sections are rejected by the
current builder and materializer.

## Compatibility rules

- Existing v1 field offsets and record sizes are not to be repurposed.
- Any incompatible on-disk change requires a new format version and magic
  version byte; it must not silently alter v1 interpretation.
- ABI revision in the header is distinct from the container format version.
- Reserved bytes must remain zero in v1.
- The header CRC32 is calculated over all 96 header bytes with bytes 72..75 zeroed. `parse_image` performs structural validation; `verify_image` additionally checks the header CRC32 and, when a trusted-key set is supplied, verifies the Ed25519 signature. A valid parse does not imply a trusted signature or permission to execute.

## Related candidate contracts

The process-entry and syscall register contract is documented in
[`PROCESS_ABI_V1.md`](PROCESS_ABI_V1.md). The limited generic data-relocation
subset is documented in [`RELOCATION_ABI_V1.md`](RELOCATION_ABI_V1.md). Neither
document establishes that an ISS kernel backend or an on-disk relocation-table
directory is implemented.

## Explicit non-guarantees

This contract does not claim that relocation records cover every relocation
needed by x86-64, ARM64, or RISC-V64. It does not define a complete calling
convention, TLS model, syscall interface, dynamic linking contract, sandbox, or
native process loader. Those require separate specifications and conformance
tests before being declared stable.
