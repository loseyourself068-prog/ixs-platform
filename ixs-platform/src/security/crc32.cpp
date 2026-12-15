#include "ixs/security.hpp"
namespace ixs {
std::uint32_t crc32(std::span<const std::byte> data) noexcept {
    std::uint32_t crc=0xFFFFFFFFU;
    for(const auto byte:data) {
        crc ^= std::to_integer<std::uint8_t>(byte);
        for(unsigned bit=0;bit<8;bit++)
            crc=(crc>>1U) ^ (0xEDB88320U & (0U-(crc&1U)));
    }
    return ~crc;
}
}
