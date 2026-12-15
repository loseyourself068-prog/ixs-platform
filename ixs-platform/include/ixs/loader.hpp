#pragma once
#include "ixs/format.hpp"
#include <vector>

namespace ixs {
struct SegmentPlan {
    std::string name;
    std::uint64_t file_offset{};
    std::uint64_t file_size{};
    std::uint64_t virtual_address{};
    std::uint64_t memory_size{};
    std::uint32_t permissions{};
};

struct LoadPlan {
    Architecture architecture{};
    std::uint64_t entry{};
    std::uint64_t image_base{};
    bool position_independent{false};
    bool system_application{false};
    std::vector<SegmentPlan> segments;
};

Result<LoadPlan> create_load_plan(const Image& image);
}
