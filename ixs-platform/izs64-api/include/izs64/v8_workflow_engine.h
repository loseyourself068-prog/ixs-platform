#ifndef IZS64_V8_WORKFLOW_ENGINE_H
#define IZS64_V8_WORKFLOW_ENGINE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Workflow Engine. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_workflow_engine_v8_create(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_destroy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_load_definition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_save_definition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_validate_definition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_compile_definition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_execute(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_pause(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_resume(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_cancel(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_get_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_get_progress(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_get_result(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_get_error(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_list_steps(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_get_step_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_retry_step(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_skip_step(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_set_variable(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_workflow_engine_v8_export_trace(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_WORKFLOW_ENGINE_H */
