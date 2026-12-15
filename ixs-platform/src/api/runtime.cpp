#include "ixs/runtime.hpp"
#include "ixs/security.hpp"

namespace ixs {
CompatibilityReport check_compatibility(const Header& image,const HostCapabilities& host) noexcept {
    CompatibilityReport r;
    r.architecture_match=image.architecture==host.architecture;
    r.abi_supported=image.abi>=host.minimum_abi&&image.abi<=host.maximum_abi;
    const bool pie=(image.flags&bits(ImageFlag::PIE))==0||host.supports_pie;
    const bool system=(image.flags&bits(ImageFlag::SYSTEM_APP))==0||host.supports_system_apps;
    r.flags_supported=pie&&system;
    r.compatible=r.architecture_match&&r.abi_supported&&r.flags_supported;
    return r;
}

Result<PreparedImage> prepare_image(std::span<const std::byte> file,
                                    const PrepareOptions& options) {
    auto parsed = parse_image(file);
    if (!parsed) return parsed.error();

    auto verification = verify_image(file, options.trusted_keys);
    if (!verification) return verification.error();

    auto policy = validate_image_policy(parsed.value(), &verification.value(), options.policy);
    if (!policy) return policy.error();

    auto compatibility = check_compatibility(parsed.value().header, options.host);
    if (!compatibility.compatible)
        return make_error(ErrorCode::UnsupportedOperation,
                          "Image is not compatible with the selected host capabilities");

    auto mapped = materialize_image(file, parsed.value(), options.mapping);
    if (!mapped) return mapped.error();

    PreparedImage result;
    result.image = std::move(parsed.value());
    result.verification = std::move(verification.value());
    result.compatibility = compatibility;
    result.mapped = std::move(mapped.value());
    return result;
}
}
