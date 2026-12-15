#include "ixs/mapped_image.hpp"
#include "ixs/checked_math.hpp"

#include <algorithm>
#include <limits>
#include <string>

namespace ixs {
namespace {
struct VirtualRange { std::uint64_t begin; std::uint64_t end; };

bool is_power_of_two(std::uint64_t value) noexcept {
    return value != 0 && (value & (value - 1)) == 0;
}

Result<std::uint64_t> align_up(std::uint64_t value, std::uint64_t alignment) {
    if (!is_power_of_two(alignment))
        return make_error(ErrorCode::InvalidArgument, "Page size must be a power of two");
    const auto mask = alignment - 1;
    auto sum = checked_add(value, mask);
    if (!sum) return sum.error();
    return sum.value() & ~mask;
}

Result<void> validate_section(const Section& section,
                              std::span<const std::byte> file,
                              const MappingLimits& limits) {
    constexpr std::uint32_t known = bits(SectionFlag::Read) |
        bits(SectionFlag::Write) | bits(SectionFlag::Execute) |
        bits(SectionFlag::ZeroFill) | bits(SectionFlag::Immutable);
    if ((section.flags & ~known) != 0)
        return make_error(ErrorCode::InvalidFlags, "Section contains unknown permission bits");
    const bool zero_fill = (section.flags & bits(SectionFlag::ZeroFill)) != 0;
    if (zero_fill && section.file_size != 0)
        return make_error(ErrorCode::InvalidSection, "Zero-fill section must not carry file bytes");
    if (!zero_fill && section.file_size > section.memory_size)
        return make_error(ErrorCode::InvalidSection, "Section file size exceeds memory size");
    if (!zero_fill && !range_inside(section.file_offset, section.file_size, file.size()))
        return make_error(ErrorCode::InvalidRange, "Section payload is outside source file");
    if (limits.enforce_w_x &&
        (section.flags & bits(SectionFlag::Write)) != 0 &&
        (section.flags & bits(SectionFlag::Execute)) != 0)
        return make_error(ErrorCode::PolicyDenied, "Writable executable sections are denied");
    return {};
}
} // namespace

Result<MappedImage> materialize_image(std::span<const std::byte> file,
                                      const Image& image,
                                      MappingLimits limits) {
    if (!is_power_of_two(limits.page_size) || limits.page_size < 512 ||
        limits.page_size > 1024ULL * 1024ULL)
        return make_error(ErrorCode::InvalidArgument, "Unsupported page-size limit");
    if (image.sections.empty())
        return make_error(ErrorCode::InvalidSection, "Image has no sections to materialize");

    std::vector<VirtualRange> ranges;
    ranges.reserve(image.sections.size());
    std::uint64_t maximum_end = 0;
    bool entry_is_executable = false;

    for (const auto& section : image.sections) {
        auto valid = validate_section(section, file, limits);
        if (!valid) return valid.error();
        if (section.memory_size == 0) continue;
        if (section.virtual_address % limits.page_size != 0)
            return make_error(ErrorCode::InvalidSection, "Section virtual address is not page-aligned");
        auto end = checked_add(section.virtual_address, section.memory_size);
        if (!end) return end.error();
        auto rounded = align_up(end.value(), limits.page_size);
        if (!rounded) return rounded.error();
        maximum_end = std::max(maximum_end, rounded.value());
        ranges.push_back({section.virtual_address, end.value()});
        if ((section.flags & bits(SectionFlag::Execute)) != 0 &&
            image.header.entry >= section.virtual_address && image.header.entry < end.value())
            entry_is_executable = true;
    }

    if (!entry_is_executable)
        return make_error(ErrorCode::InvalidHeader, "Entry point is not in an executable section");
    if (maximum_end == 0 || maximum_end > limits.maximum_image_size ||
        maximum_end > std::numeric_limits<std::size_t>::max())
        return make_error(ErrorCode::PolicyDenied, "Materialized image exceeds configured size limit");

    std::sort(ranges.begin(), ranges.end(), [](const auto& a, const auto& b) {
        return a.begin < b.begin;
    });
    for (std::size_t i = 1; i < ranges.size(); ++i) {
        if (ranges[i - 1].end > ranges[i].begin)
            return make_error(ErrorCode::OverlappingSections, "Virtual section ranges overlap");
    }

    MappedImage mapped;
    mapped.architecture = image.header.architecture;
    mapped.preferred_base = image.header.image_base;
    mapped.entry = image.header.entry;
    mapped.image_size = maximum_end;
    mapped.bytes.resize(static_cast<std::size_t>(maximum_end), std::byte{0});
    mapped.segments.reserve(image.sections.size());

    for (const auto& section : image.sections) {
        if (section.memory_size == 0) continue;
        const auto destination = static_cast<std::size_t>(section.virtual_address);
        if ((section.flags & bits(SectionFlag::ZeroFill)) == 0 && section.file_size != 0) {
            const auto source = static_cast<std::size_t>(section.file_offset);
            const auto length = static_cast<std::size_t>(section.file_size);
            std::copy_n(file.begin() + static_cast<std::ptrdiff_t>(source),
                        static_cast<std::ptrdiff_t>(length),
                        mapped.bytes.begin() + static_cast<std::ptrdiff_t>(destination));
        }
        mapped.segments.push_back({section.name, section.virtual_address,
            section.virtual_address, section.memory_size, section.flags});
    }
    return mapped;
}

} // namespace ixs
