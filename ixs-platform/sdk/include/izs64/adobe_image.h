#ifndef IZS64_ADOBE_IMAGE_H
#define IZS64_ADOBE_IMAGE_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Raster imaging, RAW development, image documents, layers, masks, selections, brushes, filters and export. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_image_document_t;
typedef uint64_t izs_adobe_image_layer_t;
typedef uint64_t izs_adobe_image_mask_t;
typedef uint64_t izs_adobe_image_selection_t;
typedef uint64_t izs_adobe_image_brush_t;
typedef uint64_t izs_adobe_image_filter_t;
typedef uint64_t izs_adobe_image_pixel_buffer_t;
typedef uint64_t izs_adobe_image_raw_session_t;

izs_status_t izs_adobe_image_image_document_create(izs_adobe_image_document_t* out_document, uint32_t width, uint32_t height, uint32_t color_space, uint32_t bit_depth);
izs_status_t izs_adobe_image_image_document_open(const char* path, izs_adobe_image_document_t* out_document);
izs_status_t izs_adobe_image_image_document_save(izs_adobe_image_document_t document, const char* path, uint32_t format);
izs_status_t izs_adobe_image_image_document_close(izs_adobe_image_document_t document);
izs_status_t izs_adobe_image_image_document_get_info(izs_adobe_image_document_t document, izs_data_buffer* out_info);
izs_status_t izs_adobe_image_image_document_set_resolution(izs_adobe_image_document_t document, double x_dpi, double y_dpi);
izs_status_t izs_adobe_image_image_document_set_profile(izs_adobe_image_document_t document, const char* profile_id);
izs_status_t izs_adobe_image_image_layer_create(izs_adobe_image_document_t document, const char* name, izs_adobe_image_layer_t* out_layer);
izs_status_t izs_adobe_image_image_layer_duplicate(izs_adobe_image_layer_t layer, izs_adobe_image_layer_t* out_layer);
izs_status_t izs_adobe_image_image_layer_delete(izs_adobe_image_layer_t layer);
izs_status_t izs_adobe_image_image_layer_reorder(izs_adobe_image_layer_t layer, uint32_t new_index);
izs_status_t izs_adobe_image_image_layer_set_opacity(izs_adobe_image_layer_t layer, float opacity);
izs_status_t izs_adobe_image_image_layer_set_blend_mode(izs_adobe_image_layer_t layer, uint32_t blend_mode);
izs_status_t izs_adobe_image_image_layer_transform(izs_adobe_image_layer_t layer, const double matrix_3x3[9]);
izs_status_t izs_adobe_image_image_layer_merge_down(izs_adobe_image_layer_t layer);
izs_status_t izs_adobe_image_image_layer_get_bounds(izs_adobe_image_layer_t layer, double out_bounds[4]);
izs_status_t izs_adobe_image_image_mask_create(izs_adobe_image_layer_t layer, uint32_t mask_type, izs_adobe_image_mask_t* out_mask);
izs_status_t izs_adobe_image_image_mask_invert(izs_adobe_image_mask_t mask);
izs_status_t izs_adobe_image_image_mask_apply(izs_adobe_image_mask_t mask);
izs_status_t izs_adobe_image_image_mask_set_density(izs_adobe_image_mask_t mask, float density);
izs_status_t izs_adobe_image_image_selection_create(izs_adobe_image_document_t document, izs_adobe_image_selection_t* out_selection);
izs_status_t izs_adobe_image_image_selection_feather(izs_adobe_image_selection_t selection, float radius);
izs_status_t izs_adobe_image_image_selection_invert(izs_adobe_image_selection_t selection);
izs_status_t izs_adobe_image_image_selection_to_mask(izs_adobe_image_selection_t selection, izs_adobe_image_layer_t layer, izs_adobe_image_mask_t* out_mask);
izs_status_t izs_adobe_image_image_brush_create(izs_adobe_image_document_t document, izs_adobe_image_brush_t* out_brush);
izs_status_t izs_adobe_image_image_brush_set_dynamics(izs_adobe_image_brush_t brush, const izs_data_buffer* dynamics);
izs_status_t izs_adobe_image_image_filter_apply(izs_adobe_image_layer_t layer, uint32_t filter_id, const izs_data_buffer* parameters);
izs_status_t izs_adobe_image_image_filter_preview(izs_adobe_image_layer_t layer, uint32_t filter_id, const izs_data_buffer* parameters, izs_adobe_image_pixel_buffer_t* out_preview);
izs_status_t izs_adobe_image_image_pixel_buffer_read(izs_adobe_image_document_t document, uint32_t x, uint32_t y, uint32_t width, uint32_t height, izs_adobe_image_pixel_buffer_t* out_buffer);
izs_status_t izs_adobe_image_image_pixel_buffer_write(izs_adobe_image_document_t document, uint32_t x, uint32_t y, izs_adobe_image_pixel_buffer_t buffer);
izs_status_t izs_adobe_image_image_raw_open(const char* path, izs_adobe_image_raw_session_t* out_session);
izs_status_t izs_adobe_image_image_raw_develop(izs_adobe_image_raw_session_t session, const izs_data_buffer* develop_settings, izs_adobe_image_document_t* out_document);
izs_status_t izs_adobe_image_image_export(izs_adobe_image_document_t document, const char* path, uint32_t format, const izs_data_buffer* options);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_IMAGE_H */
