#include "izs64/crypto.h"
#include "internal.hpp"
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <unordered_map>

namespace {
constexpr izs_status_t kOk = 0;
constexpr izs_status_t kInvalidArgument = -1;
constexpr izs_status_t kUnsupported = -2;
constexpr izs_status_t kProviderFailure = -3;
constexpr izs_status_t kNotFound = -4;
constexpr size_t kMaxInput = 64U * 1024U * 1024U;
using MdCtx = std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)>;

const EVP_MD *digest_for(uint32_t algorithm) {
    switch (algorithm) {
        case IZS_CRYPTO_SHA224: return EVP_sha224();
        case IZS_CRYPTO_SHA256: return EVP_sha256();
        case IZS_CRYPTO_SHA384: return EVP_sha384();
        case IZS_CRYPTO_SHA512: return EVP_sha512();
        case IZS_CRYPTO_SHA3_224: return EVP_sha3_224();
        case IZS_CRYPTO_SHA3_256: return EVP_sha3_256();
        case IZS_CRYPTO_SHA3_384: return EVP_sha3_384();
        case IZS_CRYPTO_SHA3_512: return EVP_sha3_512();
        case IZS_CRYPTO_BLAKE2B: return EVP_blake2b512();
        case IZS_CRYPTO_BLAKE2S: return EVP_blake2s256();
        default: return nullptr;
    }
}

bool valid_input(const void *p, size_t n) { return n <= kMaxInput && (p != nullptr || n == 0); }
izs_status_t allocate_buffer(izs_data_buffer *out, size_t size) {
    if (!out) return kInvalidArgument;
    out->data = nullptr; out->size = 0; out->capacity = 0;
    if (size == 0) return kOk;
    void *p = std::malloc(size);
    if (!p) return kProviderFailure;
    if (!izs::runtime::register_allocation(p, size)) { std::free(p); return kProviderFailure; }
    out->data = p; out->size = size; out->capacity = size;
    return kOk;
}
struct Context { uint32_t algorithm; MdCtx ctx{nullptr, EVP_MD_CTX_free}; };
std::mutex g_mutex;
std::unordered_map<uint64_t, std::unique_ptr<Context>> g_contexts;
std::atomic<uint64_t> g_next{1};
}

extern "C" izs_status_t izs_crypto_digest(uint32_t algorithm, const void *input, size_t input_size, izs_data_buffer *out) {
    if (!out || !valid_input(input, input_size)) return kInvalidArgument;
    out->data = nullptr; out->size = 0; out->capacity = 0;
    const EVP_MD *md = digest_for(algorithm);
    if (!md) return kUnsupported;
    MdCtx ctx(EVP_MD_CTX_new(), EVP_MD_CTX_free);
    if (!ctx || EVP_DigestInit_ex(ctx.get(), md, nullptr) != 1 ||
        (input_size && EVP_DigestUpdate(ctx.get(), input, input_size) != 1)) return kProviderFailure;
    const int n = EVP_MD_get_size(md);
    if (n <= 0 || allocate_buffer(out, static_cast<size_t>(n)) != kOk) return kProviderFailure;
    unsigned int written = 0;
    if (EVP_DigestFinal_ex(ctx.get(), static_cast<unsigned char *>(out->data), &written) != 1 || written != out->size) {
        izs_data_buffer_release(out); return kProviderFailure;
    }
    return kOk;
}

extern "C" izs_status_t izs_crypto_digest_init(uint32_t algorithm, izs_crypto_context_t *out_context) {
    if (!out_context) return kInvalidArgument;
    *out_context = 0;
    const EVP_MD *md = digest_for(algorithm);
    if (!md) return kUnsupported;
    auto item = std::make_unique<Context>();
    item->algorithm = algorithm;
    item->ctx.reset(EVP_MD_CTX_new());
    if (!item->ctx || EVP_DigestInit_ex(item->ctx.get(), md, nullptr) != 1) return kProviderFailure;
    uint64_t id = g_next.fetch_add(1);
    if (id == 0) id = g_next.fetch_add(1);
    { std::lock_guard lock(g_mutex); g_contexts.emplace(id, std::move(item)); }
    *out_context = id;
    return kOk;
}

