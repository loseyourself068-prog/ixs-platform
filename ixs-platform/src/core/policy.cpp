#include "ixs/policy.hpp"
#include "ixs/checked_math.hpp"

#include <algorithm>

namespace ixs {

Result<void> validate_image_policy(const Image& image,
                                   const VerificationReport* verification,
                                   const ImagePolicy& policy) {
    const auto& header=image.header;
    if(header.file_size>policy.maximum_file_size)
        return make_error(ErrorCode::PolicyDenied,"Image exceeds maximum file size");
    if(image.sections.empty()||image.sections.size()>policy.maximum_sections)
        return make_error(ErrorCode::PolicyDenied,"Section count violates image policy");
    if(image.imports.size()>policy.maximum_imports)
        return make_error(ErrorCode::PolicyDenied,"Import count violates image policy");
    if(header.abi<policy.minimum_abi||header.abi>policy.maximum_abi)
        return make_error(ErrorCode::PolicyDenied,"Image ABI is outside allowed range");
    if(std::find(policy.allowed_architectures.begin(),policy.allowed_architectures.end(),
                 header.architecture)==policy.allowed_architectures.end())
        return make_error(ErrorCode::PolicyDenied,"Image architecture is not allowed");
    if(policy.require_pie&&(header.flags&bits(ImageFlag::PIE))==0)
        return make_error(ErrorCode::PolicyDenied,"Policy requires position-independent images");
    if(!policy.allow_system_apps&&(header.flags&bits(ImageFlag::SYSTEM_APP))!=0)
        return make_error(ErrorCode::PolicyDenied,"System applications are not permitted");
    if(policy.require_signature&&!image.has_signature)
        return make_error(ErrorCode::PolicyDenied,"Policy requires a signed image");
    if(policy.require_trusted_signature&&(!verification||!verification->signature_trusted))
        return make_error(ErrorCode::PolicyDenied,"Policy requires a trusted signature");
    if(policy.require_valid_header_crc&&(!verification||!verification->header_crc_ok))
        return make_error(ErrorCode::ChecksumMismatch,"A valid header CRC report is required");

    std::uint64_t total_memory=0;
    for(const auto& section:image.sections){
        if(!policy.allow_writable_sections&&
           (section.flags&bits(SectionFlag::Write))!=0)
            return make_error(ErrorCode::PolicyDenied,"Writable sections are not permitted");
        if(!policy.allow_executable_sections&&
           (section.flags&bits(SectionFlag::Execute))!=0)
            return make_error(ErrorCode::PolicyDenied,"Executable sections are not permitted");
        if((section.flags&bits(SectionFlag::Write))!=0&&
           (section.flags&bits(SectionFlag::Execute))!=0)
            return make_error(ErrorCode::PolicyDenied,"Writable executable section is forbidden");
        auto sum=checked_add(total_memory,section.memory_size);
        if(!sum)return sum.error();
        total_memory=sum.value();
        if(total_memory>policy.maximum_memory_size)
            return make_error(ErrorCode::PolicyDenied,"Image memory requirement exceeds policy");
    }
    return {};
}

} // namespace ixs
