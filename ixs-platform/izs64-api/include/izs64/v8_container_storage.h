#ifndef IZS64_V8_CONTAINER_STORAGE_H
#define IZS64_V8_CONTAINER_STORAGE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Container Storage. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_container_storage_v8_create_volume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_destroy_volume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_inspect_volume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_attach_volume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_detach_volume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_snapshot_volume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_restore_volume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_clone_volume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_resize_volume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_set_mount_options(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_get_mount_options(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_set_quota(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_get_quota(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_get_usage(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_verify_volume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_repair_volume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_enumerate_volumes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_watch_volumes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_unwatch_volumes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_storage_v8_export_volume(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_CONTAINER_STORAGE_H */
