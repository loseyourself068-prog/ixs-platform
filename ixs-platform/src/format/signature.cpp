#include "ixs/format.hpp"
#include "ixs/checked_math.hpp"
#include <algorithm>
namespace ixs {
Result<Signature> parse_signature(std::span<const std::byte> bytes,const Header& h) {
    if((h.flags & bits(ImageFlag::SIGNED))==0) return make_error(ErrorCode::InvalidSignature,"Image is not signed");
    if(!range_inside(h.signature_offset,h.signature_size,bytes.size()) ||
       h.signature_size!=kSignatureRecordSize)
        return make_error(ErrorCode::InvalidRange,"Signature record range is invalid",h.signature_offset);
    Signature s;
    auto record=bytes.subspan(h.signature_offset,h.signature_size);
    std::copy_n(record.begin(),32,s.key_id.begin());
    std::copy_n(record.begin()+32,64,s.bytes.begin());
    return s;
}
}
