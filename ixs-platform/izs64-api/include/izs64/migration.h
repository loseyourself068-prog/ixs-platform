#ifndef IZS64_MIGRATION_H
#define IZS64_MIGRATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Backup migration and settings transfer. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_migration_plan_create(const izs_migration_plan* plan, izs_migration_t* out_migration);
izs_status_t izs_migration_scan_source(izs_migration_t migration, izs_data_buffer* out_inventory);
izs_status_t izs_migration_estimate(izs_migration_t migration, uint64_t* out_bytes);
izs_status_t izs_migration_export_start(izs_migration_t migration, const char* destination);
izs_status_t izs_migration_export_status(izs_migration_t migration, izs_data_buffer* out_status);
izs_status_t izs_migration_import_validate(const char* package_path, izs_data_buffer* out_validation);
izs_status_t izs_migration_import_start(const char* package_path, uint32_t flags, izs_migration_t* out_migration);
izs_status_t izs_migration_cancel(izs_migration_t migration);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_MIGRATION_H */
