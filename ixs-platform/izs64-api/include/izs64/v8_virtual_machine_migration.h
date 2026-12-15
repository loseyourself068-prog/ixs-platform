#ifndef IZS64_V8_VIRTUAL_MACHINE_MIGRATION_H
#define IZS64_V8_VIRTUAL_MACHINE_MIGRATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Virtual Machine Migration. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_virtual_machine_migration_v8_prepare_migration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_validate_migration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_start_migration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_pause_migration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_resume_migration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_cancel_migration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_get_migration_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_get_migration_progress(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_get_compatibility_report(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_select_destination(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_get_destination_list(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_reserve_destination(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_release_destination(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_transfer_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_verify_transferred_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_commit_migration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_rollback_migration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_get_migration_log(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_watch_migration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_migration_v8_unwatch_migration(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_VIRTUAL_MACHINE_MIGRATION_H */
