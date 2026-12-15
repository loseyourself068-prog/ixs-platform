#ifndef IZS64_V8_JOB_SCHEDULER_H
#define IZS64_V8_JOB_SCHEDULER_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Job Scheduler. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_job_scheduler_v8_create_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_destroy_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_submit_task(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_cancel_task(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_get_task(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_enumerate_tasks(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_set_task_priority(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_set_task_deadline(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_set_task_affinity(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_set_task_constraints(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_pause_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_resume_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_get_queue_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_get_queue_metrics(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_set_concurrency_limit(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_get_concurrency_limit(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_retry_task(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_requeue_task(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_watch_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_scheduler_v8_unwatch_queue(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_JOB_SCHEDULER_H */
