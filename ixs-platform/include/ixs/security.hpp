#pragma once
#include "ixs/format.hpp"
#include <array>
#include <span>
#include <string>
#include <vector>

namespace ixs {
std::uint32_t crc32(std::span<const std::byte> data) noexcept;
Result<std::array<std::byte,64>> sha512(std::span<const std::byte> data);
struct Ed25519KeyPair {
    std::array<std::byte,32> public_key{};
    std::array<std::byte,32> private_key{};
};
Result<Ed25519KeyPair> ed25519_generate_keypair();
Result<std::array<std::byte,64>> ed25519_sign(
    std::span<const std::byte,32> private_key,
    std::span<const std::byte> message);
Result<bool> ed25519_verify(std::span<const std::byte,32> public_key,
                            std::span<const std::byte,64> signature,
                            std::span<const std::byte> message);
Result<std::vector<std::byte>> sign_image(
    std::span<const std::byte> unsigned_image,
    std::span<const std::byte,32> private_key,
    std::span<const std::byte,32> public_key);

class TrustedKeyStore {
public:
    Result<void> trust(std::span<const std::byte,32> public_key);
    bool revoke(std::span<const std::byte,32> public_key);
    bool contains(std::span<const std::byte,32> public_key) const noexcept;
    std::size_t size() const noexcept;
    void clear() noexcept;
    std::vector<std::array<std::byte,32>> keys() const;
    Result<std::vector<std::byte>> serialize(std::size_t maximum_size = 4U*1024U*1024U) const;
    static Result<TrustedKeyStore> parse(std::span<const std::byte> bytes,
                                         std::size_t maximum_size = 4U*1024U*1024U);
private:
    std::vector<std::array<std::byte,32>> keys_;
};

struct VerificationReport {
    bool structure_ok{false};
    bool header_crc_ok{false};
    bool section_ranges_ok{false};
    bool signature_present{false};
    bool signature_trusted{false};
    std::vector<std::string> notes;
};

Result<VerificationReport> verify_image(
    std::span<const std::byte> bytes,
    const std::vector<std::array<std::byte,32>>& trusted_keys = {});
}
