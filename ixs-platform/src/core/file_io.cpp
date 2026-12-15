#include "ixs/file_io.hpp"

#include <fstream>
#include <limits>
#include <string>

namespace ixs {

Result<std::vector<std::byte>> read_binary_file(const std::filesystem::path& path,
                                                 FileLimits limits) {
    std::error_code ec;
    const auto size = std::filesystem::file_size(path, ec);
    if (ec)
        return make_error(ErrorCode::Io, "Cannot determine input file size: " + ec.message());
    if (size == 0 && !limits.allow_empty)
        return make_error(ErrorCode::Io, "Input file is empty");
    if (size > limits.maximum_bytes || size > std::numeric_limits<std::size_t>::max() ||
        size > static_cast<std::uint64_t>(std::numeric_limits<std::streamsize>::max()))
        return make_error(ErrorCode::PolicyDenied, "Input file exceeds configured size limit");

    std::ifstream input(path, std::ios::binary);
    if (!input)
        return make_error(ErrorCode::Io, "Cannot open input file");
    std::vector<std::byte> bytes(static_cast<std::size_t>(size));
    if (!bytes.empty()) {
        input.read(reinterpret_cast<char*>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
        if (!input || static_cast<std::uint64_t>(input.gcount()) != size)
            return make_error(ErrorCode::Io, "Input file changed or read was incomplete");
    }
    char extra{};
    if (input.read(&extra, 1))
        return make_error(ErrorCode::Io, "Input file grew while it was being read");
    return bytes;
}

Result<void> write_binary_file(const std::filesystem::path& path,
                               std::span<const std::byte> bytes,
                               bool replace_existing) {
    std::error_code ec;
    if (!replace_existing && std::filesystem::exists(path, ec))
        return make_error(ErrorCode::Io, "Output file already exists");
    if (ec)
        return make_error(ErrorCode::Io, "Cannot inspect output path: " + ec.message());

    const auto temporary = path.string() + ".ixs-tmp";
    {
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        if (!output)
            return make_error(ErrorCode::Io, "Cannot create temporary output file");
        if (!bytes.empty())
            output.write(reinterpret_cast<const char*>(bytes.data()),
                         static_cast<std::streamsize>(bytes.size()));
        output.flush();
        if (!output) {
            output.close();
            std::filesystem::remove(temporary, ec);
            return make_error(ErrorCode::Io, "Failed while writing output file");
        }
    }

    if (!replace_existing && std::filesystem::exists(path, ec)) {
        std::filesystem::remove(temporary, ec);
        return make_error(ErrorCode::Io, "Output file appeared before commit");
    }
    ec.clear();
    std::filesystem::rename(temporary, path, ec);
    if (ec) {
        // Some platforms do not replace an existing destination on rename.
        if (replace_existing) {
            std::error_code remove_error;
            std::filesystem::remove(path, remove_error);
            ec.clear();
            std::filesystem::rename(temporary, path, ec);
        }
    }
    if (ec) {
        std::error_code ignored;
        std::filesystem::remove(temporary, ignored);
        return make_error(ErrorCode::Io, "Cannot commit output file: " + ec.message());
    }
    return {};
}

} // namespace ixs
