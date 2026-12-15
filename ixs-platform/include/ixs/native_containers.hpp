#pragma once
#include "ixs/result.hpp"
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <span>
#include <vector>
#include <string>

namespace ixs::containers {
enum class Kind { Icz, Iys };
struct Envelope { Kind kind{}; std::uint16_t version{}; std::uint16_t mode_or_flags{}; std::uint32_t record_count{}; std::uint64_t manifest_size{}, payload_size{}; std::span<const std::byte> manifest, payload; };
Result<Envelope> inspect_envelope(std::span<const std::byte> bytes, Kind expected,
                                  std::size_t maximum_manifest=64U*1024U*1024U,
                                  std::uint32_t maximum_records=1000000U,
                                  std::uint64_t maximum_payload=4ULL*1024ULL*1024ULL*1024ULL);
enum class IczMode : std::uint16_t { Lufc=1, Ncom=2 };
struct IysSlice { std::string architecture; std::filesystem::path file; };
struct IysResource { std::string name; std::filesystem::path file; };
struct IysBuildSpec { std::string application_id, name, version; std::vector<IysSlice> slices; std::vector<IysResource> resources; };
// Native v1 package writers. IYS metadata is currently the standard empty object.
Result<void> pack_icz_directory(const std::filesystem::path& source,
                                const std::filesystem::path& output, IczMode mode);
Result<void> pack_iys(const IysBuildSpec& spec, const std::filesystem::path& output);
// Full native v1 validation: manifest schema, paths, section bounds, codecs and SHA-256.
Result<void> verify_file(const std::filesystem::path& file, Kind kind);
// Extracts only after complete verification. IYS extracts resources, never executable code.
Result<void> extract_file(const std::filesystem::path& file, Kind kind,
                          const std::filesystem::path& destination);
// Returns a verified architecture-specific IYS entry slice as inert bytes.
// It never maps or executes the returned machine code.
Result<std::vector<std::byte>> select_iys_code_slice(const std::filesystem::path& file,
                                                     const std::string& architecture,
                                                     const std::string& entry="main");
}
