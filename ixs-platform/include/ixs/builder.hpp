#pragma once
#include "ixs/format.hpp"
#include <span>
#include <string>
#include <vector>

namespace ixs {
struct BuildSection {
    std::string name;
    std::uint32_t type{};
    std::uint32_t flags{bits(SectionFlag::Read)};
    std::uint64_t virtual_address{};
    std::uint64_t memory_size{};
    std::vector<std::byte> data;
};
struct BuildSpec {
    Architecture architecture{Architecture::X86_64};
    std::uint16_t abi{1};
    std::uint32_t flags{bits(ImageFlag::PIE)};
    std::uint64_t entry{};
    std::uint64_t image_base{};
    std::uint64_t build_id{};
    std::string manifest;
    std::vector<Import> imports;
    std::vector<BuildSection> sections;
};
Result<std::vector<std::byte>> build_image(const BuildSpec& spec);
}