extern "C" izs_status_t izs_crypto_digest_update(izs_crypto_context_t id, const void *data, size_t size) {
    if (!id || !valid_input(data, size)) return kInvalidArgument;
    std::lock_guard lock(g_mutex);
    auto it = g_contexts.find(id);
    if (it == g_contexts.end()) return kNotFound;
    return size == 0 || EVP_DigestUpdate(it->second->ctx.get(), data, size) == 1 ? kOk : kProviderFailure;
}

extern "C" izs_status_t izs_crypto_digest_final(izs_crypto_context_t id, izs_data_buffer *out) {
    if (!id || !out) return kInvalidArgument;
    out->data = nullptr; out->size = 0; out->capacity = 0;
    std::lock_guard lock(g_mutex);
    auto it = g_contexts.find(id);
    if (it == g_contexts.end()) return kNotFound;
    const int n = EVP_MD_CTX_get_size(it->second->ctx.get());
    if (n <= 0 || allocate_buffer(out, static_cast<size_t>(n)) != kOk) return kProviderFailure;
    unsigned int written = 0;
    if (EVP_DigestFinal_ex(it->second->ctx.get(), static_cast<unsigned char *>(out->data), &written) != 1 || written != out->size) {
        izs_data_buffer_release(out); return kProviderFailure;
    }
    g_contexts.erase(it);
    return kOk;
}

extern "C" izs_status_t izs_crypto_digest_reset(izs_crypto_context_t id) {
    if (!id) return kInvalidArgument;
    std::lock_guard lock(g_mutex);
    auto it = g_contexts.find(id);
    if (it == g_contexts.end()) return kNotFound;
    const EVP_MD *md = digest_for(it->second->algorithm);
    return md && EVP_DigestInit_ex(it->second->ctx.get(), md, nullptr) == 1 ? kOk : kProviderFailure;
}

extern "C" izs_status_t izs_crypto_xof(uint32_t algorithm, const void *input, size_t input_size, size_t output_size, izs_data_buffer *out) {
    if (!out || !valid_input(input, input_size) || output_size == 0 || output_size > kMaxInput) return kInvalidArgument;
    out->data = nullptr; out->size = 0; out->capacity = 0;
    const EVP_MD *md = algorithm == IZS_CRYPTO_SHAKE128 ? EVP_shake128() : algorithm == IZS_CRYPTO_SHAKE256 ? EVP_shake256() : nullptr;
    if (!md) return kUnsupported;
    MdCtx ctx(EVP_MD_CTX_new(), EVP_MD_CTX_free);
    if (!ctx || EVP_DigestInit_ex(ctx.get(), md, nullptr) != 1 || (input_size && EVP_DigestUpdate(ctx.get(), input, input_size) != 1)) return kProviderFailure;
    if (allocate_buffer(out, output_size) != kOk) return kProviderFailure;
    if (EVP_DigestFinalXOF(ctx.get(), static_cast<unsigned char *>(out->data), output_size) != 1) { izs_data_buffer_release(out); return kProviderFailure; }
    return kOk;
}

extern "C" izs_status_t izs_crypto_random(void *output, size_t output_size) {
    if (!valid_input(output, output_size) || output_size > static_cast<size_t>(INT_MAX)) return kInvalidArgument;
    return output_size == 0 || RAND_bytes(static_cast<unsigned char *>(output), static_cast<int>(output_size)) == 1 ? kOk : kProviderFailure;
}
extern "C" izs_status_t izs_crypto_random_bytes(izs_data_buffer *out, size_t requested_size) {
    if (!out || requested_size == 0 || requested_size > kMaxInput) return kInvalidArgument;
    if (allocate_buffer(out, requested_size) != kOk) return kProviderFailure;
    if (izs_crypto_random(out->data, requested_size) != kOk) { izs_data_buffer_release(out); return kProviderFailure; }
    return kOk;
}
extern "C" izs_status_t izs_crypto_random_get_status(uint32_t *out_health_state) {
    if (!out_health_state) return kInvalidArgument;
    *out_health_state = RAND_status() == 1 ? 1U : 0U;
    return kOk;
}
