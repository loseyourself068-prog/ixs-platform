# Native ICZ / IYS status v1

The C++ host library provides native ICZ/IYS v1 package writers, verification and verify-before-extract APIs. It validates the 32-byte big-endian envelope, strict JSON manifest structure, record counts, safe relative paths, bounded raw/zlib blob extents, codec/mode consistency, and SHA-256 for each blob and reconstructed ICZ file.

IYS extraction is resources-only. It does not map or execute code, validate publisher signatures, or establish application trust. The Python standard-library tool remains the independent reference writer and interoperability oracle. Native C++ writers emit the same v1 profile, including ICZ LUFC deduplication, NCOM per-chunk zlib compression, and multi-architecture IYS code slices. `select_iys_code_slice` verifies the container and returns the selected architecture entry as inert bytes for a compatible runtime.

## Security and remaining scope

The extraction API verifies the entire package before writing, rejects unsafe
relative paths, checks resolved parent paths remain under the destination, and
refuses to overwrite existing extraction paths (including symlinks and hardlinks). IYS extraction writes resources only; code
slices remain opaque data. The host toolkit does not execute, map, or grant
permissions to IYS applications.

The native IYS writer currently emits an empty metadata object and dependency
list. Publisher signing/authentication and a trust-policy integration are not
part of ICZ/IYS v1 integrity checks. OS-level extraction sandboxing and a
production threat-model review remain required before security-critical use.
