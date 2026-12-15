#ifndef IZS64_V8_MEDIA_TRANSCODE_H
#define IZS64_V8_MEDIA_TRANSCODE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Media Transcode. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_media_transcode_v8_create_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_destroy_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_configure_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_validate_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_start_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_pause_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_resume_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_cancel_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_get_job_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_get_job_progress(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_get_job_result(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_enumerate_presets(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_get_preset_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_set_output_target(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_get_output_target(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_estimate_output(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_get_codec_support(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_get_transcode_stats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_watch_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_transcode_v8_unwatch_job(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_MEDIA_TRANSCODE_H */
