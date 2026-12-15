#include "ixs/widget.hpp"
namespace ixs {
Result<void> validate_widget_policy(const WidgetManifest& widget,
                                    const WidgetPolicy& policy) {
    if(widget.memory_bytes>policy.max_memory_bytes)return make_error(ErrorCode::PolicyDenied,"Widget memory request exceeds policy limit");
    for(const auto& permission:widget.permissions) {
        if(!policy.allowed_permissions.contains(permission))
            return make_error(ErrorCode::PolicyDenied,"Widget permission is not allowed: "+permission);
        if(permission=="network" && !policy.allow_network)
            return make_error(ErrorCode::PolicyDenied,"Network access is disabled by policy");
        if(permission=="filesystem" && !policy.allow_filesystem)
            return make_error(ErrorCode::PolicyDenied,"Filesystem access is disabled by policy");
    }
    return {};
}
}
