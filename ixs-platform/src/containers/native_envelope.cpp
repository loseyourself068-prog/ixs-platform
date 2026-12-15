#include "ixs/native_containers.hpp"
#include <array>
#include <limits>
namespace ixs::containers {
namespace {
std::uint16_t be16(std::span<const std::byte> b,std::size_t p){return static_cast<std::uint16_t>((std::to_integer<unsigned>(b[p])<<8U)|std::to_integer<unsigned>(b[p+1]));}
std::uint32_t be32(std::span<const std::byte> b,std::size_t p){std::uint32_t v=0;for(unsigned i=0;i<4;++i)v=(v<<8U)|std::to_integer<std::uint32_t>(b[p+i]);return v;}
std::uint64_t be64(std::span<const std::byte> b,std::size_t p){std::uint64_t v=0;for(unsigned i=0;i<8;++i)v=(v<<8U)|std::to_integer<std::uint64_t>(b[p+i]);return v;}
}
Result<Envelope> inspect_envelope(std::span<const std::byte> b,Kind expected,std::size_t max_manifest,std::uint32_t max_records,std::uint64_t max_payload){
 constexpr std::size_t header=32;
 if(b.size()<header)return make_error(ErrorCode::Truncated,"Container header is truncated");
 const std::array<std::byte,8> icz{std::byte{'I'},std::byte{'C'},std::byte{'Z'},std::byte{'P'},std::byte{'K'},std::byte{'G'},std::byte{'1'},std::byte{0}};
 const std::array<std::byte,8> iys{std::byte{'I'},std::byte{'Y'},std::byte{'S'},std::byte{'A'},std::byte{'P'},std::byte{'P'},std::byte{'1'},std::byte{0}};
 const auto& magic=expected==Kind::Icz?icz:iys;
 for(std::size_t i=0;i<8;++i)if(b[i]!=magic[i])return make_error(ErrorCode::BadMagic,"Container magic does not match expected kind",i);
 const auto version=be16(b,8),mode=be16(b,10);const auto count=be32(b,12);const auto mlen=be64(b,16),plen=be64(b,24);
 if(version!=1)return make_error(ErrorCode::UnsupportedVersion,"Unsupported container version",8);
 if(count>max_records)return make_error(ErrorCode::PolicyDenied,"Container record count exceeds configured limit",12);
 if(mlen>max_manifest||mlen>std::numeric_limits<std::size_t>::max())return make_error(ErrorCode::PolicyDenied,"Container manifest exceeds configured limit",16);
 if(plen>max_payload||plen>std::numeric_limits<std::size_t>::max())return make_error(ErrorCode::PolicyDenied,"Container payload exceeds configured limit",24);
 const auto m=static_cast<std::size_t>(mlen),p=static_cast<std::size_t>(plen);
 if(m>b.size()-header||p>b.size()-header-m||header+m+p!=b.size())return make_error(ErrorCode::InvalidRange,"Container lengths do not exactly match file size",16);
 if(expected==Kind::Icz&&mode!=1&&mode!=2)return make_error(ErrorCode::InvalidFlags,"Unknown ICZ storage mode",10);
 if(expected==Kind::Iys&&mode!=0)return make_error(ErrorCode::InvalidFlags,"Unknown IYS header flags",10);
 return Envelope{expected,version,mode,count,mlen,plen,b.subspan(header,m),b.subspan(header+m,p)};
}
}
