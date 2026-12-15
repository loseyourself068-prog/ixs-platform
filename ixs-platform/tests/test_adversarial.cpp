#include "ixs/builder.hpp"
#include "ixs/file_io.hpp"
#include "ixs/imports.hpp"
#include "ixs/mapped_image.hpp"
#include "ixs/relocation.hpp"
#include "ixs/security.hpp"
#include "ixs/widget_runtime.hpp"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <limits>
#include <string>
#include <vector>

using namespace ixs;

namespace {
BuildSpec make_spec(std::uint64_t address = 0x1000) {
    BuildSpec spec;
    spec.architecture = Architecture::X86_64;
    spec.entry = address;
    spec.image_base = address;
    spec.build_id = 0x12345678;
    spec.manifest = "name=Adversarial\nversion=1\n";
    BuildSection text;
    text.name = ".text";
    text.type = 1;
    text.flags = bits(SectionFlag::Read) | bits(SectionFlag::Execute);
    text.virtual_address = address;
    text.memory_size = 16;
    text.data.resize(16, std::byte{0x90});
    spec.sections.push_back(text);
    return spec;
}

std::vector<std::byte> make_image() {
    auto built = build_image(make_spec());
    assert(built);
    return built.value();
}

void test_header_mutation_matrix() {
    const auto valid = make_image();
    for (std::size_t offset = 0; offset < kHeaderSize; ++offset) {
        auto mutated = valid;
        mutated[offset] ^= std::byte{0x80};
        // Parsing malformed input must return a Result rather than throw.
        auto parsed = parse_image(mutated);
        (void)parsed;
    }
    for (std::size_t cut = 0; cut < kHeaderSize; ++cut) {
        auto parsed = parse_image(std::span<const std::byte>(valid).first(cut));
        assert(!parsed);
    }
}

void test_section_table_mutations() {
    const auto valid = make_image();
    auto parsed = parse_image(valid);
    assert(parsed && parsed.value().sections.size() == 1);
    const std::size_t table = parsed.value().header.section_offset;
    for (std::size_t byte = 0; byte < kSectionRecordSize; ++byte) {
        auto mutated = valid;
        mutated[table + byte] ^= std::byte{0x40};
        auto result = parse_image(mutated);
        (void)result;
    }
    auto bad_name = valid;
    bad_name[table] = std::byte{0};
    assert(!parse_image(bad_name));
    auto bad_flags = valid;
    bad_flags[table + 12] = std::byte{0xff};
    bad_flags[table + 13] = std::byte{0xff};
    bad_flags[table + 14] = std::byte{0xff};
    bad_flags[table + 15] = std::byte{0xff};
    assert(!parse_image(bad_flags));
}

void test_builder_roundtrips() {
    for (std::size_t count = 1; count <= 24; ++count) {
        auto spec = make_spec();
        spec.sections.clear();
        spec.entry = 0x1000;
        for (std::size_t i = 0; i < count; ++i) {
            BuildSection section;
            section.name = "s" + std::to_string(i);
            section.type = static_cast<std::uint32_t>(i + 1);
            section.flags = bits(SectionFlag::Read);
            if (i == 0) section.flags |= bits(SectionFlag::Execute);
            section.virtual_address = 0x1000 + i * 0x1000;
            section.memory_size = 64 + i;
            section.data.resize(64 + i, static_cast<std::byte>(i));
            spec.sections.push_back(std::move(section));
        }
        auto built = build_image(spec);
        assert(built);
        auto parsed = parse_image(built.value());
        assert(parsed && parsed.value().sections.size() == count);
        assert(parsed.value().header.entry == 0x1000);
    }
}

void test_manifest_boundaries() {
    Manifest manifest;
    for (unsigned i = 0; i < 128; ++i)
        assert(manifest.set("key" + std::to_string(i), "value" + std::to_string(i)));
    auto serialized = serialize_manifest(manifest, 65536);
    assert(serialized);
    Header header;
    header.manifest_offset = kHeaderSize;
    header.manifest_size = static_cast<std::uint32_t>(serialized.value().size());
    std::vector<std::byte> file(kHeaderSize, std::byte{0});
    file.insert(file.end(), serialized.value().begin(), serialized.value().end());
    auto reparsed = parse_manifest(file, header);
    assert(reparsed && reparsed.value().entries.size() == 128);
    assert(reparsed.value().get("key127") == "value127");
    assert(!serialize_manifest(manifest, 32));

    const std::array<std::string, 11> invalid{
        "=empty\n", "key\n", "a=b\na=c\n", "a=1\r\nb=2\n",
        "a=" + std::string(4097, 'x'),
        std::string(257, 'k') + "=v\n",
        std::string("x\0y=z\n", 7), "key value\n",
        std::string("name=\xC0\xAF\n", 8),
        std::string("name=\xED\xA0\x80\n", 9),
        std::string("name=\xF4\x90\x80\x80\n", 10)
    };
    for (const auto& source : invalid) {
        std::vector<std::byte> bytes;
        for (unsigned char c : source) bytes.push_back(static_cast<std::byte>(c));
        Header h;
        h.manifest_offset = 0;
        h.manifest_size = static_cast<std::uint32_t>(bytes.size());
        auto result = parse_manifest(bytes, h);
        assert(!result);
    }
}

void test_import_modes_and_versions() {
    SymbolResolver resolver;
    assert(resolver.add({"alpha", 0x1000, 1, 1}));
    assert(resolver.add({"alpha", 0x2000, 1, 4}));
    assert(resolver.add({"beta", 0x3000, 2, 2}));
    assert(resolver.resolve(fnv1a64("alpha"), 1, 1)->address == 0x2000);
    assert(resolver.resolve(fnv1a64("alpha"), 1, 5) == std::nullopt);
    assert(resolver.resolve(fnv1a64("beta"), 1, 1) == std::nullopt);

    for (const auto mode : {ImportFlag::Required, ImportFlag::Optional, ImportFlag::Weak}) {
        std::vector<Import> imports{{fnv1a64("absent"), 1, bits(mode), 1}};
        auto result = resolve_imports(imports, resolver);
        if (mode == ImportFlag::Required) assert(!result);
        else assert(result && !result.value().front().resolved);
    }
    std::vector<Import> invalid{{fnv1a64("alpha"), 1, 0, 1}};
    assert(!resolve_imports(invalid, resolver));
}

void test_relocation_edge_cases() {
    std::vector<std::byte> memory(128, std::byte{0});
    const std::array<Relocation, 2> valid{{
        {8, 0x100, RelocationKind::Absolute64, 0},
        {32, 24, RelocationKind::Relative32, 0}
    }};
    auto encoded = serialize_relocations(valid);
    assert(encoded);
    auto decoded = parse_relocations(encoded.value(), 0, 2, memory.size());
    assert(decoded);
    assert(apply_relocations(memory, decoded.value(), 0x500000, 0x400000,
                             Architecture::ARM64));
    ByteReader reader(memory);
    assert(reader.u64(8).value() == 0x500100);
    assert(reader.u32(32).value() == static_cast<std::uint32_t>(-8));

    const std::array<Relocation, 1> negative{{
        {16, INT64_MIN, RelocationKind::Relative64, 0}
    }};
    auto negative_result = apply_relocations(memory, negative, 0, 0,
                                              Architecture::RISCV64);
    assert(negative_result);
    const std::array<Relocation, 1> out_of_range{{
        {127, 1, RelocationKind::Absolute64, 0}
    }};
    assert(!apply_relocations(memory, out_of_range, 0, 0, Architecture::X86_64));
    const std::array<Relocation, 2> overlapping{{
        {8, 1, RelocationKind::Absolute64, 0},
        {12, 1, RelocationKind::Absolute32, 0}
    }};
    assert(!serialize_relocations(overlapping));
}

void test_resource_bundle_truncation() {
    widget::ResourceBundle bundle;
    assert(bundle.add("a", {std::byte{1}, std::byte{2}, std::byte{3}}));
    assert(bundle.add("b", {std::byte{4}}));
    auto encoded = bundle.serialize();
    assert(encoded);
    for (std::size_t size = 0; size < encoded.value().size(); ++size) {
        auto truncated = widget::ResourceBundle::parse(
            std::span<const std::byte>(encoded.value()).first(size));
        assert(!truncated);
    }
    auto valid = widget::ResourceBundle::parse(encoded.value());
    assert(valid && valid.value().size() == 2);
    auto trailing = encoded.value();
    trailing.insert(trailing.end() - 4, std::byte{0});
    const auto crc = crc32(std::span<const std::byte>(trailing).first(trailing.size() - 4));
    for (unsigned i = 0; i < 4; ++i)
        trailing[trailing.size() - 4 + i] = static_cast<std::byte>((crc >> (i * 8U)) & 0xffU);
    assert(!widget::ResourceBundle::parse(trailing));
}

void test_widget_geometry_and_queue() {
    widget::EventQueue queue(17);
    for (std::uint32_t i = 0; i < 17; ++i)
        assert(queue.push({i + 1, i, static_cast<std::int32_t>(i), 0, i}));
    assert(!queue.push({99, 99, 0, 0, 0}));
    widget::Event event;
    for (std::uint32_t i = 0; i < 17; ++i) {
        assert(queue.pop(event));
        assert(event.type == i + 1);
    }
    assert(!queue.pop(event));

    widget::Canvas canvas(64, 64, 4096);
    assert(canvas.clear({0, 0, 0, 255}));
    assert(canvas.fill({-10, -10, 20, 20}, {255, 0, 0, 255}));
    assert(canvas.outline({0, 0, 64, 64}, {0, 255, 0, 255}));
    assert(canvas.line(0, 63, 63, 0, {0, 0, 255, 255}));
    assert(!canvas.fill({0, 0, -1, 5}, {0, 0, 0, 0}));
    assert(!canvas.line(INT32_MIN, INT32_MIN, INT32_MAX, INT32_MAX,
                        {0, 0, 0, 255}));
    widget::Canvas oversized(4096, 4096, 1024);
    assert(!oversized.clear({0, 0, 0, 0}));
}

void test_storage_accounting() {
    widget::Storage storage(64);
    for (unsigned i = 0; i < 8; ++i) {
        const auto key = "k" + std::to_string(i);
        assert(storage.set(key, std::vector<std::byte>(4, static_cast<std::byte>(i))));
    }
    assert(storage.size() == 8);
    assert(storage.used() == 8 * 6);
    assert(!storage.set("overflow", std::vector<std::byte>(60)));
    assert(storage.erase("k0"));
    assert(storage.set("replacement", {std::byte{9}}));
    storage.clear();
    assert(storage.size() == 0 && storage.used() == 0);
}

void test_trusted_store_integrity() {
    TrustedKeyStore store;
    for (unsigned i = 1; i <= 20; ++i) {
        std::array<std::byte, 32> key{};
        key[0] = static_cast<std::byte>(i);
        key[31] = static_cast<std::byte>(i ^ 0x5aU);
        assert(store.trust(key));
    }
    auto serialized = store.serialize();
    assert(serialized);
    auto parsed = TrustedKeyStore::parse(serialized.value());
    assert(parsed && parsed.value().size() == 20);
    for (std::size_t i = 0; i < serialized.value().size(); ++i) {
        auto changed = serialized.value();
        changed[i] ^= std::byte{1};
        if (i >= 12 && i < serialized.value().size() - 4) {
            // Every payload mutation must be caught by the checksum.
            assert(!TrustedKeyStore::parse(changed));
        }
    }
    auto bad_count = serialized.value();
    bad_count[4] = std::byte{0xff};
    assert(!TrustedKeyStore::parse(bad_count));
}

void test_mapping_limits() {
    auto bytes = make_image();
    auto parsed = parse_image(bytes);
    assert(parsed);
    auto mapped = materialize_image(bytes, parsed.value());
    assert(mapped && mapped.value().segments.size() == 1);
    MappingLimits limits;
    limits.maximum_image_size = 4096;
    assert(!materialize_image(bytes, parsed.value(), limits));
    limits.maximum_image_size = 1024 * 1024;
    limits.page_size = 3000;
    assert(!materialize_image(bytes, parsed.value(), limits));
}

} // namespace

int main() {
    test_header_mutation_matrix();
    test_section_table_mutations();
    test_builder_roundtrips();
    test_manifest_boundaries();
    test_import_modes_and_versions();
    test_relocation_edge_cases();
    test_resource_bundle_truncation();
    test_widget_geometry_and_queue();
    test_storage_accounting();
    test_trusted_store_integrity();
    test_mapping_limits();
    return 0;
}
