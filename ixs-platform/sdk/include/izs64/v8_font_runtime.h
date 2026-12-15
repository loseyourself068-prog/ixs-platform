#ifndef IZS64_V8_FONT_RUNTIME_H
#define IZS64_V8_FONT_RUNTIME_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Font Runtime. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_font_runtime_v8_enumerate_families(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_get_family_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_match_font(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_load_face(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_unload_face(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_get_metrics(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_shape_text(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_measure_text(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_rasterize_glyph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_get_variations(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_set_variations(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_list_features(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_resolve_fallback(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_register_private_font(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_unregister_private_font(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_get_coverage(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_get_licenses(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_clear_cache(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_watch_fonts(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_font_runtime_v8_unwatch_fonts(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_FONT_RUNTIME_H */
