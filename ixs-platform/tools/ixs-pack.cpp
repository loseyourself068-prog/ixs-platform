#include "ixs/builder.hpp"
#include "ixs/file_io.hpp"
#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>

int main(int argc,char** argv){
    if(argc!=5){
        std::cerr<<"usage: ixs-pack <input.bin> <output.ixs> <x86_64|arm64|riscv64> <virtual-entry-hex>\n";
        return 2;
    }
    ixs::Architecture architecture;
    const std::string architecture_arg=argv[3];
    if(architecture_arg=="x86_64")architecture=ixs::Architecture::X86_64;
    else if(architecture_arg=="arm64")architecture=ixs::Architecture::ARM64;
    else if(architecture_arg=="riscv64")architecture=ixs::Architecture::RISCV64;
    else {std::cerr<<"unsupported architecture\n";return 2;}

    std::uint64_t entry{};
    try {
        std::size_t consumed=0;
        entry=std::stoull(argv[4],&consumed,16);
        if(consumed!=std::string(argv[4]).size())throw std::invalid_argument("trailing characters");
    } catch(...) {
        std::cerr<<"invalid entry address\n";
        return 2;
    }

    auto payload=ixs::read_binary_file(argv[1]);
    if(!payload){std::cerr<<payload.error().message<<"\n";return 2;}
    ixs::BuildSpec spec;
    spec.architecture=architecture;
    spec.entry=entry;
    spec.image_base=entry;
    spec.manifest="name=Packed application\nversion=1.0\n";
    ixs::BuildSection text;
    text.name=".text";
    text.type=1;
    text.flags=ixs::bits(ixs::SectionFlag::Read)|ixs::bits(ixs::SectionFlag::Execute);
    text.virtual_address=entry;
    text.memory_size=payload.value().size();
    text.data=std::move(payload.value());
    spec.sections.push_back(std::move(text));

    auto image=ixs::build_image(spec);
    if(!image){std::cerr<<image.error().message<<"\n";return 1;}
    auto written=ixs::write_binary_file(argv[2],image.value(),true);
    if(!written){std::cerr<<written.error().message<<"\n";return 1;}
    std::cout<<"Wrote "<<image.value().size()<<" bytes\n";
    return 0;
}
