#include "ixs/security.hpp"
#include "ixs/checked_math.hpp"
#include <algorithm>
#include <memory>
#include <openssl/evp.h>

namespace ixs {
namespace {
using PKey=std::unique_ptr<EVP_PKEY,decltype(&EVP_PKEY_free)>;
using Ctx=std::unique_ptr<EVP_MD_CTX,decltype(&EVP_MD_CTX_free)>;
void put32(std::vector<std::byte>& b,std::size_t p,std::uint32_t v){for(unsigned i=0;i<4;i++)b[p+i]=std::byte((v>>(i*8U))&255U);}
void put64(std::vector<std::byte>& b,std::size_t p,std::uint64_t v){for(unsigned i=0;i<8;i++)b[p+i]=std::byte((v>>(i*8U))&255U);}
}
Result<Ed25519KeyPair> ed25519_generate_keypair(){
    using KeyCtx=std::unique_ptr<EVP_PKEY_CTX,decltype(&EVP_PKEY_CTX_free)>;
    KeyCtx ctx(EVP_PKEY_CTX_new_id(EVP_PKEY_ED25519,nullptr),EVP_PKEY_CTX_free);
    if(!ctx||EVP_PKEY_keygen_init(ctx.get())!=1)return make_error(ErrorCode::InvalidSignature,"Ed25519 key generation initialization failed");
    EVP_PKEY* raw=nullptr;if(EVP_PKEY_keygen(ctx.get(),&raw)!=1||!raw)return make_error(ErrorCode::InvalidSignature,"Ed25519 key generation failed");
    PKey key(raw,EVP_PKEY_free);Ed25519KeyPair out;std::size_t pub=out.public_key.size(),priv=out.private_key.size();
    if(EVP_PKEY_get_raw_public_key(key.get(),reinterpret_cast<unsigned char*>(out.public_key.data()),&pub)!=1||pub!=out.public_key.size()||EVP_PKEY_get_raw_private_key(key.get(),reinterpret_cast<unsigned char*>(out.private_key.data()),&priv)!=1||priv!=out.private_key.size())return make_error(ErrorCode::InvalidSignature,"Could not export Ed25519 key material");
    return out;
}
Result<std::array<std::byte,64>> ed25519_sign(std::span<const std::byte,32> private_key,std::span<const std::byte> message){
    PKey key(EVP_PKEY_new_raw_private_key(EVP_PKEY_ED25519,nullptr,reinterpret_cast<const unsigned char*>(private_key.data()),private_key.size()),EVP_PKEY_free);
    if(!key)return make_error(ErrorCode::InvalidSignature,"Could not construct Ed25519 private key");
    Ctx ctx(EVP_MD_CTX_new(),EVP_MD_CTX_free);if(!ctx||EVP_DigestSignInit(ctx.get(),nullptr,nullptr,nullptr,key.get())!=1)return make_error(ErrorCode::InvalidSignature,"Ed25519 signer initialization failed");
    std::array<std::byte,64> signature{};std::size_t length=signature.size();
    if(EVP_DigestSign(ctx.get(),reinterpret_cast<unsigned char*>(signature.data()),&length,reinterpret_cast<const unsigned char*>(message.data()),message.size())!=1||length!=signature.size())return make_error(ErrorCode::InvalidSignature,"Ed25519 signing failed");
    return signature;
}
Result<bool> ed25519_verify(std::span<const std::byte,32> key,std::span<const std::byte,64> signature,std::span<const std::byte> message){
    PKey pkey(EVP_PKEY_new_raw_public_key(EVP_PKEY_ED25519,nullptr,reinterpret_cast<const unsigned char*>(key.data()),key.size()),EVP_PKEY_free);
    if(!pkey)return make_error(ErrorCode::InvalidSignature,"Could not construct Ed25519 public key");
    Ctx ctx(EVP_MD_CTX_new(),EVP_MD_CTX_free);if(!ctx||EVP_DigestVerifyInit(ctx.get(),nullptr,nullptr,nullptr,pkey.get())!=1)return make_error(ErrorCode::InvalidSignature,"Ed25519 verifier initialization failed");
    const int rc=EVP_DigestVerify(ctx.get(),reinterpret_cast<const unsigned char*>(signature.data()),signature.size(),reinterpret_cast<const unsigned char*>(message.data()),message.size());
    if(rc<0)return make_error(ErrorCode::InvalidSignature,"Ed25519 verification operation failed");
    return rc==1;
}
Result<std::vector<std::byte>> sign_image(std::span<const std::byte> input,std::span<const std::byte,32> private_key,std::span<const std::byte,32> public_key){
    auto parsed=parse_image(input);if(!parsed)return parsed.error();
    auto integrity=verify_image(input);if(!integrity)return integrity.error();
    if(!integrity.value().header_crc_ok)return make_error(ErrorCode::ChecksumMismatch,"Refusing to sign an image with an invalid header checksum");
    if(parsed.value().has_signature)return make_error(ErrorCode::InvalidArgument,"Image is already signed");
    PKey private_pkey(EVP_PKEY_new_raw_private_key(EVP_PKEY_ED25519,nullptr,reinterpret_cast<const unsigned char*>(private_key.data()),private_key.size()),EVP_PKEY_free);
    if(!private_pkey)return make_error(ErrorCode::InvalidSignature,"Invalid Ed25519 private key");
    std::array<std::byte,32> derived_public{};std::size_t derived_length=derived_public.size();
    if(EVP_PKEY_get_raw_public_key(private_pkey.get(),reinterpret_cast<unsigned char*>(derived_public.data()),&derived_length)!=1||derived_length!=derived_public.size()||!std::equal(derived_public.begin(),derived_public.end(),public_key.begin()))return make_error(ErrorCode::InvalidSignature,"Private and public Ed25519 keys do not form a pair");
    if(input.size()>UINT32_MAX-kSignatureRecordSize)return make_error(ErrorCode::IntegerOverflow,"Image too large to append signature");
    std::vector<std::byte> out(input.begin(),input.end());const auto sig_off=out.size();out.resize(sig_off+kSignatureRecordSize,std::byte{0});
    const auto flags=parsed.value().header.flags|bits(ImageFlag::SIGNED);put32(out,8,flags);put64(out,32,out.size());put32(out,64,static_cast<std::uint32_t>(sig_off));put32(out,68,kSignatureRecordSize);put32(out,72,0);
    auto crc=crc32(std::span<const std::byte>(out.data(),kHeaderSize));put32(out,72,crc);
    auto digest=sha512(public_key);if(!digest)return digest.error();std::copy_n(digest.value().begin(),32,out.begin()+static_cast<std::ptrdiff_t>(sig_off));
    auto signature=ed25519_sign(private_key,out);if(!signature)return signature.error();
    std::copy(signature.value().begin(),signature.value().end(),out.begin()+static_cast<std::ptrdiff_t>(sig_off+32));
    return out;
}
}
