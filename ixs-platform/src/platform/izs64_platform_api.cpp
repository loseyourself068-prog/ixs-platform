#include "izs64/platform_sync.h"
#include "ixs/platform_sync.hpp"
#include "../izs64/internal.hpp"
#include <json-c/json.h>
#include <cstdlib>
#include <algorithm>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>

namespace {
struct Context { ixs::platform::Snapshot snapshot; ixs::platform::TargetPolicy policy; uint32_t flags=0, os_family=0; bool has_snapshot=false; };
std::mutex g_mutex;
std::unordered_map<uint64_t,Context> g_contexts;
uint64_t g_next=1;
size_t bounded_length(const char* p,size_t n){size_t i=0;while(i<n&&p[i])++i;return i;}
Context* find_context(uint64_t id) { auto it=g_contexts.find(id); return it==g_contexts.end()?nullptr:&it->second; }
uint32_t layout_value(ixs::platform::LayoutClass v){return static_cast<uint32_t>(v);}
uint32_t input_value(ixs::platform::InputProfile v){return static_cast<uint32_t>(v);}
izs_status_t fill_adaptation(const Context& c, izs_platform_adaptation* out, uint32_t profile=0) {
 if(!out || out->struct_size<sizeof(izs_platform_adaptation) || !c.has_snapshot) return IZS_PLATFORM_INVALID_ARGUMENT;
 auto a=ixs::platform::recommend_adaptation(c.snapshot,profile);
 out->struct_size=sizeof(*out); out->form_factor=static_cast<uint32_t>(c.snapshot.form_factor);
 out->layout_class=layout_value(a.layout); out->density_class=a.density_milli;
 out->window_mode=a.multi_window?2u:1u; out->input_profile=input_value(a.input); out->accessibility_flags=0; out->reserved=0;
 return IZS_PLATFORM_OK;
}
}
extern "C" izs_status_t izs_platform_context_create(izs_platform_context_t* out) {
 if(!out) return IZS_PLATFORM_INVALID_ARGUMENT;
 std::lock_guard lock(g_mutex);
 if(g_next==0) return IZS_PLATFORM_UNSUPPORTED;
 const auto id=g_next++;
 g_contexts.emplace(id,Context{}); *out=id;
 return IZS_PLATFORM_OK;
}
extern "C" izs_status_t izs_platform_context_destroy(izs_platform_context_t id) {
 std::lock_guard lock(g_mutex); return g_contexts.erase(id)?IZS_PLATFORM_OK:IZS_PLATFORM_NOT_FOUND;
}
extern "C" izs_status_t izs_platform_context_update_snapshot(izs_platform_context_t id,const izs_platform_info* info,const izs_display_info* displays,uint32_t count) {
 if(!info || info->struct_size<sizeof(*info) || info->version!=1 || (count && !displays) || count>32 || info->display_count!=count) return IZS_PLATFORM_INVALID_ARGUMENT;
 Context candidate; candidate.snapshot.form_factor=static_cast<ixs::platform::FormFactor>(info->form_factor);
 candidate.snapshot.architecture=info->architecture; candidate.snapshot.runtime_abi=info->runtime_abi; candidate.flags=info->flags; candidate.os_family=info->os_family;
 candidate.snapshot.capabilities=info->capability_bits; candidate.snapshot.platform_id.assign(info->platform_id,bounded_length(info->platform_id,sizeof(info->platform_id)));
 for(uint32_t i=0;i<count;++i){ if(displays[i].struct_size<sizeof(izs_display_info) || displays[i].display_index!=i) return IZS_PLATFORM_INVALID_ARGUMENT;
  candidate.snapshot.displays.push_back({displays[i].width_px,displays[i].height_px,displays[i].refresh_millihz,displays[i].scale_milli,displays[i].rotation}); }
 auto valid=ixs::platform::validate_snapshot(candidate.snapshot); if(!valid) return IZS_PLATFORM_INVALID_ARGUMENT;
 candidate.has_snapshot=true; std::lock_guard lock(g_mutex); auto* c=find_context(id); if(!c) return IZS_PLATFORM_NOT_FOUND; c->snapshot=std::move(candidate.snapshot); c->flags=candidate.flags; c->os_family=candidate.os_family; c->has_snapshot=true; return IZS_PLATFORM_OK;
}
extern "C" izs_status_t izs_platform_detect(izs_platform_context_t id,izs_platform_info* out) {
 if(!out || out->struct_size<sizeof(*out)) return IZS_PLATFORM_INVALID_ARGUMENT;
 std::lock_guard lock(g_mutex);
 auto*c=find_context(id);
 if(!c)return IZS_PLATFORM_NOT_FOUND;
 if(!c->has_snapshot)return IZS_PLATFORM_UNSUPPORTED;
 std::memset(out,0,sizeof(*out)); out->struct_size=sizeof(*out); out->version=1; out->flags=c->flags; out->os_family=c->os_family; out->runtime_abi=c->snapshot.runtime_abi; out->form_factor=static_cast<uint32_t>(c->snapshot.form_factor); out->architecture=c->snapshot.architecture; out->display_count=static_cast<uint32_t>(c->snapshot.displays.size()); out->capability_bits=c->snapshot.capabilities; std::memcpy(out->platform_id,c->snapshot.platform_id.data(),std::min(c->snapshot.platform_id.size(),sizeof(out->platform_id)-1)); return IZS_PLATFORM_OK;
}
extern "C" izs_status_t izs_platform_get_form_factor(izs_platform_context_t id,uint32_t*out){if(!out)return IZS_PLATFORM_INVALID_ARGUMENT;std::lock_guard l(g_mutex);auto*c=find_context(id);if(!c)return IZS_PLATFORM_NOT_FOUND;if(!c->has_snapshot)return IZS_PLATFORM_UNSUPPORTED;*out=static_cast<uint32_t>(c->snapshot.form_factor);return IZS_PLATFORM_OK;}
extern "C" izs_status_t izs_platform_get_capabilities(izs_platform_context_t id,uint64_t*out){if(!out)return IZS_PLATFORM_INVALID_ARGUMENT;std::lock_guard l(g_mutex);auto*c=find_context(id);if(!c)return IZS_PLATFORM_NOT_FOUND;if(!c->has_snapshot)return IZS_PLATFORM_UNSUPPORTED;*out=c->snapshot.capabilities;return IZS_PLATFORM_OK;}
extern "C" izs_status_t izs_platform_get_display_count(izs_platform_context_t id,uint32_t*out){if(!out)return IZS_PLATFORM_INVALID_ARGUMENT;std::lock_guard l(g_mutex);auto*c=find_context(id);if(!c)return IZS_PLATFORM_NOT_FOUND;if(!c->has_snapshot)return IZS_PLATFORM_UNSUPPORTED;*out=static_cast<uint32_t>(c->snapshot.displays.size());return IZS_PLATFORM_OK;}
extern "C" izs_status_t izs_platform_get_display_info(izs_platform_context_t id,uint32_t index,izs_display_info*out){if(!out||out->struct_size<sizeof(*out))return IZS_PLATFORM_INVALID_ARGUMENT;std::lock_guard l(g_mutex);auto*c=find_context(id);if(!c)return IZS_PLATFORM_NOT_FOUND;if(!c->has_snapshot)return IZS_PLATFORM_UNSUPPORTED;if(index>=c->snapshot.displays.size())return IZS_PLATFORM_NOT_FOUND;const auto&d=c->snapshot.displays[index];*out={sizeof(*out),index,d.width_px,d.height_px,d.refresh_millihz,d.scale_milli,d.rotation,0};return IZS_PLATFORM_OK;}
extern "C" izs_status_t izs_platform_get_runtime_abi(izs_platform_context_t id,uint32_t*out){if(!out)return IZS_PLATFORM_INVALID_ARGUMENT;std::lock_guard l(g_mutex);auto*c=find_context(id);if(!c)return IZS_PLATFORM_NOT_FOUND;if(!c->has_snapshot)return IZS_PLATFORM_UNSUPPORTED;*out=c->snapshot.runtime_abi;return IZS_PLATFORM_OK;}
extern "C" izs_status_t izs_platform_get_adaptation(izs_platform_context_t id,izs_platform_adaptation*out){std::lock_guard l(g_mutex);auto*c=find_context(id);if(!c)return IZS_PLATFORM_NOT_FOUND;return fill_adaptation(*c,out);}
extern "C" izs_status_t izs_platform_adapt_interface(izs_platform_context_t id,uint32_t profile,izs_platform_adaptation*out){std::lock_guard l(g_mutex);auto*c=find_context(id);if(!c)return IZS_PLATFORM_NOT_FOUND;return fill_adaptation(*c,out,profile);}
extern "C" izs_status_t izs_platform_set_target_policy(izs_platform_context_t id,const izs_platform_target_policy*p){if(!p||p->struct_size<sizeof(*p)||p->minimum_abi>p->maximum_abi)return IZS_PLATFORM_INVALID_ARGUMENT;std::lock_guard l(g_mutex);auto*c=find_context(id);if(!c)return IZS_PLATFORM_NOT_FOUND;c->policy={p->allowed_form_factors,p->denied_capabilities,p->minimum_abi,p->maximum_abi};return IZS_PLATFORM_OK;}
extern "C" izs_status_t izs_platform_get_target_policy(izs_platform_context_t id,izs_platform_target_policy*out){if(!out||out->struct_size<sizeof(*out))return IZS_PLATFORM_INVALID_ARGUMENT;std::lock_guard l(g_mutex);auto*c=find_context(id);if(!c)return IZS_PLATFORM_NOT_FOUND;*out={sizeof(*out),1,c->policy.allowed_form_factors,c->policy.denied_capabilities,c->policy.minimum_abi,c->policy.maximum_abi,0,0};return IZS_PLATFORM_OK;}
extern "C" izs_status_t izs_platform_validate_target(izs_platform_context_t id,const izs_platform_target_policy*p,uint8_t*out){if(!out)return IZS_PLATFORM_INVALID_ARGUMENT;std::lock_guard l(g_mutex);auto*c=find_context(id);if(!c)return IZS_PLATFORM_NOT_FOUND;if(!c->has_snapshot)return IZS_PLATFORM_UNSUPPORTED;ixs::platform::TargetPolicy policy=c->policy;if(p){if(p->struct_size<sizeof(*p)||p->minimum_abi>p->maximum_abi)return IZS_PLATFORM_INVALID_ARGUMENT;policy={p->allowed_form_factors,p->denied_capabilities,p->minimum_abi,p->maximum_abi};}*out=ixs::platform::validate_target(c->snapshot,policy).compatible?1:0;return IZS_PLATFORM_OK;}
extern "C" izs_status_t izs_platform_sync(izs_platform_context_t id,izs_platform_adaptation*out){return izs_platform_get_adaptation(id,out);}
extern "C" izs_status_t izs_platform_get_input_profile(izs_platform_context_t id,uint32_t*out){if(!out)return IZS_PLATFORM_INVALID_ARGUMENT;izs_platform_adaptation a{};a.struct_size=sizeof(a);auto s=izs_platform_get_adaptation(id,&a);if(s==IZS_PLATFORM_OK)*out=a.input_profile;return s;}
extern "C" izs_status_t izs_platform_subscribe(izs_platform_context_t,uint64_t,izs_platform_subscription_t*){return IZS_PLATFORM_UNSUPPORTED;}
extern "C" izs_status_t izs_platform_unsubscribe(izs_platform_subscription_t){return IZS_PLATFORM_UNSUPPORTED;}
extern "C" izs_status_t izs_platform_get_change_event(izs_platform_subscription_t,void*,size_t,uint32_t){return IZS_PLATFORM_UNSUPPORTED;}
extern "C" izs_status_t izs_platform_get_compatibility_report(izs_platform_context_t id,const izs_platform_target_policy*p,izs_data_buffer*out){if(!out)return IZS_PLATFORM_INVALID_ARGUMENT;std::lock_guard l(g_mutex);auto*c=find_context(id);if(!c)return IZS_PLATFORM_NOT_FOUND;if(!c->has_snapshot)return IZS_PLATFORM_UNSUPPORTED;ixs::platform::TargetPolicy policy=c->policy;if(p){if(p->struct_size<sizeof(*p)||p->minimum_abi>p->maximum_abi)return IZS_PLATFORM_INVALID_ARGUMENT;policy={p->allowed_form_factors,p->denied_capabilities,p->minimum_abi,p->maximum_abi};}auto report=ixs::platform::validate_target(c->snapshot,policy);auto*root=json_object_new_object();auto*reasons=json_object_new_array();for(const auto&r:report.reasons)json_object_array_add(reasons,json_object_new_string(r.c_str()));json_object_object_add(root,"compatible",json_object_new_boolean(report.compatible));json_object_object_add(root,"platform_id",json_object_new_string(c->snapshot.platform_id.c_str()));json_object_object_add(root,"reasons",reasons);const char*serialized=json_object_to_json_string_ext(root,JSON_C_TO_STRING_PLAIN|JSON_C_TO_STRING_NOSLASHESCAPE);if(!serialized){json_object_put(root);return IZS_PLATFORM_UNSUPPORTED;}const size_t n=std::strlen(serialized);void*memory=std::malloc(n+1);if(!memory){json_object_put(root);return IZS_PLATFORM_UNSUPPORTED;}std::memcpy(memory,serialized,n+1);json_object_put(root);if(!izs::runtime::register_allocation(memory,n+1)){std::free(memory);return IZS_PLATFORM_UNSUPPORTED;}out->data=memory;out->size=n;out->capacity=n+1;return IZS_PLATFORM_OK;}
