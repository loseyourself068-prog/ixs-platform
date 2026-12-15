#ifndef IZS64_CAMERA_H
#define IZS64_CAMERA_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Camera capture and image pipeline. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_camera_enumerate(izs_data_buffer* out_cameras);
izs_status_t izs_camera_open(uint64_t camera_id, uint32_t access_flags, izs_camera_t* out_camera);
izs_status_t izs_camera_get_capabilities(izs_camera_t camera, izs_data_buffer* out_caps);
izs_status_t izs_camera_set_controls(izs_camera_t camera, const izs_camera_controls* controls);
izs_status_t izs_camera_capture_start(izs_camera_t camera, const izs_camera_capture_config* config);
izs_status_t izs_camera_capture_next(izs_camera_t camera, uint64_t timeout_ns, izs_data_buffer* out_frame);
izs_status_t izs_camera_capture_stop(izs_camera_t camera);
izs_status_t izs_camera_close(izs_camera_t camera);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_CAMERA_H */
