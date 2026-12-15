#include "ixs/file_io.hpp"
#include "ixs/security.hpp"
#include <algorithm>
#include <array>
#include <iostream>

int main(int argc,char** argv){
    if(argc!=5){
        std::cerr<<"usage: ixs-sign <input.ixs> <output.ixs> <private.key> <public.pub>\n";
        return 2;
    }
    auto image=ixs::read_binary_file(argv[1]);
    auto private_bytes=ixs::read_binary_file(argv[3],{32,false});
    auto public_bytes=ixs::read_binary_file(argv[4],{32,false});
    if(!image||!private_bytes||!public_bytes||private_bytes.value().size()!=32||public_bytes.value().size()!=32){
        std::cerr<<"input or key file invalid\n";
        return 2;
    }
    std::array<std::byte,32> private_key{},public_key{};
    std::copy(private_bytes.value().begin(),private_bytes.value().end(),private_key.begin());
    std::copy(public_bytes.value().begin(),public_bytes.value().end(),public_key.begin());
    auto signed_image=ixs::sign_image(image.value(),private_key,public_key);
    if(!signed_image){std::cerr<<signed_image.error().message<<"\n";return 1;}
    auto written=ixs::write_binary_file(argv[2],signed_image.value(),true);
    if(!written){std::cerr<<written.error().message<<"\n";return 1;}
    std::cout<<"Signed image written\n";
    return 0;
}
