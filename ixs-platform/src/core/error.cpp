#include "ixs/error.hpp"
namespace ixs {
std::string_view error_code_name(ErrorCode c) noexcept {
    switch(c) {
    case ErrorCode::None: return "None";
    case ErrorCode::Io: return "Io";
    case ErrorCode::Truncated: return "Truncated";
    case ErrorCode::BadMagic: return "BadMagic";
    case ErrorCode::UnsupportedVersion: return "UnsupportedVersion";
    case ErrorCode::InvalidHeader: return "InvalidHeader";
    case ErrorCode::InvalidFlags: return "InvalidFlags";
    case ErrorCode::InvalidArchitecture: return "InvalidArchitecture";
    case ErrorCode::InvalidRange: return "InvalidRange";
    case ErrorCode::IntegerOverflow: return "IntegerOverflow";
    case ErrorCode::InvalidSection: return "InvalidSection";
    case ErrorCode::OverlappingSections: return "OverlappingSections";
    case ErrorCode::InvalidManifest: return "InvalidManifest";
    case ErrorCode::InvalidImport: return "InvalidImport";
    case ErrorCode::InvalidSignature: return "InvalidSignature";
    case ErrorCode::HashMismatch: return "HashMismatch";
    case ErrorCode::ChecksumMismatch: return "ChecksumMismatch";
    case ErrorCode::PolicyDenied: return "PolicyDenied";
    case ErrorCode::MissingImport: return "MissingImport";
    case ErrorCode::UnsupportedOperation: return "UnsupportedOperation";
    case ErrorCode::InvalidArgument: return "InvalidArgument";
    }
    return "Unknown";
}
}
