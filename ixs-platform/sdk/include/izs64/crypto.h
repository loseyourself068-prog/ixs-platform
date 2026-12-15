#ifndef IZS64_CRYPTO_H
#define IZS64_CRYPTO_H
/* IZS64 CryptoCore API v1. Declaration-only public contract.
 * SPDX-License-Identifier: GPL-2.0-or-later
 * All cryptographic implementations must use vetted providers. */
#include <stddef.h>
#include <stdint.h>
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_crypto_key_t;
typedef uint64_t izs_crypto_context_t;
typedef uint64_t izs_crypto_operation_t;
typedef uint64_t izs_crypto_certificate_t;
typedef uint64_t izs_crypto_kem_key_t;

typedef enum izs_crypto_algorithm {
    IZS_CRYPTO_MD5=1, IZS_CRYPTO_SHA1, IZS_CRYPTO_SHA224, IZS_CRYPTO_SHA256,
    IZS_CRYPTO_SHA384, IZS_CRYPTO_SHA512, IZS_CRYPTO_SHA512_256,
    IZS_CRYPTO_SHA3_224, IZS_CRYPTO_SHA3_256, IZS_CRYPTO_SHA3_384,
    IZS_CRYPTO_SHA3_512, IZS_CRYPTO_SHAKE128, IZS_CRYPTO_SHAKE256,
    IZS_CRYPTO_BLAKE2B, IZS_CRYPTO_BLAKE2S, IZS_CRYPTO_BLAKE3,
    IZS_CRYPTO_RIPEMD160, IZS_CRYPTO_WHIRLPOOL,
    IZS_CRYPTO_AES_128_GCM, IZS_CRYPTO_AES_192_GCM, IZS_CRYPTO_AES_256_GCM,
    IZS_CRYPTO_AES_128_CCM, IZS_CRYPTO_AES_256_CCM, IZS_CRYPTO_CHACHA20_POLY1305,
    IZS_CRYPTO_XCHACHA20_POLY1305, IZS_CRYPTO_AES_256_XTS,
    IZS_CRYPTO_RSA_2048, IZS_CRYPTO_RSA_3072, IZS_CRYPTO_RSA_4096,
    IZS_CRYPTO_X25519, IZS_CRYPTO_X448, IZS_CRYPTO_P256, IZS_CRYPTO_P384,
    IZS_CRYPTO_P521, IZS_CRYPTO_ED25519, IZS_CRYPTO_ED448, IZS_CRYPTO_ECDSA,
    IZS_CRYPTO_ECDH, IZS_CRYPTO_RSA_PSS,
    IZS_CRYPTO_ML_DSA_44, IZS_CRYPTO_ML_DSA_65, IZS_CRYPTO_ML_DSA_87,
    IZS_CRYPTO_SLH_DSA, IZS_CRYPTO_ML_KEM_512, IZS_CRYPTO_ML_KEM_768,
    IZS_CRYPTO_ML_KEM_1024,
    IZS_CRYPTO_HMAC_SHA256, IZS_CRYPTO_HMAC_SHA384, IZS_CRYPTO_HMAC_SHA512,
    IZS_CRYPTO_KMAC128, IZS_CRYPTO_KMAC256, IZS_CRYPTO_POLY1305,
    IZS_CRYPTO_GMAC, IZS_CRYPTO_CMAC,
    IZS_CRYPTO_ARGON2ID, IZS_CRYPTO_ARGON2I, IZS_CRYPTO_ARGON2D,
    IZS_CRYPTO_SCRYPT, IZS_CRYPTO_BCRYPT, IZS_CRYPTO_PBKDF2,
    IZS_CRYPTO_HKDF_SHA256, IZS_CRYPTO_HKDF_SHA384, IZS_CRYPTO_HKDF_SHA512,
    IZS_CRYPTO_SP800_108_KDF,
    IZS_CRYPTO_HMAC_DRBG, IZS_CRYPTO_HASH_DRBG, IZS_CRYPTO_CTR_DRBG,
    IZS_CRYPTO_CSPRNG
} izs_crypto_algorithm;

