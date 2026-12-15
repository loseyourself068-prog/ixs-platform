# IYS v1 implemented host package profile

Status: **native C++ writer, verifier, resource extractor and architecture-slice selector exist**. This document supersedes the earlier design draft.

## Envelope and contents

IYS uses a 32-byte big-endian envelope with magic `IYSAPP1\0`, u16 version (1), u16 flags (currently zero), u32 section count, u64 manifest length and u64 payload length. The canonical UTF-8 JSON manifest describes application metadata, architecture-specific code slices, and resources. Code slices are tagged by architecture and entry name; resources are named byte blobs.

## Runtime boundary

The host library can verify the complete package, extract resources, and return a verified architecture-specific code slice as inert bytes. It does **not** map or execute that code, create a process, resolve imports for a live process, or establish publisher trust. The current native writer emits an empty metadata object and dependency list.

## Integrity and trust

Blob SHA-256, canonical manifest validation, bounded ranges, safe relative paths, and verify-before-extract are implemented. Publisher authentication and a trust-policy integration are not part of IYS v1. A hash proves content consistency, not who published the package.

Native APIs are in `ixs/native_containers.hpp`; link `IYS::native` or `IXS::ixs`. The Python implementation in `sdk/tools/ixs_container.py` is an independent interoperability reference.
