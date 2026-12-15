#include "ixs/imports.hpp"
namespace ixs {
Result<void> SymbolResolver::add(ExportSymbol symbol) {
    if(symbol.name.empty() || symbol.address==0)
        return make_error(ErrorCode::InvalidArgument,"Export name and address must be non-zero");
    auto hash=fnv1a64(symbol.name);
    auto range=symbols_.equal_range(hash);
    for(auto it=range.first;it!=range.second;++it)
        if(it->second.name==symbol.name && it->second.abi==symbol.abi &&
           it->second.version==symbol.version)
            return make_error(ErrorCode::InvalidArgument,"Duplicate export symbol");
    symbols_.emplace(hash,std::move(symbol)); return {};
}
std::optional<ExportSymbol> SymbolResolver::resolve(std::uint64_t hash,
    std::uint32_t abi,std::uint32_t min_version) const {
    auto range=symbols_.equal_range(hash);
    std::optional<ExportSymbol> best;
    for(auto it=range.first;it!=range.second;++it) {
        if(it->second.abi==abi && it->second.version>=min_version &&
           (!best || it->second.version>best->version)) best=it->second;
    }
    return best;
}
std::size_t SymbolResolver::size() const noexcept { return symbols_.size(); }
void SymbolResolver::clear() noexcept { symbols_.clear(); }

Result<std::vector<ResolvedImport>> resolve_imports(
    std::span<const Import> imports, const SymbolResolver& resolver) {
    std::vector<ResolvedImport> result;
    result.reserve(imports.size());
    for (const auto& item : imports) {
        const auto mode = item.flags & (bits(ImportFlag::Required) |
            bits(ImportFlag::Optional) | bits(ImportFlag::Weak));
        if (mode == 0 || (mode & (mode - 1U)) != 0 ||
            (item.flags & ~(bits(ImportFlag::Required) | bits(ImportFlag::Optional) |
                            bits(ImportFlag::Weak))) != 0)
            return make_error(ErrorCode::InvalidImport, "Import must have exactly one known resolution mode");
        auto symbol = resolver.resolve(item.name_hash, item.abi, item.version);
        if (!symbol && mode == bits(ImportFlag::Required))
            return make_error(ErrorCode::MissingImport, "Required import could not be resolved");
        result.push_back({item.name_hash, symbol ? symbol->address : 0,
                          symbol.has_value(), mode == bits(ImportFlag::Weak)});
    }
    return result;
}
}
