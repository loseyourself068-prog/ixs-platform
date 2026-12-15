#ifndef IZS64_V8_UPDATE_ORCHESTRATION_H
#define IZS64_V8_UPDATE_ORCHESTRATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Update Orchestration. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_update_orchestration_v8_check_updates(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_get_update_plan(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_validate_update_plan(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_stage_update(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_verify_staged_update(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_apply_update(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_pause_update(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_resume_update(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_cancel_update(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_rollback_update(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_get_update_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_get_update_progress(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_enumerate_components(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_get_component_update(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_pin_component_version(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_unpin_component_version(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_set_update_channel(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_get_update_channel(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_watch_updates(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_update_orchestration_v8_unwatch_updates(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_UPDATE_ORCHESTRATION_H */
