#ifndef IZS64_WEB_RUNTIME_H
#define IZS64_WEB_RUNTIME_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Web application runtime and browser integration. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_web_runtime_context_create(const izs_web_context_config* config, izs_web_context_t* out_context);
izs_status_t izs_web_runtime_navigate(izs_web_context_t context, const char* uri);
izs_status_t izs_web_runtime_evaluate_script(izs_web_context_t context, const char* script, uint32_t flags, izs_data_buffer* out_result);
izs_status_t izs_web_runtime_resource_policy_set(izs_web_context_t context, const izs_web_resource_policy* policy);
izs_status_t izs_web_runtime_message_post(izs_web_context_t context, const char* channel, const void* data, uint64_t size);
izs_status_t izs_web_runtime_storage_get(izs_web_context_t context, const char* key, izs_data_buffer* out_value);
izs_status_t izs_web_runtime_storage_set(izs_web_context_t context, const char* key, const void* value, uint64_t size);
izs_status_t izs_web_runtime_context_destroy(izs_web_context_t context);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_WEB_RUNTIME_H */
