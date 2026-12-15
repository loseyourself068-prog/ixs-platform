#ifndef IZS64_SCHEDULER_H
#define IZS64_SCHEDULER_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Task scheduling, background jobs and execution constraints. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_scheduler_handle_t;

izs_status_t izs_scheduler_task_create(const izs_data_buffer* definition, uint64_t* out_task);
izs_status_t izs_scheduler_task_update(uint64_t task, const izs_data_buffer* definition);
izs_status_t izs_scheduler_task_delete(uint64_t task);
izs_status_t izs_scheduler_task_enable(uint64_t task);
izs_status_t izs_scheduler_task_disable(uint64_t task);
izs_status_t izs_scheduler_task_run_now(uint64_t task, uint64_t* out_run);
izs_status_t izs_scheduler_task_get_state(uint64_t task, izs_data_buffer* out_state);
izs_status_t izs_scheduler_task_list(const char* owner_app_id, izs_data_buffer* out_tasks);
izs_status_t izs_scheduler_task_cancel_run(uint64_t run);
izs_status_t izs_scheduler_task_set_constraints(uint64_t task, const izs_data_buffer* constraints);
izs_status_t izs_scheduler_task_get_history(uint64_t task, izs_data_buffer* out_history);
izs_status_t izs_scheduler_task_request_background_permission(const char* app_id, uint32_t purpose, uint64_t* out_permission);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_SCHEDULER_H */
