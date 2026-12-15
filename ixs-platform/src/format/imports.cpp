#include "ixs/format.hpp"
#include "ixs/checked_math.hpp"
#include <set>
#include <tuple>
namespace ixs {
Result<std::vector<Import>> parse_imports(std::span<const std::byte> bytes,const Header& h) {
    auto total=checked_mul(h.import_count,kImportRecordSize);
    if(!total) return total.error();
    if(h.import_count==0) return std::vector<Import>{};
    if(!range_inside(h.import_offset,total.value(),bytes.size()))
        return make_error(ErrorCode::InvalidRange,"Import table lies outside file",h.import_offset);
    ByteReader r(bytes); std::vector<Import> out; out.reserve(h.import_count);std::set<std::tuple<std::uint64_t,std::uint32_t,std::uint32_t>> seen;
    for(std::uint32_t i=0;i<h.import_count;i++) {
        auto p=static_cast<std::uint64_t>(h.import_offset)+static_cast<std::uint64_t>(i)*kImportRecordSize;
        Import x;
        auto a=r.u64(p); if(!a) return a.error(); x.name_hash=a.value();
        auto b=r.u32(p+8); if(!b) return b.error(); x.abi=b.value();
        auto c=r.u32(p+12); if(!c) return c.error(); x.flags=c.value();
        auto d=r.u32(p+16); if(!d) return d.error(); x.version=d.value();
        auto reserved=r.u32(p+20); if(!reserved) return reserved.error();
        constexpr std::uint32_t known=bits(ImportFlag::Required)|bits(ImportFlag::Optional)|bits(ImportFlag::Weak);
        if(x.name_hash==0 || reserved.value()!=0 || (x.flags&~known)!=0 || (x.flags==0 || (x.flags&(x.flags-1U))!=0))
            return make_error(ErrorCode::InvalidImport,"Invalid import record",static_cast<std::size_t>(p));
        if(!seen.emplace(x.name_hash,x.abi,x.version).second)return make_error(ErrorCode::InvalidImport,"Duplicate import record",static_cast<std::size_t>(p));
        out.push_back(x);
    }
    return out;
}
}
