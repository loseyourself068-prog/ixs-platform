#pragma once
#include "ixs/result.hpp"
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace ixs {
class ByteReader {
public:
    explicit ByteReader(std::span<const std::byte> bytes) : bytes_(bytes) {}
    std::size_t size() const noexcept { return bytes_.size(); }
    Result<std::span<const std::byte>> slice(std::uint64_t offset,
                                             std::uint64_t length) const;
    Result<std::uint8_t> u8(std::uint64_t offset) const;
    Result<std::uint16_t> u16(std::uint64_t offset) const;
    Result<std::uint32_t> u32(std::uint64_t offset) const;
    Result<std::uint64_t> u64(std::uint64_t offset) const;
    Result<std::string> fixed_string(std::uint64_t offset,
                                     std::size_t length) const;
private:
    std::span<const std::byte> bytes_;
};
}
