#pragma once
#include "ixs/format.hpp"
#include <map>
#include <set>
#include <string>
#include <vector>

namespace ixs {
struct WidgetManifest {
    std::string id;
    std::string name;
    std::string version;
    std::string entry;
    std::set<std::string> permissions;
    std::uint64_t memory_bytes{0};
    std::map<std::string,std::string> metadata;
};

struct WidgetPolicy {
    std::set<std::string> allowed_permissions;
    std::uint32_t max_widgets{32};
    std::uint64_t max_memory_bytes{64ULL * 1024ULL * 1024ULL};
    bool allow_network{false};
    bool allow_filesystem{false};
};

Result<WidgetManifest> parse_widget_manifest(std::string_view text);
Result<void> validate_widget_policy(const WidgetManifest& widget,
                                   const WidgetPolicy& policy);
class WidgetRegistry {
public:
    explicit WidgetRegistry(WidgetPolicy policy);
    Result<void> add(WidgetManifest widget);
    bool remove(const std::string& id);
    const WidgetManifest* find(const std::string& id) const;
    std::size_t size() const noexcept;
private:
    WidgetPolicy policy_;
    std::map<std::string,WidgetManifest> widgets_;
};
}
