#include "ixs/security.hpp"
#include "ixs/checked_math.hpp"

#include <algorithm>
#include <limits>

namespace ixs {
namespace {
void append_u32(std::vector<std::byte>& out,std::uint32_t value){
    for(unsigned i=0;i<4;++i)out.push_back(static_cast<std::byte>((value>>(i*8U))&0xffU));
}
std::uint32_t read_u32(std::span<const std::byte> bytes,std::size_t offset){
    std::uint32_t value=0;
    for(unsigned i=0;i<4;++i)value|=std::to_integer<std::uint32_t>(bytes[offset+i])<<(i*8U);
    return value;
}
}

Result<void> TrustedKeyStore::trust(std::span<const std::byte,32> public_key){
    const bool all_zero=std::all_of(public_key.begin(),public_key.end(),
                                    [](std::byte value){return value==std::byte{0};});
    if(all_zero)return make_error(ErrorCode::InvalidArgument,"An all-zero public key cannot be trusted");
    if(contains(public_key))return make_error(ErrorCode::InvalidArgument,"Public key is already trusted");
    if(keys_.size()>=100000)return make_error(ErrorCode::PolicyDenied,"Trusted-key count limit reached");
    std::array<std::byte,32> copy{};std::copy(public_key.begin(),public_key.end(),copy.begin());
    keys_.push_back(copy);return {};
}

bool TrustedKeyStore::revoke(std::span<const std::byte,32> public_key){
    auto it=std::find_if(keys_.begin(),keys_.end(),[&](const auto& key){
        return std::equal(key.begin(),key.end(),public_key.begin());
    });
    if(it==keys_.end())return false;
    keys_.erase(it);return true;
}

bool TrustedKeyStore::contains(std::span<const std::byte,32> public_key)const noexcept{
    return std::any_of(keys_.begin(),keys_.end(),[&](const auto& key){
        return std::equal(key.begin(),key.end(),public_key.begin());
    });
}
std::size_t TrustedKeyStore::size()const noexcept{return keys_.size();}
void TrustedKeyStore::clear()noexcept{keys_.clear();}
std::vector<std::array<std::byte,32>> TrustedKeyStore::keys()const{return keys_;}

Result<std::vector<std::byte>> TrustedKeyStore::serialize(std::size_t maximum_size)const{
    constexpr std::size_t header_size=12;
    constexpr std::size_t record_size=32;
    auto records=checked_mul(keys_.size(),record_size);
    if(!records)return records.error();
    auto total=checked_add(header_size,records.value());if(!total)return total.error();
    total=checked_add(total.value(),4);if(!total)return total.error();
    if(total.value()>maximum_size||total.value()>std::numeric_limits<std::size_t>::max())
        return make_error(ErrorCode::PolicyDenied,"Trusted-key store exceeds size limit");
    std::vector<std::byte> out;
    out.reserve(static_cast<std::size_t>(total.value()));
    out.insert(out.end(),{std::byte{'I'},std::byte{'X'},std::byte{'K'},std::byte{1}});
    append_u32(out,static_cast<std::uint32_t>(keys_.size()));
    append_u32(out,32);
    for(const auto& key:keys_)out.insert(out.end(),key.begin(),key.end());
    append_u32(out,crc32(out));
    return out;
}

Result<TrustedKeyStore> TrustedKeyStore::parse(std::span<const std::byte> bytes,
                                                std::size_t maximum_size){
    constexpr std::size_t header_size=12;
    constexpr std::size_t record_size=32;
    if(bytes.size()>maximum_size||bytes.size()<header_size+4)
        return make_error(ErrorCode::InvalidRange,"Trusted-key store size is invalid");
    if(bytes[0]!=std::byte{'I'}||bytes[1]!=std::byte{'X'}||
       bytes[2]!=std::byte{'K'}||bytes[3]!=std::byte{1})
        return make_error(ErrorCode::BadMagic,"Trusted-key store magic is invalid");
    const auto count=read_u32(bytes,4);
    const auto record_size_field=read_u32(bytes,8);
    if(record_size_field!=record_size||count>100000)
        return make_error(ErrorCode::InvalidHeader,"Trusted-key store header is invalid");
    auto payload=checked_mul(count,record_size);if(!payload)return payload.error();
    auto expected=checked_add(header_size,payload.value());if(!expected)return expected.error();
    expected=checked_add(expected.value(),4);if(!expected)return expected.error();
    if(expected.value()!=bytes.size())
        return make_error(ErrorCode::InvalidRange,"Trusted-key store length does not match record count");
    if(read_u32(bytes,bytes.size()-4)!=crc32(bytes.first(bytes.size()-4)))
        return make_error(ErrorCode::ChecksumMismatch,"Trusted-key store CRC32 mismatch");

    TrustedKeyStore store;
    store.keys_.reserve(count);
    for(std::uint32_t i=0;i<count;++i){
        std::array<std::byte,32> key{};
        const auto offset=header_size+static_cast<std::size_t>(i)*record_size;
        std::copy_n(bytes.begin()+static_cast<std::ptrdiff_t>(offset),record_size,key.begin());
        auto added=store.trust(key);if(!added)return added.error();
    }
    return store;
}

} // namespace ixs
