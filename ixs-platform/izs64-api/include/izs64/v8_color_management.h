#ifndef IZS64_V8_COLOR_MANAGEMENT_H
#define IZS64_V8_COLOR_MANAGEMENT_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Color Management. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_color_management_v8_create_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_destroy_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_load_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_save_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_get_profile_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_enumerate_profiles(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_validate_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_convert_pixels(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_transform_image(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_get_intent(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_set_intent(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_get_display_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_set_display_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_get_device_link(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_create_proof(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_apply_proof(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_measure_delta_e(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_calibrate_device(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_watch_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_color_management_v8_unwatch_profile(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_COLOR_MANAGEMENT_H */
