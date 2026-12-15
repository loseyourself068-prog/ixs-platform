#ifndef IZS64_MIGRATION_SERVICES_H
#define IZS64_MIGRATION_SERVICES_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Application and Data Migration. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_migration2_plan_create(const void* source, uint64_t size, uint64_t* out_plan);
izs_status_t izs_migration2_plan_validate(uint64_t plan, izs_data_buffer* out_report);
izs_status_t izs_migration2_plan_estimate(uint64_t plan, uint64_t* out_bytes, uint64_t* out_duration_ms);
izs_status_t izs_migration2_job_start(uint64_t plan, uint64_t* out_job);
izs_status_t izs_migration2_job_pause(uint64_t job);
izs_status_t izs_migration2_job_resume(uint64_t job);
izs_status_t izs_migration2_job_cancel(uint64_t job);
izs_status_t izs_migration2_job_status(uint64_t job, izs_data_buffer* out_status);
izs_status_t izs_migration2_conflict_list(uint64_t job, izs_data_buffer* out_conflicts);
izs_status_t izs_migration2_conflict_resolve(uint64_t job, uint64_t conflict, uint32_t resolution);
izs_status_t izs_migration2_checkpoint_create(uint64_t job, uint64_t* out_checkpoint);
izs_status_t izs_migration2_rollback_to_checkpoint(uint64_t checkpoint);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_MIGRATION_SERVICES_H */
