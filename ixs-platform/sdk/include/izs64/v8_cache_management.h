#ifndef IZS64_V8_CACHE_MANAGEMENT_H
#define IZS64_V8_CACHE_MANAGEMENT_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Cache Management. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_cache_management_v8_create_cache(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_destroy_cache(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_get_cache_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_enumerate_caches(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_set_capacity(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_get_capacity(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_set_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_get_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_lookup_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_insert_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_update_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_remove_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_invalidate_key(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_invalidate_namespace(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_flush_cache(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_get_hit_rate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_get_memory_usage(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_pin_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_unpin_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_cache_management_v8_watch_cache(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_CACHE_MANAGEMENT_H */
