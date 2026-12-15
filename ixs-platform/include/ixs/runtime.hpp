#pragma once
#include "ixs/format.hpp"
#include "ixs/policy.hpp"
#include "ixs/mapped_image.hpp"
#include "ixs/result.hpp"
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace ixs {
// Host compatibility is a preflight check only. It never executes foreign code.
struct HostCapabilities {
    Architecture architecture{Architecture::X86_64};
    std::uint16_t minimum_abi{1};
    std::uint16_t maximum_abi{1};
    bool supports_pie{true};
    bool supports_system_apps{false};
};
struct CompatibilityReport {
    bool compatible{false};
    bool architecture_match{false};
    bool abi_supported{false};
    bool flags_supported{false};
};
CompatibilityReport check_compatibility(const Header& image,
                                        const HostCapabilities& host) noexcept;

// A validated, materialized host-side load result. `mapped` is an ordinary
// bounded byte buffer, NOT executable memory and NOT an OS mapping.
struct PreparedImage {
    Image image;
    VerificationReport verification;
    CompatibilityReport compatibility;
    MappedImage mapped;
};

struct PrepareOptions {
    HostCapabilities host{};
    ImagePolicy policy{};
    MappingLimits mapping{};
    std::vector<std::array<std::byte, 32>> trusted_keys;
};

// Complete host preflight pipeline: parse -> cryptographic verification ->
// policy -> compatibility -> bounded materialization. No syscalls, process
// creation, dynamic linking, memory protection changes, or code execution.
Result<PreparedImage> prepare_image(std::span<const std::byte> file,
                                    const PrepareOptions& options = {});
}
