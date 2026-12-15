#include "ixs/terminal.hpp"

namespace ixs {

std::string escape_terminal(std::string_view input) {
    constexpr char hex[] = "0123456789ABCDEF";
    std::string output;
    output.reserve(input.size());

    for (const char character : input) {
        const auto byte = static_cast<unsigned char>(character);
        if (byte >= 0x20U && byte <= 0x7EU && byte != static_cast<unsigned char>('\\')) {
            output.push_back(static_cast<char>(byte));
        } else if (byte == static_cast<unsigned char>('\\')) {
            output.append("\\\\");
        } else {
            output.append("\\x");
            output.push_back(hex[(byte >> 4U) & 0x0FU]);
            output.push_back(hex[byte & 0x0FU]);
        }
    }

    return output;
}

} // namespace ixs
