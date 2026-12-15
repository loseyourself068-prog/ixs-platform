# CryptoCore Provider Implementation Status v1

CryptoCore v1 currently has a deliberately narrow host-provider implementation.
The provider boundary is OpenSSL EVP/RAND, linked through the existing IXS
library target. It does not expose OpenSSL objects or provider-specific handles
through the C ABI.

## Available functions

- One-shot digest: SHA-224/256/384/512, SHA3-224/256/384/512, BLAKE2b-512,
  BLAKE2s-256.
- Streaming digest: init, update, final, reset for the same digest set.
- Extendable output: SHAKE128 and SHAKE256.
- Random generation: caller-buffer CSPRNG, allocated random buffer, and
  provider readiness status.

## Explicitly unsupported

All other declarations in `crypto.h` remain unsupported or unlinked, including
AEAD, XTS, key import/export and lifecycle, Ed25519 through this IZS64 API,
ECDH, RSA, ML-DSA, ML-KEM, MAC, password hashing, KDF, certificate parsing and
validation, trust-store management, secure-key operations, and entropy input.
The existing IXS image-signing Ed25519 implementation is a separate internal
facility and is not evidence that these IZS64 entry points are implemented.

## ABI notes

The implementation currently returns 0 for success, -1 for invalid arguments,
-2 for unsupported operations, -3 for provider/allocation failure, and -4 for
unknown or finalized context handles. These values are provisional and must
not be treated as a frozen global IZS64 status enum. Context handles are
process-local, opaque, monotonically allocated values. `digest_final` consumes
a context. `digest_reset` resets an active context.

All inputs are limited to 64 MiB per call. Runtime-owned output buffers must be
released through `izs_data_buffer_release`; the allocator tracks exact pointer
ownership and allocation size, wipes owned memory before freeing, and safely
clears but does not free unknown pointers. The caller must not copy an owned
buffer and release both copies.

## Security boundary

The host implementation inherits the security properties and configuration of
the linked OpenSSL build. It is not a kernel service, secure enclave, locked
memory allocator, hardware-backed key store, or a formally audited provider.
Production use requires provider-version pinning, platform-specific testing,
fuzzing, and an independent cryptographic review.
