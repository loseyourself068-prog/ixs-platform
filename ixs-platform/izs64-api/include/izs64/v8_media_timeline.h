#ifndef IZS64_V8_MEDIA_TIMELINE_H
#define IZS64_V8_MEDIA_TIMELINE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Media Timeline. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_media_timeline_v8_create_timeline(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_destroy_timeline(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_get_timeline(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_add_track(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_remove_track(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_get_track(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_set_track_order(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_get_track_order(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_add_clip(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_remove_clip(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_move_clip(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_trim_clip(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_split_clip(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_join_clips(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_set_marker(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_remove_marker(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_enumerate_markers(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_render_range(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_watch_timeline(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_media_timeline_v8_unwatch_timeline(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_MEDIA_TIMELINE_H */
