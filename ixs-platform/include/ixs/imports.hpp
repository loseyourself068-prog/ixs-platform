#pragma once
#include "ixs/format.hpp"
#include <functional>
#include <optional>
#include <string>
#include <unordered_map>
#include <span>
#include <vector>

namespace ixs {
std::uint64_t fnv1a64(std::string_view text) noexcept;

struct ExportSymbol {
    std::string name;
    std::uint64_t address{};
    std::uint32_t abi{};
    std::uint32_t version{};
};

class SymbolResolver {
public:
    Result<void> add(ExportSymbol symbol);
    std::optional<ExportSymbol> resolve(std::uint64_t hash,
                                        std::uint32_t abi,
                                        std::uint32_t min_version) const;
    std::size_t size() const noexcept;
    void clear() noexcept;
private:
    std::unordered_multimap<std::uint64_t, ExportSymbol> symbols_;
};

struct ResolvedImport {
    std::uint64_t name_hash{};
    std::uint64_t address{};
    bool resolved{false};
    bool weak{false};
};

// Resolves imports without loading code or invoking foreign functions.
// Required imports fail the whole operation; optional and weak imports may
// remain unresolved and are represented by address zero.
Result<std::vector<ResolvedImport>> resolve_imports(
    std::span<const Import> imports, const SymbolResolver& resolver);
}
