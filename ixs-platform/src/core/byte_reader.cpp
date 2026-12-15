#include "ixs/byte_reader.hpp"
#include "ixs/checked_math.hpp"
#include <algorithm>

namespace ixs {
Result<std::span<const std::byte>> ByteReader::slice(std::uint64_t off,
                                                     std::uint64_t len) const {
    if (!range_inside(off, len, bytes_.size()))
        return make_error(ErrorCode::Truncated, "Requested byte range is outside input", static_cast<std::size_t>(off));
    return bytes_.subspan(static_cast<std::size_t>(off), static_cast<std::size_t>(len));
}
Result<std::uint8_t> ByteReader::u8(std::uint64_t off) const {
    auto s=slice(off,1); if(!s) return s.error();
    return std::to_integer<std::uint8_t>(s.value()[0]);
}
Result<std::uint16_t> ByteReader::u16(std::uint64_t off) const {
    auto s=slice(off,2); if(!s) return s.error();
    auto b=s.value(); return static_cast<std::uint16_t>(
        std::to_integer<std::uint16_t>(b[0]) |
        (std::to_integer<std::uint16_t>(b[1]) << 8));
}
Result<std::uint32_t> ByteReader::u32(std::uint64_t off) const {
    auto s=slice(off,4); if(!s) return s.error();
    std::uint32_t v=0; for(unsigned i=0;i<4;i++)
        v |= std::to_integer<std::uint32_t>(s.value()[i]) << (8U*i);
    return v;
}
Result<std::uint64_t> ByteReader::u64(std::uint64_t off) const {
    auto s=slice(off,8); if(!s) return s.error();
    std::uint64_t v=0; for(unsigned i=0;i<8;i++)
        v |= std::to_integer<std::uint64_t>(s.value()[i]) << (8U*i);
    return v;
}
Result<std::string> ByteReader::fixed_string(std::uint64_t off,
                                             std::size_t len) const {
    auto s=slice(off,len); if(!s) return s.error();
    std::string out; out.reserve(len);
    for(auto b:s.value()) {
        char c=static_cast<char>(std::to_integer<unsigned char>(b));
        if(c=='\0') break;
        out.push_back(c);
    }
    return out;
}
}