typedef enum izs_crypto_usage {
    IZS_CRYPTO_USE_DIGEST=1u, IZS_CRYPTO_USE_ENCRYPT=2u,
    IZS_CRYPTO_USE_DECRYPT=4u, IZS_CRYPTO_USE_SIGN=8u,
    IZS_CRYPTO_USE_VERIFY=16u, IZS_CRYPTO_USE_DERIVE=32u,
    IZS_CRYPTO_USE_WRAP=64u
} izs_crypto_usage;

typedef struct izs_crypto_options {
    uint32_t struct_size; uint32_t version; uint32_t flags; uint32_t reserved;
    uint64_t memory_limit; uint64_t operation_timeout_ns;
} izs_crypto_options;
typedef struct izs_crypto_aead_params {
    uint32_t struct_size; uint32_t algorithm; uint32_t tag_size; uint32_t flags;
    const void *nonce; size_t nonce_size;
    const void *associated_data; size_t associated_data_size;
} izs_crypto_aead_params;
typedef struct izs_crypto_key_info {
    uint32_t struct_size; uint32_t algorithm; uint32_t usage; uint32_t flags;
    uint64_t key_bits; uint64_t creation_time_ns;
} izs_crypto_key_info;
typedef struct izs_crypto_kdf_params {
    uint32_t struct_size; uint32_t algorithm; uint32_t iterations; uint32_t lanes;
    uint64_t memory_kib; uint64_t output_size;
} izs_crypto_kdf_params;
typedef struct izs_crypto_certificate_info {
    uint32_t struct_size; uint32_t version; uint64_t not_before_ns; uint64_t not_after_ns;
    char subject[256]; char issuer[256];
} izs_crypto_certificate_info;

/* Digest and extendable-output functions. Legacy hashes are compatibility-only. */
izs_status_t izs_crypto_digest(uint32_t algorithm, const void *input, size_t input_size, izs_data_buffer *out_digest);
izs_status_t izs_crypto_digest_init(uint32_t algorithm, izs_crypto_context_t *out_context);
izs_status_t izs_crypto_digest_update(izs_crypto_context_t context, const void *data, size_t size);
izs_status_t izs_crypto_digest_final(izs_crypto_context_t context, izs_data_buffer *out_digest);
izs_status_t izs_crypto_xof(uint32_t algorithm, const void *input, size_t input_size, size_t output_size, izs_data_buffer *out);
izs_status_t izs_crypto_digest_reset(izs_crypto_context_t context);

/* Authenticated encryption. Nonce uniqueness and tag verification are mandatory. */
izs_status_t izs_crypto_aead_encrypt(izs_crypto_key_t key, const izs_crypto_aead_params *params, const void *plaintext, size_t plaintext_size, izs_data_buffer *out_ciphertext);
izs_status_t izs_crypto_aead_decrypt(izs_crypto_key_t key, const izs_crypto_aead_params *params, const void *ciphertext, size_t ciphertext_size, izs_data_buffer *out_plaintext);
izs_status_t izs_crypto_aead_get_limits(uint32_t algorithm, void *out_limits, size_t limits_size);
izs_status_t izs_crypto_xts_crypt(izs_crypto_key_t key, uint8_t encrypt, uint64_t data_unit_number, const void *input, size_t input_size, izs_data_buffer *out);

/* Keys, asymmetric operations and signatures. Private key bytes remain provider-owned. */
izs_status_t izs_crypto_key_import(uint32_t algorithm, uint32_t usage, const void *encoded, size_t encoded_size, izs_crypto_key_t *out_key);
izs_status_t izs_crypto_key_export_public(izs_crypto_key_t key, izs_data_buffer *out_public_key);
izs_status_t izs_crypto_key_get_info(izs_crypto_key_t key, izs_crypto_key_info *out_info);
izs_status_t izs_crypto_key_destroy(izs_crypto_key_t key);
izs_status_t izs_crypto_key_rotate(izs_crypto_key_t key, izs_crypto_key_t *out_replacement);
izs_status_t izs_crypto_sign(izs_crypto_key_t key, uint32_t algorithm, const void *message, size_t message_size, izs_data_buffer *out_signature);
izs_status_t izs_crypto_verify(izs_crypto_key_t key, uint32_t algorithm, const void *message, size_t message_size, const void *signature, size_t signature_size, uint8_t *out_valid);
izs_status_t izs_crypto_key_agreement(izs_crypto_key_t private_key, uint32_t algorithm, const void *peer_public_key, size_t peer_public_key_size, izs_data_buffer *out_secret);

