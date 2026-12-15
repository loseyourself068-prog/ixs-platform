#ifndef IZS64_V8_DATABASE_BACKUP_H
#define IZS64_V8_DATABASE_BACKUP_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Database Backup. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_database_backup_v8_create_backup(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_restore_backup(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_verify_backup(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_enumerate_backups(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_get_backup_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_delete_backup(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_schedule_backup(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_cancel_schedule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_get_schedule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_set_retention(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_get_retention(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_export_snapshot(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_import_snapshot(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_estimate_backup_size(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_get_backup_progress(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_cancel_backup(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_resume_backup(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_get_restore_plan(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_validate_restore_plan(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_backup_v8_watch_backup(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_DATABASE_BACKUP_H */
