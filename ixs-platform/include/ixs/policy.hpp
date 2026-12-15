#pragma once

#include "ixs/security.hpp"

#include <cstdint>
#include <vector>

namespace ixs {

struct ImagePolicy {
    std::uint64_t maximum_file_size{512ULL * 1024ULL * 1024ULL};
    std::uint64_t maximum_memory_size{1024ULL * 1024ULL * 1024ULL};
    std::uint32_t maximum_sections{4096};
    std::uint32_t maximum_imports{65536};
    std::uint16_t minimum_abi{0};
    std::uint16_t maximum_abi{UINT16_MAX};
    std::vector<Architecture> allowed_architectures{
        Architecture::X86_64, Architecture::ARM64, Architecture::RISCV64};
    bool require_pie{false};
    bool require_signature{false};
    bool require_trusted_signature{false};
    bool allow_system_apps{false};
    bool allow_writable_sections{true};
    bool allow_executable_sections{true};
    bool require_valid_header_crc{true};
};

Result<void> validate_image_policy(const Image& image,
                                   const VerificationReport* verification,
                                   const ImagePolicy& policy);

} // namespace ixs
