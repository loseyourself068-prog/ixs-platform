# IXS v1 reference layout

All integer fields are little-endian. Fixed header size: 96 bytes. Magic: `IXS\x01`.

| Offset | Size | Field |
|---:|---:|---|
| 0 | 4 | Magic |
| 4 | 2 | Header size (96) |
| 6 | 2 | Format version (1) |
| 8 | 4 | Image flags |
| 12 | 2 | Architecture: 1 x86_64, 2 ARM64, 3 RISC-V64 |
| 14 | 2 | ABI revision |
| 16 | 8 | Entry virtual address |
| 24 | 8 | Preferred image base |
| 32 | 8 | Exact file size |
| 40 | 4 | Section table offset |
| 44 | 4 | Section count |
| 48 | 4 | Manifest offset |
| 52 | 4 | Manifest byte length |
| 56 | 4 | Import table offset |
| 60 | 4 | Import count |
| 64 | 4 | Signature record offset |
| 68 | 4 | Signature record size |
| 72 | 4 | Header CRC32 (computed with this field zero) |
| 76 | 4 | Reserved, zero |
| 80 | 8 | Build identifier |
| 88 | 8 | Reserved, zero |

A section record is 48 bytes: name[8], type u32, flags u32, file offset u64, file size u64, virtual address u64, memory size u64. Section file payloads and metadata tables must not overlap. `memory_size` must be at least `file_size`.

A manifest is expected to contain UTF-8 key/value text, one `key=value` pair per line. The parser validates UTF-8 (rejecting overlong encodings, surrogate code points, out-of-range code points and NUL), key/value structure, size limits and duplicate keys. Unknown keys are preserved. Import records are 24 bytes: FNV-1a-64 symbol hash, ABI u32, flags u32, minimum version u32, reserved u32 (zero).

The signature record is 96 bytes: 32-byte key identifier followed by a 64-byte Ed25519 signature. The key identifier is the first 32 bytes of SHA-512(public key), used only to select a matching key. Trust is established only when verification succeeds against a public key supplied by the caller.

Image flags: `0x1` PIE, `0x2` SIGNED, `0x4` SYSTEM_APP. Section flags: `0x1` read, `0x2` write, `0x4` execute, `0x8` zero-fill, `0x10` immutable. Writable+executable and writable+immutable sections are rejected.

The header CRC32 is computed over the 96-byte header with bytes 72..75 set to zero. `parse_image` validates structure and reserved bytes; `verify_image` separately validates the CRC and optional trusted-key signature. A successful parse alone is not an integrity or trust decision.

This layout is a project reference specification. Freeze and review it before external adoption.
