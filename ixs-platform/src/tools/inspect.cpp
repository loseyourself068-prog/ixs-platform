#include "ixs/inspect.hpp"
#include "ixs/terminal.hpp"
#include <sstream>
#include <iomanip>
namespace ixs {
std::string describe_image(const Image& image) {
    std::ostringstream out;
    out<<"IXS v"<<image.header.version<<"\n";
    out<<"Architecture: ";
    switch(image.header.architecture) {
    case Architecture::X86_64: out<<"x86_64"; break;
    case Architecture::ARM64: out<<"ARM64"; break;
    case Architecture::RISCV64: out<<"RISC-V64"; break;
    }
    out<<"\nEntry: 0x"<<std::hex<<image.header.entry<<std::dec<<"\n";
    out<<"Image base: 0x"<<std::hex<<image.header.image_base<<std::dec<<"\n";
    out<<"Flags:";
    if(image.header.flags&bits(ImageFlag::PIE)) out<<" PIE";
    if(image.header.flags&bits(ImageFlag::SIGNED)) out<<" SIGNED";
    if(image.header.flags&bits(ImageFlag::SYSTEM_APP)) out<<" SYSTEM_APP";
    out<<"\nSections: "<<image.sections.size()<<"\n";
    for(const auto& s:image.sections)
        out<<"  "<<escape_terminal(s.name)<<" file="<<s.file_size<<" memory="<<s.memory_size
           <<" vaddr=0x"<<std::hex<<s.virtual_address<<std::dec
           <<" flags=0x"<<std::hex<<s.flags<<std::dec<<"\n";
    out<<"Imports: "<<image.imports.size()<<"\n";
    out<<"Manifest entries: "<<image.manifest.entries.size()<<"\n";
    for (const auto& item : image.manifest.entries) {
        out << "  " << escape_terminal(item.first) << "="
            << escape_terminal(item.second) << "\n";
    }
    return out.str();
}
std::string describe_report(const VerificationReport& r) {
    std::ostringstream out;
    out<<"Structure: "<<(r.structure_ok?"OK":"FAIL")<<"\n";
    out<<"Header CRC32: "<<(r.header_crc_ok?"OK":"FAIL")<<"\n";
    out<<"Section ranges: "<<(r.section_ranges_ok?"OK":"FAIL")<<"\n";
    out<<"Signature present: "<<(r.signature_present?"yes":"no")<<"\n";
    out<<"Signature trusted: "<<(r.signature_trusted?"yes":"no")<<"\n";
    for(const auto& n:r.notes) out<<"Note: "<<escape_terminal(n)<<"\n";
    return out.str();
}
namespace {
std::string json_string(const std::string& value) {
    std::ostringstream out;out<<'"';
    for(char character:value){
        const auto c=static_cast<unsigned char>(character);
        switch(c){
        case '"':out<<"\\\"";break;
        case '\\':out<<"\\\\";break;
        case '\b':out<<"\\b";break;
        case '\f':out<<"\\f";break;
        case '\n':out<<"\\n";break;
        case '\r':out<<"\\r";break;
        case '\t':out<<"\\t";break;
        default:
            if(c<0x20 || c>=0x7f)out<<"\\u00"<<std::hex<<std::setw(2)<<std::setfill('0')<<static_cast<unsigned>(c)<<std::dec;
            else out<<static_cast<char>(c);
        }
    }
    out<<'"';return out.str();
}
const char* architecture_name(Architecture architecture){
    switch(architecture){case Architecture::X86_64:return "x86_64";case Architecture::ARM64:return "arm64";case Architecture::RISCV64:return "riscv64";}
    return "unknown";
}
}

std::string describe_image_json(const Image& image) {
    std::ostringstream out;
    out<<"{\"format\":\"IXS\",\"version\":"<<image.header.version
       <<",\"architecture\":"<<json_string(architecture_name(image.header.architecture))
       <<",\"entry\":"<<image.header.entry<<",\"image_base\":"<<image.header.image_base
       <<",\"file_size\":"<<image.header.file_size<<",\"flags\":"<<image.header.flags
       <<",\"signed\":"<<(image.has_signature?"true":"false")<<",\"sections\":[";
    for(std::size_t i=0;i<image.sections.size();++i){
        const auto& section=image.sections[i];if(i)out<<',';
        out<<"{\"name\":"<<json_string(section.name)<<",\"type\":"<<section.type
           <<",\"flags\":"<<section.flags<<",\"file_offset\":"<<section.file_offset
           <<",\"file_size\":"<<section.file_size<<",\"virtual_address\":"<<section.virtual_address
           <<",\"memory_size\":"<<section.memory_size<<'}';
    }
    out<<"],\"imports\":[";
    for(std::size_t i=0;i<image.imports.size();++i){const auto& item=image.imports[i];if(i)out<<',';
        out<<"{\"name_hash\":"<<item.name_hash<<",\"abi\":"<<item.abi
           <<",\"flags\":"<<item.flags<<",\"version\":"<<item.version<<'}';}
    out<<"],\"manifest\":{";
    for(std::size_t i=0;i<image.manifest.entries.size();++i){const auto& item=image.manifest.entries[i];if(i)out<<',';out<<json_string(item.first)<<':'<<json_string(item.second);}
    out<<"}}";return out.str();
}

std::string describe_report_json(const VerificationReport& report) {
    std::ostringstream out;
    out<<"{\"structure_ok\":"<<(report.structure_ok?"true":"false")
       <<",\"header_crc_ok\":"<<(report.header_crc_ok?"true":"false")
       <<",\"section_ranges_ok\":"<<(report.section_ranges_ok?"true":"false")
       <<",\"signature_present\":"<<(report.signature_present?"true":"false")
       <<",\"signature_trusted\":"<<(report.signature_trusted?"true":"false")
       <<",\"notes\":[";
    for(std::size_t i=0;i<report.notes.size();++i){if(i)out<<',';out<<json_string(report.notes[i]);}
    out<<"]}";return out.str();
}

}
