#pragma once
#include "ixs/result.hpp"
#include <cstdint>

namespace ixs {
Result<std::uint64_t> checked_add(std::uint64_t a, std::uint64_t b);
Result<std::uint64_t> checked_mul(std::uint64_t a, std::uint64_t b);
bool range_inside(std::uint64_t offset, std::uint64_t length,
                  std::uint64_t total) noexcept;
}
