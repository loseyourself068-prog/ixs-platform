#include "ixs/imports.hpp"
namespace ixs {
std::uint64_t fnv1a64(std::string_view text) noexcept {
    std::uint64_t hash=14695981039346656037ULL;
    for(char character:text) { const auto c=static_cast<unsigned char>(character); hash^=c; hash*=1099511628211ULL; }
    return hash;
}
}
