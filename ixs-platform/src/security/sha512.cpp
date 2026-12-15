#include "ixs/security.hpp"
#include <openssl/evp.h>
#include <memory>
namespace ixs {
Result<std::array<std::byte,64>> sha512(std::span<const std::byte> data) {
    std::array<std::byte,64> out{};
    using Ctx=std::unique_ptr<EVP_MD_CTX,decltype(&EVP_MD_CTX_free)>;
    Ctx ctx(EVP_MD_CTX_new(),EVP_MD_CTX_free);
    if(!ctx) return make_error(ErrorCode::UnsupportedOperation,"OpenSSL could not allocate digest context");
    if(EVP_DigestInit_ex(ctx.get(),EVP_sha512(),nullptr)!=1 ||
       EVP_DigestUpdate(ctx.get(),data.data(),data.size())!=1)
        return make_error(ErrorCode::UnsupportedOperation,"SHA-512 initialization/update failed");
    unsigned int length=0;
    if(EVP_DigestFinal_ex(ctx.get(),reinterpret_cast<unsigned char*>(out.data()),&length)!=1 || length!=64)
        return make_error(ErrorCode::UnsupportedOperation,"SHA-512 finalization failed");
    return out;
}
}
