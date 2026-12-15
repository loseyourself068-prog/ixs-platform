# IZS64 Host Runtime v1 (initial implementation slice)

This document records the first host-side runtime implementation. It is not a
kernel syscall ABI and does not claim that the full IZS64 catalogue is live.

## Implemented surface

- `izs_data_buffer_release`: releases buffers allocated by this runtime, wipes
the allocation before freeing it, and clears all fields. Buffers returned by
other allocators must not be passed to this function.
- `izs_crypto_digest` and streaming digest init/update/final/reset for SHA-224,
SHA-256, SHA-384, SHA-512, SHA3-224/256/384/512, BLAKE2b-512 and BLAKE2s-256.
- `izs_crypto_xof` for SHAKE128 and SHAKE256.
- `izs_crypto_random`, `izs_crypto_random_bytes`, and
`izs_crypto_random_get_status`, backed by OpenSSL's platform CSPRNG provider.

## Status values in this implementation

| Value | Meaning |
|---:|---|
| 0 | Success |
| -1 | Invalid argument or input exceeds runtime bounds |
| -2 | Algorithm or operation is not supported by this provider slice |
| -3 | Provider or allocation failure |
| -4 | Unknown or already-finalized context handle |

These values are implementation-local pending a separately versioned IZS64
status-code contract. Context handles are process-local opaque tokens. Digest
contexts are serialized by an internal mutex. A successful `digest_final`
consumes the context; callers must not reuse it.

## Deliberate non-claims

AEAD, key import/export, signatures, KEM, MAC, password hashing, KDF, XTS,
certificate validation, trust stores, secure-key storage, and entropy injection
are not implemented by this slice. Algorithms listed in the public enum are
not thereby supported. In particular, legacy hashes are not enabled. The
runtime currently targets a host process and does not provide kernel services,
secure hardware storage, locked memory, or OS-level isolation.

## Limits and ownership

Input and output operations are bounded to 64 MiB per call. Returned
`izs_data_buffer` allocations are owned by the IXS runtime and must be released
with `izs_data_buffer_release`. The runtime never accepts caller-provided
allocator metadata. The host provider is OpenSSL EVP/RAND; provider version and
build configuration remain part of the deployment's security review.
