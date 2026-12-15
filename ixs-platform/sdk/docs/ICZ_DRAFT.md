# ICZ v1 implemented host package profile

Status: **native C++ writer, verifier and verify-before-extract implementation exists**. This document supersedes the earlier design draft.

## Envelope

The 32-byte envelope is big-endian: 8-byte magic `ICZPKG1\0`, u16 version (1), u16 mode (1=LUFC, 2=NCOM), u32 record count, u64 manifest length, and u64 payload length. The manifest is canonical UTF-8 JSON. The payload contains referenced blobs. File size must exactly equal header + manifest + payload.

## Modes

- **LUFC (mode 1):** lossless 64 KiB chunking with exact-content deduplication. Chunks are stored raw.
- **NCOM (mode 2):** lossless 64 KiB chunking with zlib/DEFLATE compression.

Each entry records a safe relative path, file size, SHA-256 digest, and ordered chunk descriptors. Each blob descriptor contains payload offset, stored size, decoded size, codec and SHA-256. Verification checks canonical JSON, exact record count, path safety, bounded blob ranges, codec/mode consistency, decoded lengths, chunk totals and both blob/file digests.

## Security boundary

Extraction occurs only after full package verification, rejects traversal and duplicate paths, verifies resolved destinations remain under the destination root, and refuses overwrites. ICZ v1 integrity does not authenticate a publisher. Do not treat a valid SHA-256 digest as publisher identity or signature trust.

Native APIs are in `ixs/native_containers.hpp`; link `ICZ::native` or `IXS::ixs`. The Python implementation in `sdk/tools/ixs_container.py` is an independent interoperability reference.
