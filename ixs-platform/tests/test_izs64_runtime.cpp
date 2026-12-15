#include "izs64/crypto.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>

int main() {
    constexpr char msg[] = "abc";
    izs_data_buffer digest{};
    assert(izs_crypto_digest(IZS_CRYPTO_SHA256, msg, 3, &digest) == 0);
    const std::array<uint8_t,32> expected{0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad};
    assert(digest.size == expected.size());
    assert(std::memcmp(digest.data, expected.data(), expected.size()) == 0);
    izs_data_buffer_release(&digest);
    assert(digest.data == nullptr && digest.size == 0 && digest.capacity == 0);

    izs_crypto_context_t context = 0;
    assert(izs_crypto_digest_init(IZS_CRYPTO_SHA512, &context) == 0 && context != 0);
    assert(izs_crypto_digest_update(context, msg, 1) == 0);
    assert(izs_crypto_digest_update(context, msg + 1, 2) == 0);
    izs_data_buffer streamed{};
    assert(izs_crypto_digest_final(context, &streamed) == 0 && streamed.size == 64);
    izs_data_buffer_release(&streamed);
    assert(izs_crypto_digest_final(context, &streamed) == -4);

    izs_crypto_context_t reusable = 0;
    assert(izs_crypto_digest_init(IZS_CRYPTO_SHA256, &reusable) == 0);
    assert(izs_crypto_digest_update(reusable, msg, 3) == 0);
    assert(izs_crypto_digest_reset(reusable) == 0);
    assert(izs_crypto_digest_update(reusable, msg, 3) == 0);
    assert(izs_crypto_digest_final(reusable, &streamed) == 0);
    izs_data_buffer_release(&streamed);

    uint8_t foreign_byte = 0x5a;
    izs_data_buffer foreign{&foreign_byte, 1, 1};
    izs_data_buffer_release(&foreign);
    assert(foreign.data == nullptr && foreign.size == 0 && foreign.capacity == 0);
    assert(foreign_byte == 0x5a);

    izs_data_buffer shake{};
    assert(izs_crypto_xof(IZS_CRYPTO_SHAKE128, msg, 3, 48, &shake) == 0 && shake.size == 48);
    izs_data_buffer_release(&shake);

    std::array<uint8_t,32> random{};
    assert(izs_crypto_random(random.data(), random.size()) == 0);
    uint32_t health = 0;
    assert(izs_crypto_random_get_status(&health) == 0 && health == 1);
    assert(izs_crypto_digest(IZS_CRYPTO_MD5, msg, 3, &digest) == -2);
    assert(izs_crypto_digest(IZS_CRYPTO_SHA256, nullptr, 3, &digest) == -1);
    std::cout << "IZS64 runtime tests passed\n";
}
