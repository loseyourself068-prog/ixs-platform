#ifndef IZS64_AUDIO_H
#define IZS64_AUDIO_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Audio device and signal processing. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_audio_device_enumerate(izs_data_buffer* out_devices);
izs_status_t izs_audio_stream_open(const izs_audio_stream_config* config, izs_audio_stream_t* out_stream);
izs_status_t izs_audio_stream_start(izs_audio_stream_t stream);
izs_status_t izs_audio_stream_stop(izs_audio_stream_t stream);
izs_status_t izs_audio_stream_write(izs_audio_stream_t stream, const void* samples, uint64_t bytes, uint64_t timeout_ns);
izs_status_t izs_audio_stream_read(izs_audio_stream_t stream, izs_data_buffer* out_samples, uint64_t timeout_ns);
izs_status_t izs_audio_route_set(izs_audio_stream_t stream, uint64_t device_id);
izs_status_t izs_audio_spatial_configure(izs_audio_stream_t stream, const izs_audio_spatial_config* config);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_AUDIO_H */
