#include "ixs/security.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>
static bool write_raw(const std::string& p,const std::byte* b,std::size_t n){std::ofstream o(p,std::ios::binary|std::ios::trunc);if(!o)return false;o.write(reinterpret_cast<const char*>(b),static_cast<std::streamsize>(n));return static_cast<bool>(o);}
int main(int argc,char** argv){if(argc!=3){std::cerr<<"usage: ixs-keygen <private.key> <public.pub>\n";return 2;}auto pair=ixs::ed25519_generate_keypair();if(!pair){std::cerr<<pair.error().message<<"\n";return 1;}if(!write_raw(argv[1],pair.value().private_key.data(),32)||!write_raw(argv[2],pair.value().public_key.data(),32)){std::cerr<<"cannot write key files\n";return 1;}
#ifndef _WIN32
    std::error_code ec;std::filesystem::permissions(argv[1],std::filesystem::perms::owner_read|std::filesystem::perms::owner_write,std::filesystem::perm_options::replace,ec);if(ec){std::cerr<<"warning: could not restrict private key permissions: "<<ec.message()<<"\n";return 1;}
#endif
    std::cout<<"Ed25519 key pair created\n";return 0;}
