# IYS Format Specification v1

IYS is a single physical `.iys` file containing application metadata, one or more architecture-specific code slices, resources and dependency metadata. It is a package format, not a universal machine-code format. A host needs a compatible CPU slice, ABI, runtime and OS services.

## Container

Fixed big-endian header: `magic[8], version:u16, flags:u16, section_count:u32, manifest_length:u64, payload_length:u64`. Magic `IYSAPP1\0`, version 1. Canonical UTF-8 JSON manifest follows, then payload. Every section blob records offset, stored size, raw size, codec and SHA-256. v1 code/resources use raw storage.

## Architecture IDs

`x86_64=1`, `arm32=2`, `arm64=3`, `riscv32=4`, `riscv64=5`. XPS is not part of the current roadmap. A multi-architecture app can contain multiple code sections, one per supported architecture. The v1 CLI accepts repeated `--slice ARCH=FILE` arguments to produce a multi-architecture file in one build invocation.

## Sections and launch contract

`code` sections name an entry point and architecture. `resource` sections contain named assets. Metadata includes application ID/name/version, entry symbol, dependency list and application metadata. The validator verifies all sections and the declared entry slice before a consumer attempts mapping or execution. Resource extraction is optional; normal consumers can read blobs directly from the container.

## Security and scope

The reader checks exact file lengths, section bounds, architecture declarations, unique resource names and SHA-256. Hashes detect corruption but do not authenticate publishers. v1 has no signed-publisher trust model, relocation/mapping ABI, OS capability grant system or native process launcher. The IXS SDK therefore builds and validates IYS packages but does not execute them. Native launch remains the responsibility of a compatible IXS runtime/Runner integrated with the host OS.

## CLI

`python3 sdk/tools/ixs_container.py iys-pack app.iys --id org.example.app --name Example --version 1.0 --slice x86_64=main-x86.bin --slice arm64=main-arm.bin --resource icon.png=assets/icon.png`
`python3 sdk/tools/ixs_container.py iys-verify app.iys`
`python3 sdk/tools/ixs_container.py iys-resources app.iys output-dir`
