# IXS Platform status after CryptoCore and Platform Sync API v1

## Implemented reference tooling

- **ICZ:** Python reference packer, verifier, and extractor. LUFC uses exact 64 KiB chunk deduplication; NCOM uses zlib/DEFLATE.
- **IYS:** Python reference single-file package builder, validator, and optional resource extractor. Multi-architecture slices are supported as container metadata.
- **Integrity:** SHA-256 per chunk/blob and reconstructed file. This is integrity checking, not publisher authentication or code signing.

## Architecture identifiers

- The Python ICZ/IYS container reference tool recognizes x86-64, ARM32, ARM64, RISC-V32, and RISC-V64 slice identifiers.
- The C++ IXS host toolkit architecture enum currently covers x86-64, ARM64, and RISC-V64 only.
- Container metadata support does not imply compiler, ABI, relocation, or native runtime support for that architecture.
- XPS is canceled and excluded.

## Not implemented

- Native C/C++ ICZ encoder/decoder libraries.
- Native IYS executable loader/runtime.
- IZS64 OS-service provider/runtime.
- CryptoCore provider and Platform Sync runtime.
- Process loader, OS ABI adapters, signing/trust policy integration, architecture relocation backends, capability enforcement, or IXS-Runner.
