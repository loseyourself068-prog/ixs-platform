#ifndef IZS64_V8_JOB_DEPENDENCIES_H
#define IZS64_V8_JOB_DEPENDENCIES_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Job Dependencies. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_job_dependencies_v8_add_dependency(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_remove_dependency(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_get_dependencies(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_get_dependents(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_validate_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_detect_cycles(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_get_ready_tasks(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_block_task(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_unblock_task(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_set_condition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_get_condition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_evaluate_condition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_set_failure_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_get_failure_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_get_graph_revision(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_export_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_import_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_watch_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_unwatch_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_job_dependencies_v8_reset_graph(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_JOB_DEPENDENCIES_H */
