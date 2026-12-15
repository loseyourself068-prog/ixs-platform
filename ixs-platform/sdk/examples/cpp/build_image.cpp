#include <ixs/builder.hpp>
#include <ixs/file_io.hpp>

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    const std::string output = argc > 1 ? argv[1] : "hello.ixs";

    ixs::BuildSpec spec;
    spec.architecture = ixs::Architecture::X86_64;
    spec.abi = 1;
    spec.flags = ixs::bits(ixs::ImageFlag::PIE);
    spec.entry = 0x1000;
    spec.manifest = "name=hello\nversion=1\n";

    ixs::BuildSection text;
    text.name = ".text";
    text.type = 1;
    text.flags = ixs::bits(ixs::SectionFlag::Read) |
                 ixs::bits(ixs::SectionFlag::Execute);
    text.virtual_address = 0x1000;
    text.memory_size = 1;
    text.data = {std::byte{0xC3}}; // x86-64 RET, illustrative payload only
    spec.sections.push_back(std::move(text));

    auto image = ixs::build_image(spec);
    if (!image) {
        std::cerr << "build_image failed: " << image.error().message << '\n';
        return 1;
    }
    auto written = ixs::write_binary_file(output, image.value());
    if (!written) {
        std::cerr << "write failed: " << written.error().message << '\n';
        return 1;
    }
    std::cout << "Created IXS container: " << output << '\n';
    return 0;
}
