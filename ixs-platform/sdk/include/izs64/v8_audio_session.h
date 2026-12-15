#ifndef IZS64_V8_AUDIO_SESSION_H
#define IZS64_V8_AUDIO_SESSION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Audio Session. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_audio_session_v8_create_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_destroy_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_get_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_enumerate_sessions(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_set_category(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_get_category(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_set_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_get_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_set_route(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_get_route(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_set_ducking_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_get_ducking_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_set_focus_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_get_focus_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_set_spatial_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_get_spatial_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_watch_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_unwatch_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_export_session_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audio_session_v8_get_session_stats(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_AUDIO_SESSION_H */
