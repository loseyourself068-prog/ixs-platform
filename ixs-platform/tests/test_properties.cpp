#include "ixs/byte_reader.hpp"
#include "ixs/checked_math.hpp"
#include "ixs/format.hpp"
#include "ixs/imports.hpp"
#include <algorithm>
#include "ixs/security.hpp"
#include "ixs/widget_runtime.hpp"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

using namespace ixs;

namespace {
void byte_reader_properties() {
    std::array<std::byte, 16> bytes{};
    for (std::size_t i = 0; i < bytes.size(); ++i)
        bytes[i] = static_cast<std::byte>(i);
    ByteReader reader(bytes);
    assert(reader.size() == bytes.size());
    assert(reader.u8(0).value() == 0);
    assert(reader.u16(0).value() == 0x0100);
    assert(reader.u32(0).value() == 0x03020100);
    assert(reader.u64(0).value() == 0x0706050403020100ULL);
    assert(reader.u64(8).value() == 0x0f0e0d0c0b0a0908ULL);
    assert(reader.fixed_string(1, 4).value().size() == 4);
    for (std::uint64_t offset = 0; offset <= 16; ++offset) {
        for (std::uint64_t length = 0; length <= 16; ++length) {
            auto result = reader.slice(offset, length);
            assert(static_cast<bool>(result) == (offset <= 16 && length <= 16 - offset));
        }
    }
    assert(!reader.u8(16));
    assert(!reader.u16(15));
    assert(!reader.u32(13));
    assert(!reader.u64(9));
}

void checked_math_properties() {
    for (std::uint64_t a = 0; a < 256; ++a) {
        for (std::uint64_t b = 0; b < 256; ++b) {
            assert(checked_add(a, b).value() == a + b);
            assert(checked_mul(a, b).value() == a * b);
            assert(range_inside(a, b, 512) == (a <= 512 && b <= 512 - a));
        }
    }
    assert(!checked_add(UINT64_MAX, 1));
    assert(!checked_add(UINT64_MAX - 4, 5));
    assert(checked_add(UINT64_MAX - 4, 4).value() == UINT64_MAX);
    assert(!checked_mul(UINT64_MAX, 2));
    assert(!checked_mul(UINT64_MAX / 2 + 1, 2));
    assert(checked_mul(UINT64_MAX, 1).value() == UINT64_MAX);
    assert(range_inside(UINT64_MAX, 0, UINT64_MAX));
    assert(!range_inside(UINT64_MAX, 1, UINT64_MAX));
}

void crypto_known_answers() {
    const std::string input = "123456789";
    std::vector<std::byte> bytes;
    for (unsigned char c : input) bytes.push_back(static_cast<std::byte>(c));
    assert(crc32(bytes) == 0xcbf43926U);
    auto digest = sha512({});
    assert(digest);
    const std::array<unsigned char, 8> prefix{0xcf,0x83,0xe1,0x35,0x7e,0xef,0xb8,0xbd};
    for (std::size_t i = 0; i < prefix.size(); ++i)
        assert(std::to_integer<unsigned char>(digest.value()[i]) == prefix[i]);
    assert(fnv1a64("") == 0xcbf29ce484222325ULL);
    assert(fnv1a64("a") == 0xaf63dc4c8601ec8cULL);
}

void byte_reader_string_edges() {
    const std::array<std::byte, 8> bytes{
        std::byte{'a'}, std::byte{'b'}, std::byte{0}, std::byte{'c'},
        std::byte{'d'}, std::byte{0}, std::byte{'e'}, std::byte{'f'}
    };
    ByteReader reader(bytes);
    assert(reader.fixed_string(0, 8).value() == "ab");
    assert(reader.fixed_string(3, 5).value() == "cd");
    assert(reader.fixed_string(6, 2).value() == "ef");
    assert(!reader.fixed_string(7, 2));
    assert(!reader.slice(UINT64_MAX, 1));
    assert(!reader.slice(1, UINT64_MAX));
}

void crc_incremental_reference_cases() {
    const std::array<std::byte, 0> empty{};
    assert(crc32(empty) == 0);
    const std::array<std::byte, 1> zero{std::byte{0}};
    const std::array<std::byte, 1> one{std::byte{1}};
    assert(crc32(zero) != crc32(one));
    std::array<std::byte, 512> block{};
    for (std::size_t i = 0; i < block.size(); ++i)
        block[i] = static_cast<std::byte>((i * 13U + 7U) & 0xffU);
    for (std::size_t split = 0; split <= block.size(); ++split) {
        std::vector<std::byte> joined(block.begin(), block.begin() + static_cast<std::ptrdiff_t>(split));
        joined.insert(joined.end(), block.begin() + static_cast<std::ptrdiff_t>(split), block.end());
        assert(crc32(joined) == crc32(block));
    }
}

void fnv_hash_repeatability() {
    const std::array<std::string, 10> names{
        "open", "close", "read", "write", "copy", "paste", "syscall",
        "start", "exit", "widget.event"
    };
    for (const auto& name : names) {
        const auto first = fnv1a64(name);
        const auto second = fnv1a64(name);
        assert(first != 0);
        assert(first == second);
    }
    assert(fnv1a64("open") != fnv1a64("close"));
}

void signature_message_properties() {
    auto pair = ed25519_generate_keypair();
    assert(pair);
    std::vector<std::byte> message(1024);
    for (std::size_t i = 0; i < message.size(); ++i)
        message[i] = static_cast<std::byte>((i * 37U) & 0xffU);
    auto signature = ed25519_sign(pair.value().private_key, message);
    assert(signature);
    assert(ed25519_verify(pair.value().public_key, signature.value(), message).value());
    for (std::size_t i = 0; i < message.size(); i += 17) {
        auto changed = message;
        changed[i] ^= std::byte{1};
        auto verified = ed25519_verify(pair.value().public_key, signature.value(), changed);
        assert(verified && !verified.value());
    }
    auto altered = signature.value();
    for (std::size_t i = 0; i < altered.size(); ++i) {
        altered[i] ^= std::byte{0x80};
        auto verified = ed25519_verify(pair.value().public_key, altered, message);
        assert(verified && !verified.value());
        altered[i] ^= std::byte{0x80};
    }
}

void manifest_roundtrip_properties() {
    Manifest original;
    for (unsigned i = 0; i < 200; ++i) {
        const auto key = "property_" + std::to_string(i);
        const auto value = std::string(i % 37, static_cast<char>('a' + (i % 26)));
        assert(original.set(key, value));
    }
    auto encoded = serialize_manifest(original, 1024 * 1024);
    assert(encoded);
    std::vector<std::byte> file(kHeaderSize, std::byte{0});
    file.insert(file.end(), encoded.value().begin(), encoded.value().end());
    Header header;
    header.manifest_offset = kHeaderSize;
    header.manifest_size = static_cast<std::uint32_t>(encoded.value().size());
    auto decoded = parse_manifest(file, header);
    assert(decoded && decoded.value().entries == original.entries);
    for (unsigned i = 0; i < 200; ++i) {
        const auto key = "property_" + std::to_string(i);
        assert(decoded.value().contains(key));
    }
}

void resource_payload_properties() {
    for (std::size_t length = 0; length < 256; ++length) {
        widget::ResourceBundle bundle;
        std::vector<std::byte> data(length);
        for (std::size_t i = 0; i < length; ++i)
            data[i] = static_cast<std::byte>((i + length) & 0xffU);
        assert(bundle.add("resource", data));
        auto serialized = bundle.serialize();
        assert(serialized);
        auto parsed = widget::ResourceBundle::parse(serialized.value());
        assert(parsed && parsed.value().find("resource")->size() == length);
        assert(std::equal(data.begin(), data.end(), parsed.value().find("resource")->begin()));
    }
}

void canvas_clipping_properties() {
    widget::Canvas canvas(32, 32, 1024);
    assert(canvas.clear({0, 0, 0, 255}));
    for (std::int32_t x = -64; x <= 64; x += 8) {
        for (std::int32_t y = -64; y <= 64; y += 8) {
            assert(canvas.fill({x, y, 16, 16}, {10, 20, 30, 255}));
            assert(canvas.outline({x, y, 16, 16}, {200, 100, 50, 255}));
        }
    }
    assert(canvas.pixels().size() == 32U * 32U * 4U);
    assert(!canvas.fill({0, 0, -5, 1}, {0, 0, 0, 0}));
    assert(!canvas.outline({0, 0, -1, 1}, {0, 0, 0, 0}));
}

void storage_update_properties() {
    widget::Storage storage(4096);
    std::size_t expected = 0;
    for (unsigned i = 0; i < 100; ++i) {
        const auto key = "k" + std::to_string(i % 13);
        const auto old = storage.get(key);
        if (old) expected -= key.size() + old->size();
        std::vector<std::byte> value(i % 23, static_cast<std::byte>(i));
        expected += key.size() + value.size();
        assert(storage.set(key, std::move(value)));
        assert(storage.used() == expected);
        assert(storage.used() <= storage.quota());
    }
    for (unsigned i = 0; i < 13; ++i) {
        const auto key = "k" + std::to_string(i);
        assert(storage.erase(key));
    }
    assert(storage.used() == 0);
}

} // namespace

int main() {
    byte_reader_properties();
    byte_reader_string_edges();
    checked_math_properties();
    crc_incremental_reference_cases();
    fnv_hash_repeatability();
    crypto_known_answers();
    signature_message_properties();
    manifest_roundtrip_properties();
    resource_payload_properties();
    canvas_clipping_properties();
    storage_update_properties();
    return 0;
}
