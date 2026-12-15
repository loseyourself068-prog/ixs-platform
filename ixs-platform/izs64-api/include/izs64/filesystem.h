#ifndef IZS64_FILESYSTEM_H
#define IZS64_FILESYSTEM_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Advanced filesystem operations. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_filesystem_watch_create(const char* path, uint32_t events, izs_fs_watch_t* out_watch);
izs_status_t izs_filesystem_watch_next(izs_fs_watch_t watch, uint64_t timeout_ns, izs_data_buffer* out_event);
izs_status_t izs_filesystem_watch_close(izs_fs_watch_t watch);
izs_status_t izs_filesystem_snapshot_create(const char* volume, const char* name, izs_fs_snapshot_t* out_snapshot);
izs_status_t izs_filesystem_snapshot_restore(izs_fs_snapshot_t snapshot, uint32_t flags);
izs_status_t izs_filesystem_snapshot_delete(izs_fs_snapshot_t snapshot);
izs_status_t izs_filesystem_get_volume_info(const char* volume, izs_data_buffer* out_info);
izs_status_t izs_filesystem_sync(const char* path, uint32_t flags);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_FILESYSTEM_H */
