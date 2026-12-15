#ifndef IZS64_ADOBE_PLUGIN_H
#define IZS64_ADOBE_PLUGIN_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Cross-application extension contracts: plugin manifests, capability permissions, commands, panels, menus, events, scripting and host discovery. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_plugin_plugin_t;
typedef uint64_t izs_adobe_plugin_host_t;
typedef uint64_t izs_adobe_plugin_command_t;
typedef uint64_t izs_adobe_plugin_panel_t;
typedef uint64_t izs_adobe_plugin_event_subscription_t;
typedef uint64_t izs_adobe_plugin_script_context_t;
typedef uint64_t izs_adobe_plugin_t;
typedef uint64_t izs_adobe_plugin_command_t;
typedef uint64_t izs_adobe_plugin_panel_t;
typedef uint64_t izs_adobe_plugin_event_subscription_t;
typedef uint64_t izs_adobe_plugin_script_context_t;

izs_status_t izs_adobe_plugin_plugin_host_query(uint32_t host_kind, izs_data_buffer* out_host_info);
izs_status_t izs_adobe_plugin_plugin_manifest_validate(const void* manifest, size_t length, izs_data_buffer* out_report);
izs_status_t izs_adobe_plugin_plugin_register(const char* package_path, izs_adobe_plugin_t* out_plugin);
izs_status_t izs_adobe_plugin_plugin_unregister(izs_adobe_plugin_t plugin);
izs_status_t izs_adobe_plugin_plugin_request_capabilities(izs_adobe_plugin_t plugin, const izs_data_buffer* requested, izs_data_buffer* out_granted);
izs_status_t izs_adobe_plugin_plugin_revoke_capability(izs_adobe_plugin_t plugin, uint32_t capability_id);
izs_status_t izs_adobe_plugin_plugin_command_register(izs_adobe_plugin_t plugin, const char* command_id, const char* label, izs_adobe_plugin_command_t* out_command);
izs_status_t izs_adobe_plugin_plugin_command_invoke(izs_adobe_plugin_command_t command, const izs_data_buffer* arguments);
izs_status_t izs_adobe_plugin_plugin_panel_register(izs_adobe_plugin_t plugin, const char* panel_id, const izs_data_buffer* panel_manifest, izs_adobe_plugin_panel_t* out_panel);
izs_status_t izs_adobe_plugin_plugin_panel_set_state(izs_adobe_plugin_panel_t panel, const izs_data_buffer* state);
izs_status_t izs_adobe_plugin_plugin_menu_add_item(izs_adobe_plugin_t plugin, uint32_t menu_id, const char* label, izs_adobe_plugin_command_t command);
izs_status_t izs_adobe_plugin_plugin_event_subscribe(izs_adobe_plugin_t plugin, uint32_t event_id, izs_adobe_plugin_event_subscription_t* out_subscription);
izs_status_t izs_adobe_plugin_plugin_event_unsubscribe(izs_adobe_plugin_event_subscription_t subscription);
izs_status_t izs_adobe_plugin_plugin_script_context_create(izs_adobe_plugin_t plugin, uint32_t language, izs_adobe_plugin_script_context_t* out_context);
izs_status_t izs_adobe_plugin_plugin_script_execute(izs_adobe_plugin_script_context_t context, const char* source, size_t length, izs_data_buffer* out_result);
izs_status_t izs_adobe_plugin_plugin_script_cancel(izs_adobe_plugin_script_context_t context);
izs_status_t izs_adobe_plugin_plugin_storage_get(izs_adobe_plugin_t plugin, const char* key, izs_data_buffer* out_value);
izs_status_t izs_adobe_plugin_plugin_storage_set(izs_adobe_plugin_t plugin, const char* key, const void* value, size_t length);
izs_status_t izs_adobe_plugin_plugin_storage_clear(izs_adobe_plugin_t plugin);
izs_status_t izs_adobe_plugin_plugin_audit_get(izs_adobe_plugin_t plugin, izs_data_buffer* out_audit);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_PLUGIN_H */
