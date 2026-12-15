# ICZ Format Specification v1

ICZ is a lossless package container with two explicit modes. This v1 reference implementation uses only Python 3 standard library modules.

## Common container

Fixed big-endian header: `magic[8], version:u16, mode:u16, entry_count:u32, manifest_length:u64, payload_length:u64`. The canonical UTF-8 JSON manifest follows, then payload bytes. ICZ magic is `ICZPKG1\0`, version 1. Manifest and payload lengths must exactly match the file size. SHA-256 protects each uncompressed chunk and each reconstructed file.

Chunk size is 65,536 bytes. Paths are relative POSIX paths; absolute paths, `..`, `.`, backslashes, NULs, drive-like prefixes and duplicate paths are rejected. Readers validate all bounds and hashes before extraction.

## LUFC (Lossless-Usable-for-Code)

Developer mode. Files are split into fixed-size chunks. Byte-identical chunks are stored once and subsequent occurrences reference the same payload extent. This is exact byte deduplication, not semantic function matching. It is suitable for immutable, position-independent code/data blocks. Relocation-sensitive or mutable regions must not be shared by a producer unless its build pipeline has proven them safe. No runtime search is required after references are resolved. Payload chunks remain raw, so deduplication itself adds no decompression cost.

## NCOM (Normal Compress)

General-purpose lossless mode. Each chunk is independently compressed with zlib/DEFLATE level 9. Independent chunks permit bounded decoding and integrity checks. Extracted bytes must match the source exactly.

## Security and limits

Readers reject unsupported versions/codecs, oversized manifests, excessive entry counts, invalid offsets, decompression overrun, hash mismatches, unsafe paths and duplicate names. SHA-256 is integrity detection, not a digital signature. ICZ v1 does not authenticate package publishers; do not treat an untrusted package as trusted executable code solely because it verifies.

## CLI

`python3 sdk/tools/ixs_container.py icz-pack DIR out.icz --mode lufc|ncom`
`python3 sdk/tools/ixs_container.py icz-verify out.icz`
`python3 sdk/tools/ixs_container.py icz-extract out.icz DIR`
