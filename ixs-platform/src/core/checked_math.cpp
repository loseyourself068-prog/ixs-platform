#include "ixs/checked_math.hpp"
#include <limits>
namespace ixs {
Result<std::uint64_t> checked_add(std::uint64_t a,std::uint64_t b) {
    if(b>std::numeric_limits<std::uint64_t>::max()-a)
        return make_error(ErrorCode::IntegerOverflow,"64-bit addition overflow");
    return a+b;
}
Result<std::uint64_t> checked_mul(std::uint64_t a,std::uint64_t b) {
    if(a!=0 && b>std::numeric_limits<std::uint64_t>::max()/a)
        return make_error(ErrorCode::IntegerOverflow,"64-bit multiplication overflow");
    return a*b;
}
bool range_inside(std::uint64_t off,std::uint64_t len,std::uint64_t total) noexcept {
    return off<=total && len<=total-off;
}
}
