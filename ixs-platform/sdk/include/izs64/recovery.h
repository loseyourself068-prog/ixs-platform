#ifndef IZS64_RECOVERY_H
#define IZS64_RECOVERY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Snapshots, backup, restore and system recovery operations. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_recovery_handle_t;

izs_status_t izs_recovery_recovery_snapshot_create(const char* label, uint32_t scope, uint64_t* out_snapshot);
izs_status_t izs_recovery_recovery_snapshot_list(izs_data_buffer* out_snapshots);
izs_status_t izs_recovery_recovery_snapshot_verify(uint64_t snapshot, izs_data_buffer* out_report);
izs_status_t izs_recovery_recovery_snapshot_restore(uint64_t snapshot, uint32_t flags);
izs_status_t izs_recovery_recovery_backup_begin(const izs_data_buffer* options, uint64_t* out_job);
izs_status_t izs_recovery_recovery_backup_add_path(uint64_t job, const char* path);
izs_status_t izs_recovery_recovery_backup_run(uint64_t job);
izs_status_t izs_recovery_recovery_backup_cancel(uint64_t job);
izs_status_t izs_recovery_recovery_restore_begin(const char* backup_path, uint64_t* out_job);
izs_status_t izs_recovery_recovery_restore_run(uint64_t job);
izs_status_t izs_recovery_recovery_get_boot_status(izs_data_buffer* out_status);
izs_status_t izs_recovery_recovery_create_repair_media(const char* destination, uint32_t options);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_RECOVERY_H */