/* KEM and post-quantum operations. */
izs_status_t izs_crypto_kem_generate(uint32_t algorithm, izs_crypto_kem_key_t *out_key, izs_data_buffer *out_public_key);
izs_status_t izs_crypto_kem_encapsulate(uint32_t algorithm, const void *public_key, size_t public_key_size, izs_data_buffer *out_ciphertext, izs_data_buffer *out_shared_secret);
izs_status_t izs_crypto_kem_decapsulate(izs_crypto_kem_key_t key, const void *ciphertext, size_t ciphertext_size, izs_data_buffer *out_shared_secret);
izs_status_t izs_crypto_kem_destroy(izs_crypto_kem_key_t key);

/* MAC, password hashing and KDF. */
izs_status_t izs_crypto_mac(uint32_t algorithm, izs_crypto_key_t key, const void *data, size_t size, izs_data_buffer *out_mac);
izs_status_t izs_crypto_mac_verify(uint32_t algorithm, izs_crypto_key_t key, const void *data, size_t size, const void *mac, size_t mac_size, uint8_t *out_valid);
izs_status_t izs_crypto_password_hash(uint32_t algorithm, const izs_crypto_kdf_params *params, const void *password, size_t password_size, const void *salt, size_t salt_size, izs_data_buffer *out_hash);
izs_status_t izs_crypto_password_verify(uint32_t algorithm, const void *password, size_t password_size, const void *encoded_hash, size_t encoded_hash_size, uint8_t *out_valid);
izs_status_t izs_crypto_kdf(uint32_t algorithm, const izs_crypto_kdf_params *params, const void *input_key, size_t input_key_size, const void *salt, size_t salt_size, const void *info, size_t info_size, izs_data_buffer *out_key);

/* Randomness and entropy. CSPRNG output is provided only by the platform provider. */
izs_status_t izs_crypto_random(void *output, size_t output_size);
izs_status_t izs_crypto_random_bytes(izs_data_buffer *out_random, size_t requested_size);
izs_status_t izs_crypto_random_get_status(uint32_t *out_health_state);
izs_status_t izs_crypto_entropy_add(const void *entropy, size_t size, uint32_t source_id);

/* Certificates, trust and secure storage. */
izs_status_t izs_crypto_certificate_parse(const void *encoded, size_t encoded_size, izs_crypto_certificate_t *out_certificate);
izs_status_t izs_crypto_certificate_get_info(izs_crypto_certificate_t certificate, izs_crypto_certificate_info *out_info);
izs_status_t izs_crypto_certificate_validate(izs_crypto_certificate_t certificate, uint32_t validation_flags);
izs_status_t izs_crypto_certificate_destroy(izs_crypto_certificate_t certificate);
izs_status_t izs_crypto_trust_store_add(const void *certificate, size_t certificate_size);
izs_status_t izs_crypto_trust_store_remove(const void *certificate_fingerprint, size_t fingerprint_size);
izs_status_t izs_crypto_secure_key_create(uint32_t algorithm, uint32_t usage, izs_crypto_key_t *out_key);
izs_status_t izs_crypto_secure_key_unwrap(izs_crypto_key_t wrapping_key, const void *wrapped, size_t wrapped_size, izs_crypto_key_t *out_key);
izs_status_t izs_crypto_secure_memory_lock(void *memory, size_t size);
izs_status_t izs_crypto_secure_memory_wipe(void *memory, size_t size);
izs_status_t izs_crypto_provider_get_info(uint32_t provider_index, void *out_info, size_t info_size);
izs_status_t izs_crypto_provider_self_test(uint32_t provider_id, uint32_t *out_status);

/* All data buffers are released with izs_data_buffer_release(). */
#ifdef __cplusplus
}
#endif
#endif
