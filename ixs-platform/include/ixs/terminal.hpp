#pragma once

#include <string>
#include <string_view>

namespace ixs {

// Convert arbitrary byte strings into printable ASCII before writing them to a
// terminal. Control bytes, non-ASCII bytes, and backslashes are escaped so
// terminal control sequences (including ANSI/OSC and invalid UTF-8) stay inert.
std::string escape_terminal(std::string_view input);

} // namespace ixs
