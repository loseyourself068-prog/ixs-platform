#include "ixs/widget.hpp"
namespace ixs {
WidgetRegistry::WidgetRegistry(WidgetPolicy policy):policy_(std::move(policy)) {}
Result<void> WidgetRegistry::add(WidgetManifest widget) {
    if(widget.id.empty()||widget.name.empty()||widget.version.empty()||widget.entry.empty())
        return make_error(ErrorCode::InvalidManifest,"Widget registry requires a complete manifest");
    if(widget.id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")!=std::string::npos)
        return make_error(ErrorCode::InvalidManifest,"Widget ID contains invalid characters");
    if(widgets_.size()>=policy_.max_widgets)
        return make_error(ErrorCode::PolicyDenied,"Widget registry limit reached");
    auto valid=validate_widget_policy(widget,policy_); if(!valid) return valid.error();
    if(widgets_.contains(widget.id))
        return make_error(ErrorCode::InvalidArgument,"Widget id is already registered");
    widgets_.emplace(widget.id,std::move(widget)); return {};
}
bool WidgetRegistry::remove(const std::string& id) { return widgets_.erase(id)>0; }
const WidgetManifest* WidgetRegistry::find(const std::string& id) const {
    auto it=widgets_.find(id); return it==widgets_.end()?nullptr:&it->second;
}
std::size_t WidgetRegistry::size() const noexcept { return widgets_.size(); }
}
