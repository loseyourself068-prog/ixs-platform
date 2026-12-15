#pragma once

#include "ixs/format.hpp"
#include "ixs/result.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace ixs {

struct MappedSegment {
    std::string name;
    std::uint64_t image_offset{};
    std::uint64_t virtual_address{};
    std::uint64_t memory_size{};
    std::uint32_t permissions{};
};

struct MappedImage {
    Architecture architecture{};
    std::uint64_t preferred_base{};
    std::uint64_t entry{};
    std::uint64_t image_size{};
    std::vector<std::byte> bytes;
    std::vector<MappedSegment> segments;
};

struct MappingLimits {
    std::uint64_t maximum_image_size{512ULL * 1024ULL * 1024ULL};
    std::uint64_t page_size{4096};
    bool enforce_w_x{true};
};

// Produces a bounded byte-buffer image for validation/testing/tooling. It does
// not allocate OS pages, change process permissions, or execute the image.
Result<MappedImage> materialize_image(std::span<const std::byte> file,
                                      const Image& image,
                                      MappingLimits limits = {});

} // namespace ixs
