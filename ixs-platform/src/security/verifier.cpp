#include "ixs/security.hpp"
#include <algorithm>

namespace ixs {
Result<VerificationReport> verify_image(
    std::span<const std::byte> bytes,
    const std::vector<std::array<std::byte,32>>& trusted_keys) {
    auto parsed=parse_image(bytes); if(!parsed) return parsed.error();
    VerificationReport report; report.structure_ok=true;
    std::vector<std::byte> header(bytes.begin(),bytes.begin()+kHeaderSize);
    for(std::size_t i=72;i<76;i++) header[i]=std::byte{0};
    report.header_crc_ok=(crc32(header)==parsed.value().header.header_crc);
    if(!report.header_crc_ok)
        report.notes.emplace_back("Header CRC32 does not match");
    report.section_ranges_ok=true;
    report.signature_present=parsed.value().has_signature;
    if(report.signature_present) {
        for(const auto& key:trusted_keys) {
            auto key_digest=sha512(key); if(!key_digest) return key_digest.error();
            if(!std::equal(parsed.value().signature.key_id.begin(),parsed.value().signature.key_id.end(),key_digest.value().begin())) continue;
            auto signed_bytes=std::vector<std::byte>(bytes.begin(),bytes.end());
            auto off=parsed.value().header.signature_offset;
            std::fill(signed_bytes.begin()+off+32,signed_bytes.begin()+off+96,std::byte{0});
            auto verified=ed25519_verify(key,parsed.value().signature.bytes,signed_bytes);
            if(!verified) return verified.error();
            if(verified.value()) { report.signature_trusted=true; break; }
        }
        if(!report.signature_trusted)
            report.notes.emplace_back("No supplied trusted key validated the signature");
    } else {
        report.notes.emplace_back("Image is unsigned");
    }
    if(!report.header_crc_ok)
        return make_error(ErrorCode::ChecksumMismatch,"Header CRC32 verification failed");
    return report;
}
}
