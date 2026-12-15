#include "ixs/format.hpp"
#include <algorithm>

namespace ixs {
Result<Header> parse_header(std::span<const std::byte> bytes) {
    if(bytes.size()<kHeaderSize)
        return make_error(ErrorCode::Truncated,"IXS header is shorter than 96 bytes");
    ByteReader r(bytes);
    auto magic=r.slice(0,4); if(!magic) return magic.error();
    if(!std::equal(kMagic.begin(),kMagic.end(),magic.value().begin()))
        return make_error(ErrorCode::BadMagic,"File does not begin with IXS v1 magic");
    Header h{};
#define IXS_READ16(field, off) do { auto v=r.u16(off); if(!v) return v.error(); h.field=v.value(); } while(false)
#define IXS_READ32(field, off) do { auto v=r.u32(off); if(!v) return v.error(); h.field=v.value(); } while(false)
#define IXS_READ64(field, off) do { auto v=r.u64(off); if(!v) return v.error(); h.field=v.value(); } while(false)
    IXS_READ16(header_size,4); IXS_READ16(version,6);
    IXS_READ32(flags,8);
    { auto v=r.u16(12); if(!v) return v.error(); h.architecture=static_cast<Architecture>(v.value()); }
    IXS_READ16(abi,14); IXS_READ64(entry,16); IXS_READ64(image_base,24);
    IXS_READ64(file_size,32); IXS_READ32(section_offset,40);
    IXS_READ32(section_count,44); IXS_READ32(manifest_offset,48);
    IXS_READ32(manifest_size,52); IXS_READ32(import_offset,56);
    IXS_READ32(import_count,60); IXS_READ32(signature_offset,64);
    IXS_READ32(signature_size,68); IXS_READ32(header_crc,72);
    IXS_READ64(build_id,80);
#undef IXS_READ16
#undef IXS_READ32
#undef IXS_READ64
    if(h.header_size!=kHeaderSize || h.version!=kFormatVersion)
        return make_error(ErrorCode::UnsupportedVersion,"Unsupported IXS header size or version");
    // Bytes 76..79 and 88..95 are reserved in v1 and must stay zero so that
    // future extensions cannot be silently misread by older implementations.
    for (std::uint64_t i=76;i<80;++i) {
        auto value=r.u8(i); if(!value) return value.error();
        if(value.value()!=0)return make_error(ErrorCode::InvalidHeader,"Non-zero reserved header byte",static_cast<std::size_t>(i));
    }
    for (std::uint64_t i=88;i<kHeaderSize;++i) {
        auto value=r.u8(i); if(!value) return value.error();
        if(value.value()!=0)return make_error(ErrorCode::InvalidHeader,"Non-zero reserved header byte",static_cast<std::size_t>(i));
    }
    if(h.file_size!=bytes.size())
        return make_error(ErrorCode::InvalidHeader,"Header file_size does not match actual file size");
    constexpr std::uint32_t known=bits(ImageFlag::PIE)|bits(ImageFlag::SIGNED)|bits(ImageFlag::SYSTEM_APP);
    if((h.flags & ~known)!=0)
        return make_error(ErrorCode::InvalidFlags,"Header contains unknown flag bits");
    if(h.architecture!=Architecture::X86_64 &&
       h.architecture!=Architecture::ARM64 &&
       h.architecture!=Architecture::RISCV64)
        return make_error(ErrorCode::InvalidArchitecture,"Unsupported architecture value");
    if(h.section_count==0 || h.section_count>4096 || h.import_count>65536)
        return make_error(ErrorCode::InvalidHeader,"Unreasonable or empty table count");
    if(h.section_offset<kHeaderSize)
        return make_error(ErrorCode::InvalidHeader,"Section table overlaps the fixed header",h.section_offset);
    if((h.flags & bits(ImageFlag::SIGNED))!=0) {
        if(h.signature_size!=kSignatureRecordSize)
            return make_error(ErrorCode::InvalidHeader,"SIGNED image must contain a 96-byte signature record");
        if(h.signature_offset<kHeaderSize)
            return make_error(ErrorCode::InvalidHeader,"Signature overlaps the fixed header",h.signature_offset);
    } else if(h.signature_size!=0 || h.signature_offset!=0) {
        return make_error(ErrorCode::InvalidHeader,"Unsigned image has signature fields");
    }
    if(h.manifest_size>1024*1024)
        return make_error(ErrorCode::InvalidHeader,"Manifest exceeds 1 MiB limit");
    return h;
}
}
