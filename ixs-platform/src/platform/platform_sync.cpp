#include "ixs/platform_sync.hpp"
#include <algorithm>
#include <limits>

namespace ixs::platform {
Result<void> validate_snapshot(const Snapshot& s) {
    const auto ff=static_cast<std::uint32_t>(s.form_factor);
    if(ff<1 || ff>8) return make_error(ErrorCode::InvalidArgument,"Unknown platform form factor");
    if(s.platform_id.empty() || s.platform_id.size()>127 || s.platform_id.find('\0')!=std::string::npos)
        return make_error(ErrorCode::InvalidArgument,"Platform identifier is invalid");
    if(s.displays.size()>32) return make_error(ErrorCode::PolicyDenied,"Display count exceeds platform limit");
    for(const auto& d:s.displays) {
        if(d.width_px==0 || d.height_px==0 || d.width_px>131072 || d.height_px>131072 ||
           d.refresh_millihz==0 || d.refresh_millihz>1000000 || d.scale_milli<250 || d.scale_milli>8000 || d.rotation%90!=0 || d.rotation>270)
            return make_error(ErrorCode::InvalidArgument,"Display capability record is invalid");
    }
    if(s.displays.size()>1 && !(s.capabilities & MultiDisplay))
        return make_error(ErrorCode::InvalidArgument,"Multiple displays require MultiDisplay capability");
    return {};
}
Compatibility validate_target(const Snapshot& s,const TargetPolicy& p) {
    Compatibility out{true,{}};
    auto valid=validate_snapshot(s);
    if(!valid){out.compatible=false;out.reasons.push_back(valid.error().message);return out;}
    const auto ff=static_cast<std::uint32_t>(s.form_factor);
    if(ff==0 || ff>64 || !(p.allowed_form_factors & (1ull<<(ff-1)))) {out.compatible=false;out.reasons.emplace_back("Form factor is not allowed by target policy");}
    if((s.capabilities & p.denied_capabilities)!=0) {out.compatible=false;out.reasons.emplace_back("Platform exposes a capability denied by target policy");}
    if(s.runtime_abi<p.minimum_abi || s.runtime_abi>p.maximum_abi) {out.compatible=false;out.reasons.emplace_back("Runtime ABI is outside the permitted range");}
    return out;
}
Adaptation recommend_adaptation(const Snapshot& s,std::uint32_t profile) noexcept {
    Adaptation a;
    std::uint32_t width=0,height=0;
    for(const auto& d:s.displays){width=std::max(width,d.width_px);height=std::max(height,d.height_px);}
    const auto short_edge=std::min(width,height);
    const auto long_edge=std::max(width,height);
    switch(s.form_factor){
      case FormFactor::Mobile: case FormFactor::Flip: case FormFactor::Wearable: a.layout=LayoutClass::Compact; break;
      case FormFactor::Tablet: case FormFactor::Foldable: a.layout=LayoutClass::Medium; break;
      default: a.layout=(long_edge>=1600?LayoutClass::Expanded:LayoutClass::Medium); break;
    }
    if(short_edge>=900 && a.layout==LayoutClass::Compact) a.layout=LayoutClass::Medium;
    const bool touch=(s.capabilities&Touch)!=0, keys=(s.capabilities&Keyboard)!=0, pointer=(s.capabilities&Pointer)!=0;
    a.input=touch?(keys||pointer?InputProfile::Hybrid:InputProfile::TouchOnly):InputProfile::KeyboardPointer;
    a.multi_window=(s.form_factor==FormFactor::Desktop || s.form_factor==FormFactor::Tablet || s.form_factor==FormFactor::Foldable || (s.capabilities&MultiDisplay));
    a.density_milli=profile==1?1250:1000;
    return a;
}
}
