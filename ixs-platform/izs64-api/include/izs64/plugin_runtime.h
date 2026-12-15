#ifndef IZS64_PLUGIN_RUNTIME_H
#define IZS64_PLUGIN_RUNTIME_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Sandboxed plugin runtime and lifecycle. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_plugin_runtime_runtime_create(const izs_plugin_runtime_config* config, izs_plugin_runtime_t* out_runtime);
izs_status_t izs_plugin_runtime_plugin_inspect(const char* package_path, izs_data_buffer* out_manifest);
izs_status_t izs_plugin_runtime_plugin_load(izs_plugin_runtime_t runtime, const char* package_path, izs_plugin_t* out_plugin);
izs_status_t izs_plugin_runtime_plugin_start(izs_plugin_t plugin);
izs_status_t izs_plugin_runtime_plugin_stop(izs_plugin_t plugin);
izs_status_t izs_plugin_runtime_plugin_call(izs_plugin_t plugin, uint32_t method, const void* input, uint64_t input_size, izs_data_buffer* out_result);
izs_status_t izs_plugin_runtime_plugin_unload(izs_plugin_t plugin);
izs_status_t izs_plugin_runtime_runtime_destroy(izs_plugin_runtime_t runtime);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_PLUGIN_RUNTIME_H */
