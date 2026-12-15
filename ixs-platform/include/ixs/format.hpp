#pragma once
#include "ixs/byte_reader.hpp"
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace ixs {
inline constexpr std::array<std::byte, 4> kMagic{
    std::byte{'I'}, std::byte{'X'}, std::byte{'S'}, std::byte{1}};
inline constexpr std::uint16_t kHeaderSize = 96;
inline constexpr std::uint16_t kFormatVersion = 1;
inline constexpr std::size_t kSectionRecordSize = 48;
inline constexpr std::size_t kImportRecordSize = 24;
inline constexpr std::size_t kSignatureRecordSize = 96;

enum class Architecture : std::uint16_t { X86_64=1, ARM64=2, RISCV64=3 };
enum class ImageFlag : std::uint32_t {
    PIE=1, SIGNED=2, SYSTEM_APP=4
};
enum class SectionFlag : std::uint32_t {
    Read=1, Write=2, Execute=4, ZeroFill=8, Immutable=16
};
enum class ImportFlag : std::uint32_t { Required=1, Optional=2, Weak=4 };
constexpr std::uint32_t bits(ImageFlag f) { return static_cast<std::uint32_t>(f); }
constexpr std::uint32_t bits(SectionFlag f) { return static_cast<std::uint32_t>(f); }
constexpr std::uint32_t bits(ImportFlag f) { return static_cast<std::uint32_t>(f); }

struct Header {
    std::uint16_t header_size{};
    std::uint16_t version{};
    std::uint32_t flags{};
    Architecture architecture{};
    std::uint16_t abi{};
    std::uint64_t entry{};
    std::uint64_t image_base{};
    std::uint64_t file_size{};
    std::uint32_t section_offset{};
    std::uint32_t section_count{};
    std::uint32_t manifest_offset{};
    std::uint32_t manifest_size{};
    std::uint32_t import_offset{};
    std::uint32_t import_count{};
    std::uint32_t signature_offset{};
    std::uint32_t signature_size{};
    std::uint32_t header_crc{};
    std::uint64_t build_id{};
};

struct Section {
    std::string name;
    std::uint32_t type{};
    std::uint32_t flags{};
    std::uint64_t file_offset{};
    std::uint64_t file_size{};
    std::uint64_t virtual_address{};
    std::uint64_t memory_size{};
};

struct Import {
    std::uint64_t name_hash{};
    std::uint32_t abi{};
    std::uint32_t flags{};
    std::uint32_t version{};
};

struct Manifest {
    std::vector<std::pair<std::string,std::string>> entries;
    std::string get(const std::string& key) const;
    Result<std::uint64_t> get_u64(const std::string& key) const;
    Result<bool> get_bool(const std::string& key) const;
    Result<void> set(std::string key, std::string value);
    bool erase(const std::string& key);
    bool contains(const std::string& key) const;
};

Result<std::vector<std::byte>> serialize_manifest(const Manifest& manifest,
                                                  std::size_t maximum_size = 1024U * 1024U);

struct Signature {
    std::array<std::byte,32> key_id{};
    std::array<std::byte,64> bytes{};
};

struct Image {
    Header header;
    std::vector<Section> sections;
    Manifest manifest;
    std::vector<Import> imports;
    Signature signature;
    bool has_signature{false};
};

Result<Header> parse_header(std::span<const std::byte> bytes);
Result<std::vector<Section>> parse_sections(std::span<const std::byte> bytes,
                                            const Header& header);
Result<Manifest> parse_manifest(std::span<const std::byte> bytes,
                                const Header& header);
Result<std::vector<Import>> parse_imports(std::span<const std::byte> bytes,
                                          const Header& header);
Result<Signature> parse_signature(std::span<const std::byte> bytes,
                                  const Header& header);
Result<Image> parse_image(std::span<const std::byte> bytes);
}
