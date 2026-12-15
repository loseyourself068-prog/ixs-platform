#include "ixs/format.hpp"
#include "ixs/checked_math.hpp"
#include <algorithm>
#include <utility>
#include <vector>

namespace ixs {
namespace {
struct Range { std::uint64_t begin{},end{}; const char* label{}; };
Result<void> add_range(std::vector<Range>& ranges,std::uint64_t begin,std::uint64_t size,std::uint64_t total,const char* label){
    if(size==0)return {};
    auto end=checked_add(begin,size);if(!end)return end.error();
    if(!range_inside(begin,size,total))return make_error(ErrorCode::InvalidRange,std::string(label)+" lies outside the file",static_cast<std::size_t>(begin));
    ranges.push_back({begin,end.value(),label});return {};
}
}
Result<Image> parse_image(std::span<const std::byte> bytes) {
    auto h=parse_header(bytes); if(!h) return h.error();
    auto sections=parse_sections(bytes,h.value()); if(!sections) return sections.error();
    auto manifest=parse_manifest(bytes,h.value()); if(!manifest) return manifest.error();
    auto imports=parse_imports(bytes,h.value()); if(!imports) return imports.error();
    Image image; image.header=h.value(); image.sections=std::move(sections.value());
    image.manifest=std::move(manifest.value()); image.imports=std::move(imports.value());
    if((image.header.flags & bits(ImageFlag::SIGNED))!=0) {
        auto sig=parse_signature(bytes,image.header); if(!sig) return sig.error();
        image.signature=sig.value(); image.has_signature=true;
    }
    std::vector<Range> ranges{{0,kHeaderSize,"header"}};
    auto table_size=checked_mul(image.header.section_count,kSectionRecordSize);if(!table_size)return table_size.error();
    auto a=add_range(ranges,image.header.section_offset,table_size.value(),bytes.size(),"section table");if(!a)return a.error();
    a=add_range(ranges,image.header.manifest_offset,image.header.manifest_size,bytes.size(),"manifest");if(!a)return a.error();
    auto import_size=checked_mul(image.header.import_count,kImportRecordSize);if(!import_size)return import_size.error();
    a=add_range(ranges,image.header.import_offset,import_size.value(),bytes.size(),"import table");if(!a)return a.error();
    a=add_range(ranges,image.header.signature_offset,image.header.signature_size,bytes.size(),"signature");if(!a)return a.error();
    for(const auto& section:image.sections){
        auto vend=checked_add(section.virtual_address,section.memory_size);if(!vend)return vend.error();
        if((section.flags&bits(SectionFlag::ZeroFill))==0){a=add_range(ranges,section.file_offset,section.file_size,bytes.size(),"section payload");if(!a)return a.error();}
    }
    std::sort(ranges.begin(),ranges.end(),[](const Range& x,const Range& y){return x.begin<y.begin;});
    for(std::size_t i=1;i<ranges.size();++i)if(ranges[i-1].end>ranges[i].begin)return make_error(ErrorCode::InvalidRange,std::string(ranges[i-1].label)+" overlaps "+ranges[i].label,static_cast<std::size_t>(ranges[i].begin));
    bool entry_found=false;
    for(const auto& section:image.sections){if((section.flags&bits(SectionFlag::Execute))==0)continue;auto end=checked_add(section.virtual_address,section.memory_size);if(!end)return end.error();if(image.header.entry>=section.virtual_address&&image.header.entry<end.value())entry_found=true;}
    if(!entry_found)return make_error(ErrorCode::InvalidHeader,"Entry point is not inside an executable section");
    return image;
}
}
