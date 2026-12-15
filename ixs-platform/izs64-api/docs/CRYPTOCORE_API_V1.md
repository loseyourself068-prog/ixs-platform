# IZS64 CryptoCore API v1

Adds a provider-neutral cryptographic interface covering the algorithm families requested for IXS: digest/XOF, authenticated encryption, asymmetric keys, signatures, KEM, MAC, password hashing, KDF, random generation, certificates, trust stores and protected key storage.

## Algorithm coverage

The algorithm identifiers include MD5, SHA-1, SHA-2, SHA-3, SHAKE, BLAKE2, BLAKE3, RIPEMD-160, Whirlpool; AES-GCM/CCM/XTS, ChaCha20-Poly1305 and XChaCha20-Poly1305; RSA, X25519/X448, NIST curves, Ed25519/Ed448, ECDSA/ECDH; ML-DSA, SLH-DSA and ML-KEM; HMAC, KMAC, Poly1305, GMAC, CMAC; Argon2 variants, scrypt, bcrypt, PBKDF2; HKDF and SP 800-108; and HMAC/Hash/CTR-DRBG plus platform CSPRNG.

CRC, Adler, Fletcher, FNV-1a, MurmurHash3, xxHash and CityHash remain integrity/performance checksum utilities, not cryptographic primitives. They must not be used for signatures, password storage or adversarial integrity. Merkle structures, TLS 1.3, X.509, PKCS#8, PKCS#11, CMS, COSE and CBOR are protocol/format facilities and should be specified in separate companion APIs rather than misrepresented as hash algorithms.

## Security rules

- MD5 and SHA-1 are compatibility-only and must be rejected for new security-sensitive uses.
- AEAD APIs require explicit nonce and tag parameters; callers must ensure nonce uniqueness for modes that require it. Decryption must not release unauthenticated plaintext.
- AES-XTS is for storage sectors/data units and does not authenticate data.
- Password hashing defaults to Argon2id with provider-enforced resource bounds; weak/legacy choices are compatibility-only.
- Private key material remains provider-owned; key handles are opaque and revocable.
- Random bytes come from a platform CSPRNG seeded by trusted entropy. Applications cannot claim entropy by submitting arbitrary bytes.
- Post-quantum algorithms require exact standardized parameter sets and versioned encodings. Hybrid key establishment needs a separate reviewed profile.
- Implementations must use vetted cryptographic providers, constant-time primitives where applicable, known-answer tests, self-tests and independent review.

All declarations are API contracts only. This addition does not implement these algorithms or imply kernel support. All `izs_data_buffer` outputs use `izs_data_buffer_release`.
