#include "ixs/inspect.hpp"
#include "ixs/file_io.hpp"
#include <iostream>
#include <string>

int main(int argc,char** argv) {
    if(argc!=2 && argc!=3) {
        std::cerr<<"usage: ixs-inspect <file.ixs> [--json]\n";
        return 2;
    }
    const bool json=argc==3 && std::string(argv[2])=="--json";
    if(argc==3&&!json) { std::cerr<<"unknown option\n"; return 2; }
    auto bytes=ixs::read_binary_file(argv[1]);
    if(!bytes) { std::cerr<<bytes.error().message<<"\n"; return 2; }
    auto image=ixs::parse_image(bytes.value());
    if(!image) {
        std::cerr<<ixs::error_code_name(image.error().code)<<": "
                 <<image.error().message<<"\n";
        return 1;
    }
    std::cout<<(json?ixs::describe_image_json(image.value()):
                      ixs::describe_image(image.value()));
    return 0;
}
