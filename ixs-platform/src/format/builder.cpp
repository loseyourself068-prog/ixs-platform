#include "ixs/builder.hpp"
#include "ixs/checked_math.hpp"
#include "ixs/security.hpp"
#include <algorithm>
#include <cstring>
#include <limits>

namespace ixs {
namespace {
void put16(std::vector<std::byte>& b,std::size_t p,std::uint16_t v){b[p]=std::byte(v&255U);b[p+1]=std::byte((v>>8U)&255U);}
void put32(std::vector<std::byte>& b,std::size_t p,std::uint32_t v){for(unsigned i=0;i<4;i++)b[p+i]=std::byte((v>>(i*8U))&255U);}
void put64(std::vector<std::byte>& b,std::size_t p,std::uint64_t v){for(unsigned i=0;i<8;i++)b[p+i]=std::byte((v>>(i*8U))&255U);}
Result<std::uint32_t> as_u32(std::size_t n){if(n>std::numeric_limits<std::uint32_t>::max())return make_error(ErrorCode::IntegerOverflow,"IXS offset exceeds 32-bit format limit");return static_cast<std::uint32_t>(n);}
}
Result<std::vector<std::byte>> build_image(const BuildSpec& spec){
    if(spec.sections.empty()||spec.sections.size()>4096)return make_error(ErrorCode::InvalidArgument,"Build requires 1..4096 sections");
    if(spec.imports.size()>65536)return make_error(ErrorCode::InvalidArgument,"Too many imports");
    for(const auto& imp:spec.imports){constexpr std::uint32_t known=bits(ImportFlag::Required)|bits(ImportFlag::Optional)|bits(ImportFlag::Weak);if(imp.name_hash==0||(imp.flags&~known)!=0||(imp.flags==0||(imp.flags&(imp.flags-1U))!=0))return make_error(ErrorCode::InvalidImport,"Invalid import record in build specification");}
    if(spec.manifest.size()>1024*1024)return make_error(ErrorCode::InvalidArgument,"Manifest exceeds 1 MiB");
    if(spec.flags&bits(ImageFlag::SIGNED))return make_error(ErrorCode::InvalidArgument,"Build unsigned images first; use sign_image afterwards");
    if(spec.architecture!=Architecture::X86_64&&spec.architecture!=Architecture::ARM64&&spec.architecture!=Architecture::RISCV64)return make_error(ErrorCode::InvalidArchitecture,"Unsupported target architecture");
    std::vector<Section> sections;sections.reserve(spec.sections.size());
    bool entry_ok=false;
    for(const auto& s:spec.sections){
        if(s.name.empty()||s.name.size()>8||s.memory_size<s.data.size())return make_error(ErrorCode::InvalidSection,"Section name must be 1..8 bytes and memory size must cover file data");
        constexpr std::uint32_t known=1|2|4|8|16;
        if((s.flags&~known)!=0||((s.flags&bits(SectionFlag::Write))&&(s.flags&bits(SectionFlag::Execute)))||((s.flags&bits(SectionFlag::Immutable))&&(s.flags&bits(SectionFlag::Write))))return make_error(ErrorCode::InvalidSection,"Invalid section flags, W^X violation, or writable immutable section");
        if((s.flags&bits(SectionFlag::ZeroFill))&&!s.data.empty())return make_error(ErrorCode::InvalidSection,"Zero-fill sections cannot contain file data");
        auto end=checked_add(s.virtual_address,s.memory_size);if(!end)return end.error();
        if((s.flags&bits(SectionFlag::Execute))&&spec.entry>=s.virtual_address&&spec.entry<end.value())entry_ok=true;
        Section x;x.name=s.name;x.type=s.type;x.flags=s.flags;x.virtual_address=s.virtual_address;x.memory_size=s.memory_size;x.file_size=s.data.size();sections.push_back(std::move(x));
    }
    if(!entry_ok)return make_error(ErrorCode::InvalidArgument,"Entry point must lie in an executable section");
    auto sorted=sections;std::sort(sorted.begin(),sorted.end(),[](const auto&a,const auto&b){return a.virtual_address<b.virtual_address;});
    for(std::size_t i=1;i<sorted.size();++i){auto e=checked_add(sorted[i-1].virtual_address,sorted[i-1].memory_size);if(!e)return e.error();if(e.value()>sorted[i].virtual_address)return make_error(ErrorCode::OverlappingSections,"Virtual sections overlap");}
    std::size_t cursor=kHeaderSize;
    auto sec_off=as_u32(cursor);if(!sec_off)return sec_off.error();
    auto table_bytes=checked_mul(sections.size(),kSectionRecordSize);if(!table_bytes)return table_bytes.error();
    auto next=checked_add(cursor,table_bytes.value());if(!next)return next.error();cursor=static_cast<std::size_t>(next.value());
    auto manifest_off=as_u32(cursor);if(!manifest_off)return manifest_off.error();
    next=checked_add(cursor,spec.manifest.size());if(!next)return next.error();cursor=static_cast<std::size_t>(next.value());
    auto imports_off=as_u32(cursor);if(!imports_off)return imports_off.error();
    auto imports_bytes=checked_mul(spec.imports.size(),kImportRecordSize);if(!imports_bytes)return imports_bytes.error();
    next=checked_add(cursor,imports_bytes.value());if(!next)return next.error();cursor=static_cast<std::size_t>(next.value());
    for(std::size_t i=0;i<sections.size();++i){if(sections[i].file_size==0)continue;auto off=as_u32(cursor);if(!off)return off.error();sections[i].file_offset=off.value();auto n=checked_add(cursor,sections[i].file_size);if(!n)return n.error();cursor=static_cast<std::size_t>(n.value());}
    auto total32=as_u32(cursor);if(!total32)return total32.error();
    std::vector<std::byte> out(cursor,std::byte{0});
    std::copy(kMagic.begin(),kMagic.end(),out.begin());
    put16(out,4,kHeaderSize);put16(out,6,kFormatVersion);put32(out,8,spec.flags);put16(out,12,static_cast<std::uint16_t>(spec.architecture));put16(out,14,spec.abi);
    put64(out,16,spec.entry);put64(out,24,spec.image_base);put64(out,32,cursor);put32(out,40,sec_off.value());put32(out,44,static_cast<std::uint32_t>(sections.size()));
    put32(out,48,manifest_off.value());put32(out,52,static_cast<std::uint32_t>(spec.manifest.size()));put32(out,56,imports_off.value());put32(out,60,static_cast<std::uint32_t>(spec.imports.size()));put32(out,64,0);put32(out,68,0);put32(out,72,0);put64(out,80,spec.build_id);
    for(std::size_t i=0;i<sections.size();++i){const auto p=kHeaderSize+i*kSectionRecordSize;const auto& s=sections[i];std::memcpy(out.data()+p,s.name.data(),s.name.size());put32(out,p+8,s.type);put32(out,p+12,s.flags);put64(out,p+16,s.file_offset);put64(out,p+24,s.file_size);put64(out,p+32,s.virtual_address);put64(out,p+40,s.memory_size);}
    if(!spec.manifest.empty())std::memcpy(out.data()+manifest_off.value(),spec.manifest.data(),spec.manifest.size());
    for(std::size_t i=0;i<spec.imports.size();++i){const auto p=imports_off.value()+i*kImportRecordSize;const auto& x=spec.imports[i];put64(out,p,x.name_hash);put32(out,p+8,x.abi);put32(out,p+12,x.flags);put32(out,p+16,x.version);}
    for(std::size_t i=0;i<sections.size();++i)if(sections[i].file_size)std::copy(spec.sections[i].data.begin(),spec.sections[i].data.end(),out.begin()+static_cast<std::ptrdiff_t>(sections[i].file_offset));
    auto header=std::span<const std::byte>(out.data(),kHeaderSize);put32(out,72,crc32(header));
    auto parsed=parse_image(out);if(!parsed)return parsed.error();
    return out;
}
}
