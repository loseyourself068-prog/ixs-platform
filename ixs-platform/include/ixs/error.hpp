#pragma once
#include <string>
#include <string_view>

namespace ixs {
enum class ErrorCode {
    None, Io, Truncated, BadMagic, UnsupportedVersion, InvalidHeader,
    InvalidFlags, InvalidArchitecture, InvalidRange, IntegerOverflow,
    InvalidSection, OverlappingSections, InvalidManifest, InvalidImport,
    InvalidSignature, HashMismatch, ChecksumMismatch, PolicyDenied,
    MissingImport, UnsupportedOperation, InvalidArgument
};

struct Error {
    ErrorCode code{ErrorCode::None};
    std::string message;
    std::size_t offset{0};
    explicit operator bool() const noexcept { return code != ErrorCode::None; }
};

std::string_view error_code_name(ErrorCode code) noexcept;
}
