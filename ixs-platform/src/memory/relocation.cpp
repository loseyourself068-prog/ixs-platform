#include "ixs/relocation.hpp"
#include "ixs/byte_reader.hpp"
#include "ixs/checked_math.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <limits>

namespace ixs {
namespace {
constexpr std::uint16_t kKnownFlags = 0;

std::uint64_t width(RelocationKind kind) noexcept {
    switch (kind) {
    case RelocationKind::Absolute64:
    case RelocationKind::Relative64: return 8;
    case RelocationKind::Absolute32:
    case RelocationKind::Relative32: return 4;
    }
    return 0;
}

bool supported(RelocationKind kind, Architecture architecture) noexcept {
    switch (architecture) {
    case Architecture::X86_64:
    case Architecture::ARM64:
    case Architecture::RISCV64:
        return width(kind) != 0;
    }
    return false;
}

Result<std::uint64_t> add_signed(std::uint64_t base, std::int64_t addend) {
    if (addend >= 0) return checked_add(base, static_cast<std::uint64_t>(addend));
    const auto magnitude = static_cast<std::uint64_t>(-(addend + 1)) + 1;
    if (magnitude > base)
        return make_error(ErrorCode::IntegerOverflow, "Relocation underflows address space");
    return base - magnitude;
}

Result<std::int64_t> relative_displacement(std::int64_t addend, std::uint64_t place) {
    constexpr std::uint64_t negative_limit = std::uint64_t{1} << 63U;
    if (addend >= 0) {
        const auto positive = static_cast<std::uint64_t>(addend);
        if (positive >= place) {
            const auto delta = positive - place;
            if (delta > static_cast<std::uint64_t>(INT64_MAX))
                return make_error(ErrorCode::IntegerOverflow, "Positive relative displacement overflows");
            return static_cast<std::int64_t>(delta);
        }
        const auto delta = place - positive;
        if (delta > negative_limit)
            return make_error(ErrorCode::IntegerOverflow, "Negative relative displacement overflows");
        if (delta == negative_limit) return INT64_MIN;
        return -static_cast<std::int64_t>(delta);
    }
    const auto magnitude = static_cast<std::uint64_t>(-(addend + 1)) + 1;
    if (magnitude >= place) {
        const auto delta = magnitude - place;
        if (delta > negative_limit)
            return make_error(ErrorCode::IntegerOverflow, "Negative relative displacement overflows");
        if (delta == negative_limit) return INT64_MIN;
        return -static_cast<std::int64_t>(delta);
    }
    const auto delta = place - magnitude;
    if (delta > static_cast<std::uint64_t>(INT64_MAX))
        return make_error(ErrorCode::IntegerOverflow, "Positive relative displacement overflows");
    return static_cast<std::int64_t>(delta);
}

void write_le(std::span<std::byte> out, std::uint64_t value) {
    for (std::size_t i = 0; i < out.size(); ++i)
        out[i] = static_cast<std::byte>((value >> (i * 8U)) & 0xffU);
}

} // namespace

Result<std::vector<Relocation>> parse_relocations(
    std::span<const std::byte> bytes, std::uint64_t offset,
    std::uint32_t count, std::uint64_t image_size) {
    auto table_size = checked_mul(count, kRelocationRecordSize);
    if (!table_size) return table_size.error();
    if (!range_inside(offset, table_size.value(), bytes.size()))
        return make_error(ErrorCode::InvalidRange, "Relocation table is outside file", static_cast<std::size_t>(offset));

    ByteReader reader(bytes);
    std::vector<Relocation> out;
    out.reserve(count);
    std::uint64_t previous_end = 0;
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint64_t at = offset + static_cast<std::uint64_t>(i) * kRelocationRecordSize;
        auto target = reader.u64(at);
        auto raw_addend = reader.u64(at + 8);
        auto raw_kind = reader.u16(at + 16);
        auto flags = reader.u16(at + 18);
        auto reserved = reader.u32(at + 20);
        if (!target || !raw_addend || !raw_kind || !flags || !reserved)
            return make_error(ErrorCode::Truncated, "Truncated relocation record", static_cast<std::size_t>(at));
        const auto kind = static_cast<RelocationKind>(raw_kind.value());
        const auto bytes_written = width(kind);
        if (bytes_written == 0 || flags.value() != kKnownFlags || reserved.value() != 0)
            return make_error(ErrorCode::InvalidArgument, "Unknown relocation kind or non-zero reserved field", static_cast<std::size_t>(at));
        if (!range_inside(target.value(), bytes_written, image_size))
            return make_error(ErrorCode::InvalidRange, "Relocation target exceeds image", static_cast<std::size_t>(at));
        if (i != 0 && target.value() < previous_end)
            return make_error(ErrorCode::OverlappingSections, "Relocation targets overlap or are unsorted", static_cast<std::size_t>(at));
        previous_end = target.value() + bytes_written;
        out.push_back({target.value(), static_cast<std::int64_t>(raw_addend.value()), kind, flags.value()});
    }
    return out;
}

