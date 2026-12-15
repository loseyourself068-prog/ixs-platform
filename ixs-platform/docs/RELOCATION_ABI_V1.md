# IXS generic base-relocation ABI v1

Status: the four generic data relocations below are implemented by the host
library and tested for all three architecture identifiers. They are **not** a
replacement for instruction-specific ELF/PE/Mach-O relocation families.

## Record

Each record is 24 bytes, little-endian:

| Offset | Width | Meaning |
|---:|---:|---|
| 0 | 8 | Target byte offset within the materialized image |
| 8 | 8 | Signed two's-complement addend `A` |
| 16 | 2 | Kind: 1=ABS64, 2=REL64, 3=ABS32, 4=REL32 |
| 18 | 2 | Flags, must be zero in v1 |
| 20 | 4 | Reserved, must be zero |

Records must be sorted by target offset, non-overlapping, and fully contained
within the image. All validation and arithmetic occurs before any patch is
committed. A failed relocation leaves the input buffer unchanged.

## Formulas

Let `B` be the actual load base, `P` the preferred image base, `O` the target
offset, and `A` the signed addend.

- ABS64: write `B + A` as an unsigned 64-bit value.
- ABS32: write `B + A` if it fits in unsigned 32 bits.
- REL64: write `A - O` as a signed 64-bit displacement.
- REL32: write `A - O` if it fits in signed 32 bits.

For relative records, `A` denotes the image-relative target value plus any
source-level addend. Because both target and place move by the same base delta,
the relative displacement is invariant under rebasing. For absolute records,
`A` is an image-relative address/addend and is rebased using `B`.

## Architecture scope

These four records are data relocations and have identical byte semantics on
x86-64, ARM64, and RISC-V64. They do not encode or patch architecture-specific
instruction fields, branch ranges, GOT/PLT entries, TLS descriptors, or dynamic
linker structures. Such relocation kinds are reserved until separately
specified and implemented with architecture-specific conformance vectors.

The current IXS v1 header does not yet expose a relocation-table directory.
Callers of the launch API must supply decoded relocation records explicitly.
Until the on-disk relocation directory is specified, images requiring dynamic
relocation are not independently self-describing and must not be advertised as
portable PIE executables.
