#include "ixs/file_io.hpp"
#include "ixs/inspect.hpp"
#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <vector>

int main(int argc,char** argv){
    if(argc<2||argc>5){
        std::cerr<<"usage: ixs-verify <file.ixs> [--json] [--key trusted.pub]\n";
        return 2;
    }
    bool json=false;
    std::string key_path;
    for(int i=2;i<argc;++i){
        const std::string option=argv[i];
        if(option=="--json"&&!json)json=true;
        else if(option=="--key"&&key_path.empty()&&i+1<argc)key_path=argv[++i];
        else {std::cerr<<"invalid option sequence\n";return 2;}
    }
    auto bytes=ixs::read_binary_file(argv[1]);
    if(!bytes){std::cerr<<bytes.error().message<<"\n";return 2;}
    std::vector<std::array<std::byte,32>> trusted;
    if(!key_path.empty()){
        auto key=ixs::read_binary_file(key_path,{32,false});
        if(!key||key.value().size()!=32){std::cerr<<"trusted public key must be exactly 32 bytes\n";return 2;}
        std::array<std::byte,32> value{};
        std::copy(key.value().begin(),key.value().end(),value.begin());
        trusted.push_back(value);
    }
    auto report=ixs::verify_image(bytes.value(),trusted);
    if(!report){std::cerr<<ixs::error_code_name(report.error().code)<<": "<<report.error().message<<"\n";return 1;}
    std::cout<<(json?ixs::describe_report_json(report.value()):ixs::describe_report(report.value()));
    if(report.value().signature_present&&!report.value().signature_trusted)return 1;
    return report.value().header_crc_ok?0:1;
}
