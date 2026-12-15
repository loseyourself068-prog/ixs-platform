#ifndef IZS64_V8_WINDOW_COMPOSITION_H
#define IZS64_V8_WINDOW_COMPOSITION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Window Composition. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_window_composition_v8_create_surface(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_destroy_surface(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_attach_surface(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_detach_surface(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_set_transform(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_get_transform(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_set_opacity(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_get_opacity(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_set_clip_region(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_get_clip_region(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_set_z_order(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_get_z_order(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_set_blend_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_get_blend_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_set_damage_region(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_present_frame(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_get_frame_stats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_set_color_space(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_watch_surface(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_composition_v8_unwatch_surface(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_WINDOW_COMPOSITION_H */
