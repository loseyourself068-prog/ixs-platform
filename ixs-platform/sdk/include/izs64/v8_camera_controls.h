#ifndef IZS64_V8_CAMERA_CONTROLS_H
#define IZS64_V8_CAMERA_CONTROLS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Camera Controls. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_camera_controls_v8_enumerate_controls(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_get_control_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_get_control_value(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_set_control_value(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_get_control_range(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_get_control_step(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_reset_control(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_lock_control(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_unlock_control(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_begin_control_batch(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_commit_control_batch(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_rollback_control_batch(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_get_preset(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_apply_preset(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_save_preset(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_delete_preset(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_enumerate_presets(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_watch_controls(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_unwatch_controls(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_camera_controls_v8_validate_control_set(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_CAMERA_CONTROLS_H */