Result<std::vector<std::byte>> serialize_relocations(
    std::span<const Relocation> relocations) {
    auto total = checked_mul(relocations.size(), kRelocationRecordSize);
    if (!total || total.value() > std::numeric_limits<std::size_t>::max())
        return make_error(ErrorCode::IntegerOverflow, "Relocation table is too large");
    std::vector<std::byte> out(static_cast<std::size_t>(total.value()));
    std::uint64_t previous_end = 0;
    for (std::size_t i = 0; i < relocations.size(); ++i) {
        const auto& r = relocations[i];
        const auto n = width(r.kind);
        if (n == 0 || r.flags != kKnownFlags || (i && r.offset < previous_end))
            return make_error(ErrorCode::InvalidArgument, "Invalid or overlapping relocation");
        auto end = checked_add(r.offset, n);
        if (!end) return end.error();
        previous_end = end.value();
        const auto at = i * kRelocationRecordSize;
        write_le(std::span<std::byte>(out).subspan(at, 8), r.offset);
        write_le(std::span<std::byte>(out).subspan(at + 8, 8), static_cast<std::uint64_t>(r.addend));
        write_le(std::span<std::byte>(out).subspan(at + 16, 2), static_cast<std::uint16_t>(r.kind));
        write_le(std::span<std::byte>(out).subspan(at + 18, 2), r.flags);
        write_le(std::span<std::byte>(out).subspan(at + 20, 4), 0);
    }
    return out;
}

Result<void> apply_relocations(std::span<std::byte> image,
                               std::span<const Relocation> relocations,
                               std::uint64_t load_base,
                               std::uint64_t preferred_base,
                               Architecture architecture) {
    struct Patch { std::uint64_t offset; std::uint64_t value; std::uint64_t size; };
    std::vector<Patch> patches;
    patches.reserve(relocations.size());
    std::uint64_t previous_end = 0;

    for (std::size_t i = 0; i < relocations.size(); ++i) {
        const auto& r = relocations[i];
        const auto n = width(r.kind);
        if (!supported(r.kind, architecture) || n == 0 || r.flags != kKnownFlags)
            return make_error(ErrorCode::UnsupportedOperation, "Relocation is unsupported for architecture");
        if (!range_inside(r.offset, n, image.size()))
            return make_error(ErrorCode::InvalidRange, "Relocation target exceeds mapped image");
        if (i && r.offset < previous_end)
            return make_error(ErrorCode::OverlappingSections, "Relocation targets overlap");
        previous_end = r.offset + n;

        std::uint64_t value = 0;
        if (r.kind == RelocationKind::Relative64 || r.kind == RelocationKind::Relative32) {
            // In this compact ABI the addend carries S+A as an image-relative
            // value; subtract P (the relocation's image-relative place).
            auto displacement = relative_displacement(r.addend, r.offset);
            if (!displacement) return displacement.error();
            value = static_cast<std::uint64_t>(displacement.value());
        } else {
            auto preferred = add_signed(preferred_base, r.addend);
            if (!preferred) return preferred.error();
            if (load_base >= preferred_base) {
                auto adjusted = checked_add(preferred.value(), load_base - preferred_base);
                if (!adjusted) return adjusted.error();
                value = adjusted.value();
            } else {
                const auto delta = preferred_base - load_base;
                if (delta > preferred.value())
                    return make_error(ErrorCode::IntegerOverflow, "Absolute relocation underflows after rebasing");
                value = preferred.value() - delta;
            }
        }
        if (n == 4 && r.kind == RelocationKind::Relative32) {
            const auto signed_value = static_cast<std::int64_t>(value);
            if (signed_value < INT32_MIN || signed_value > INT32_MAX)
                return make_error(ErrorCode::IntegerOverflow, "Relative 32-bit displacement does not fit");
        } else if (n == 4 && value > std::numeric_limits<std::uint32_t>::max()) {
            return make_error(ErrorCode::IntegerOverflow, "32-bit relocation result does not fit");
        }
        patches.push_back({r.offset, value, n});
    }

    // Commit phase: no validation or arithmetic can fail after this point.
    for (const auto& patch : patches)
        write_le(image.subspan(static_cast<std::size_t>(patch.offset), static_cast<std::size_t>(patch.size)), patch.value);
    return {};
}

} // namespace ixs
