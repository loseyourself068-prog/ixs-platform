#pragma once

#include "ixs/result.hpp"

#include <cstddef>
#include <filesystem>
#include <span>
#include <vector>

namespace ixs {

struct FileLimits {
    std::uint64_t maximum_bytes{512ULL * 1024ULL * 1024ULL};
    bool allow_empty{false};
};

Result<std::vector<std::byte>> read_binary_file(
    const std::filesystem::path& path, FileLimits limits = {});

Result<void> write_binary_file(const std::filesystem::path& path,
                               std::span<const std::byte> bytes,
                               bool replace_existing = true);

} // namespace ixs
