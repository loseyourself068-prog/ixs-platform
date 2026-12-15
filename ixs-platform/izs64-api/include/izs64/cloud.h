#ifndef IZS64_CLOUD_H
#define IZS64_CLOUD_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Cloud synchronization and remote storage. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_cloud_account_list(izs_data_buffer* out_accounts);
izs_status_t izs_cloud_sync_create(uint64_t account_id, const char* local_path, const char* remote_path, izs_cloud_sync_t* out_sync);
izs_status_t izs_cloud_sync_start(izs_cloud_sync_t sync);
izs_status_t izs_cloud_sync_pause(izs_cloud_sync_t sync);
izs_status_t izs_cloud_sync_get_status(izs_cloud_sync_t sync, izs_data_buffer* out_status);
izs_status_t izs_cloud_object_upload(uint64_t account_id, const char* remote_key, const void* data, uint64_t size);
izs_status_t izs_cloud_object_download(uint64_t account_id, const char* remote_key, izs_data_buffer* out_data);
izs_status_t izs_cloud_sync_destroy(izs_cloud_sync_t sync);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_CLOUD_H */
