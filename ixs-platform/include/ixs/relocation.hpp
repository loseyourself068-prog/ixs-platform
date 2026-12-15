#pragma once

#include "ixs/format.hpp"
#include "ixs/result.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace ixs {

enum class RelocationKind : std::uint16_t {
    Absolute64 = 1,
    Relative64 = 2,
    Absolute32 = 3,
    Relative32 = 4
};

struct Relocation {
    std::uint64_t offset{};
    std::int64_t addend{};
    RelocationKind kind{RelocationKind::Absolute64};
    std::uint16_t flags{};
};

inline constexpr std::size_t kRelocationRecordSize = 24;

Result<std::vector<Relocation>> parse_relocations(
    std::span<const std::byte> bytes, std::uint64_t offset,
    std::uint32_t count, std::uint64_t image_size);

Result<std::vector<std::byte>> serialize_relocations(
    std::span<const Relocation> relocations);

// Applies relocations to a caller-owned image buffer. The buffer is modified
// only after every relocation has passed validation and every result fits.
Result<void> apply_relocations(std::span<std::byte> image,
                               std::span<const Relocation> relocations,
                               std::uint64_t load_base,
                               std::uint64_t preferred_base,
                               Architecture architecture);

} // namespace ixs
