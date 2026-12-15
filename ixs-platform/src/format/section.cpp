#include "ixs/format.hpp"
#include "ixs/checked_math.hpp"
#include <algorithm>
#include <tuple>

namespace ixs {
Result<std::vector<Section>> parse_sections(std::span<const std::byte> bytes,
                                            const Header& h) {
    auto total=checked_mul(h.section_count,kSectionRecordSize);
    if(!total) return total.error();
    if(!range_inside(h.section_offset,total.value(),bytes.size()))
        return make_error(ErrorCode::InvalidRange,"Section table lies outside file",h.section_offset);
    ByteReader r(bytes); std::vector<Section> out; out.reserve(h.section_count);
    for(std::uint32_t i=0;i<h.section_count;i++) {
        const std::uint64_t p=static_cast<std::uint64_t>(h.section_offset)+
                              static_cast<std::uint64_t>(i)*kSectionRecordSize;
        Section s;
        auto name=r.fixed_string(p,8); if(!name) return name.error(); s.name=name.value();
        auto type=r.u32(p+8); if(!type) return type.error(); s.type=type.value();
        auto flags=r.u32(p+12); if(!flags) return flags.error(); s.flags=flags.value();
        auto fo=r.u64(p+16); if(!fo) return fo.error(); s.file_offset=fo.value();
        auto fs=r.u64(p+24); if(!fs) return fs.error(); s.file_size=fs.value();
        auto va=r.u64(p+32); if(!va) return va.error(); s.virtual_address=va.value();
        auto ms=r.u64(p+40); if(!ms) return ms.error(); s.memory_size=ms.value();
        constexpr std::uint32_t known=1|2|4|8|16;
        if(s.name.empty() || (s.flags&~known)!=0 || s.memory_size<s.file_size)
            return make_error(ErrorCode::InvalidSection,"Invalid section name, flags, or sizes",static_cast<std::size_t>(p));
        if((s.flags & bits(SectionFlag::ZeroFill))==0 &&
           !range_inside(s.file_offset,s.file_size,bytes.size()))
            return make_error(ErrorCode::InvalidRange,"Section payload outside file",static_cast<std::size_t>(p+16));
        if((s.flags & bits(SectionFlag::ZeroFill))!=0 && s.file_size!=0)
            return make_error(ErrorCode::InvalidSection,"Zero-fill section must have zero file size",static_cast<std::size_t>(p));
        if((s.flags & bits(SectionFlag::Write)) && (s.flags & bits(SectionFlag::Execute)))
            return make_error(ErrorCode::InvalidSection,"Writable-executable section is forbidden",static_cast<std::size_t>(p+12));
        if((s.flags & bits(SectionFlag::Immutable)) && (s.flags & bits(SectionFlag::Write)))
            return make_error(ErrorCode::InvalidSection,"Immutable sections cannot be writable",static_cast<std::size_t>(p+12));
        out.push_back(std::move(s));
    }
    auto sorted=out;
    std::sort(sorted.begin(),sorted.end(),[](const Section&a,const Section&b){
        return a.virtual_address<b.virtual_address;
    });
    for(std::size_t i=1;i<sorted.size();++i) {
        const auto prev_end=checked_add(sorted[i-1].virtual_address,sorted[i-1].memory_size);
        if(!prev_end) return prev_end.error();
        if(prev_end.value()>sorted[i].virtual_address)
            return make_error(ErrorCode::OverlappingSections,"Virtual section ranges overlap");
    }
    return out;
}
}
