#ifndef IZS64_V8_AUDIO_DEVICES_H
#define IZS64_V8_AUDIO_DEVICES_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Audio Devices. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_audio_devices_v8_enumerate_endpoints(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_get_endpoint_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_open_endpoint(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_close_endpoint(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_get_format_list(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_set_format(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_get_current_format(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_get_latency(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_set_latency_target(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_get_buffer_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_set_buffer_size(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_get_clock_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_synchronize_endpoints(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_get_channel_map(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_set_channel_map(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_get_volume_curve(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_set_volume_curve(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_watch_endpoints(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_unwatch_endpoints(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_devices_v8_recover_endpoint(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_AUDIO_DEVICES_H */
