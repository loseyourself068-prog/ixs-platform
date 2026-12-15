#include "ixs/format.hpp"
#include <string_view>
namespace ixs {
std::string_view architecture_name(Architecture a) noexcept {
    switch(a) {
    case Architecture::X86_64: return "x86_64";
    case Architecture::ARM64: return "ARM64";
    case Architecture::RISCV64: return "RISC-V64";
    }
    return "unknown";
}
}
