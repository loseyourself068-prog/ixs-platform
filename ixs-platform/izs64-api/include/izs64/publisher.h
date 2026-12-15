#ifndef IZS64_PUBLISHER_H
#define IZS64_PUBLISHER_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Desktop Publishing API: public ABI declarations only; services require separate implementations. */
#include <stddef.h>
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_pub_project_t;
typedef uint64_t izs_pub_page_t;
typedef uint64_t izs_pub_spread_t;
typedef uint64_t izs_pub_master_t;
typedef uint64_t izs_pub_asset_t;
typedef uint64_t izs_pub_frame_t;
typedef uint64_t izs_pub_color_profile_t;
typedef uint64_t izs_pub_preflight_t;
typedef uint64_t izs_pub_export_job_t;
typedef uint64_t izs_pub_layer_t;

typedef struct izs_pub_measure { double value; uint32_t unit; uint32_t reserved; } izs_pub_measure;
typedef struct izs_pub_page_geometry { uint32_t struct_size, orientation, page_kind, flags; double width_pt, height_pt, bleed_top_pt, bleed_right_pt, bleed_bottom_pt, bleed_left_pt; double slug_pt; } izs_pub_page_geometry;
typedef struct izs_pub_grid { uint32_t struct_size, columns, rows, flags; double gutter_pt, baseline_pt, margin_top_pt, margin_right_pt, margin_bottom_pt, margin_left_pt; } izs_pub_grid;
typedef struct izs_pub_color { uint32_t model, flags; double c1,c2,c3,c4,alpha; } izs_pub_color;
typedef struct izs_pub_preflight_issue { uint32_t struct_size, severity, rule_id, page_index; uint64_t object_id; char message[256]; } izs_pub_preflight_issue;
typedef struct izs_pub_export_options { uint32_t struct_size, format, flags, dpi; uint32_t color_mode, embed_fonts, include_bleed, crop_marks; const char *output_path; } izs_pub_export_options;

/* Project, document and page management (14). */
izs_status_t izs_pub_project_create(const char *title, izs_pub_project_t *out_project);
izs_status_t izs_pub_project_open(const char *path, izs_pub_project_t *out_project);
izs_status_t izs_pub_project_save(izs_pub_project_t project, const char *path);
izs_status_t izs_pub_project_close(izs_pub_project_t project);
izs_status_t izs_pub_project_get_page_count(izs_pub_project_t project, size_t *out_count);
izs_status_t izs_pub_page_create(izs_pub_project_t project, const izs_pub_page_geometry *geometry, izs_pub_page_t *out_page);
izs_status_t izs_pub_page_duplicate(izs_pub_page_t page, izs_pub_page_t *out_page);
izs_status_t izs_pub_page_delete(izs_pub_page_t page);
izs_status_t izs_pub_page_reorder(izs_pub_page_t page, size_t new_index);
izs_status_t izs_pub_page_get_geometry(izs_pub_page_t page, izs_pub_page_geometry *out_geometry);
izs_status_t izs_pub_page_set_geometry(izs_pub_page_t page, const izs_pub_page_geometry *geometry);
izs_status_t izs_pub_page_set_background(izs_pub_page_t page, const izs_pub_color *color);
izs_status_t izs_pub_page_set_numbering(izs_pub_project_t project, uint32_t style, uint32_t start);
izs_status_t izs_pub_page_get_index(izs_pub_page_t page, size_t *out_index);

/* Layout grids, guides and master pages (13). */
izs_status_t izs_pub_grid_set(izs_pub_page_t page, const izs_pub_grid *grid);
izs_status_t izs_pub_grid_get(izs_pub_page_t page, izs_pub_grid *out_grid);
izs_status_t izs_pub_guide_add(izs_pub_page_t page, uint32_t axis, double position_pt, uint64_t *out_id);
izs_status_t izs_pub_guide_remove(izs_pub_page_t page, uint64_t guide_id);
izs_status_t izs_pub_guide_lock_all(izs_pub_page_t page, uint8_t locked);
izs_status_t izs_pub_spread_create(izs_pub_project_t project, izs_pub_spread_t *out_spread);
izs_status_t izs_pub_spread_add_page(izs_pub_spread_t spread, izs_pub_page_t page);
izs_status_t izs_pub_spread_set_binding(izs_pub_spread_t spread, uint32_t binding);
izs_status_t izs_pub_master_create(izs_pub_project_t project, izs_pub_master_t *out_master);
izs_status_t izs_pub_master_apply(izs_pub_page_t page, izs_pub_master_t master);
izs_status_t izs_pub_master_detach(izs_pub_page_t page);
izs_status_t izs_pub_master_set_running_header(izs_pub_master_t master, const char *text);
izs_status_t izs_pub_master_set_running_footer(izs_pub_master_t master, const char *text);

/* Frames, text flow and typography (14). */
izs_status_t izs_pub_frame_create(izs_pub_page_t page, uint32_t frame_kind, izs_pub_frame_t *out_frame);
izs_status_t izs_pub_frame_set_bounds(izs_pub_frame_t frame, double x, double y, double width, double height);
izs_status_t izs_pub_frame_get_bounds(izs_pub_frame_t frame, double *x, double *y, double *width, double *height);
izs_status_t izs_pub_frame_link_text(izs_pub_frame_t source, izs_pub_frame_t target);
izs_status_t izs_pub_frame_unlink_text(izs_pub_frame_t frame);
izs_status_t izs_pub_frame_set_inset(izs_pub_frame_t frame, double top, double right, double bottom, double left);
izs_status_t izs_pub_text_set(izs_pub_frame_t frame, const char *utf8, size_t length);
izs_status_t izs_pub_text_get(izs_pub_frame_t frame, izs_data_buffer *out_text);
izs_status_t izs_pub_text_set_columns(izs_pub_frame_t frame, uint32_t columns, double gutter_pt);
izs_status_t izs_pub_text_set_hyphenation(izs_pub_frame_t frame, const char *locale, uint8_t enabled);
izs_status_t izs_pub_text_set_drop_cap(izs_pub_frame_t frame, uint32_t lines, uint32_t characters);
izs_status_t izs_pub_text_set_baseline_grid(izs_pub_frame_t frame, uint8_t enabled);
izs_status_t izs_pub_text_check_overflow(izs_pub_frame_t frame, uint8_t *out_overflow);
izs_status_t izs_pub_text_get_glyph_bounds(izs_pub_frame_t frame, size_t character_index, double *x, double *y, double *w, double *h);

/* Color management, images, vector assets and layers (14). */
izs_status_t izs_pub_color_profile_load(const char *path, izs_pub_color_profile_t *out_profile);
izs_status_t izs_pub_color_profile_assign(izs_pub_project_t project, izs_pub_color_profile_t profile);
izs_status_t izs_pub_color_convert(izs_pub_color_profile_t source, izs_pub_color_profile_t target, const izs_pub_color *input, izs_pub_color *output);
izs_status_t izs_pub_asset_import(izs_pub_project_t project, const char *path, uint32_t flags, izs_pub_asset_t *out_asset);
izs_status_t izs_pub_asset_link(izs_pub_project_t project, const char *path, izs_pub_asset_t *out_asset);
izs_status_t izs_pub_asset_embed(izs_pub_asset_t asset);
izs_status_t izs_pub_asset_get_resolution(izs_pub_asset_t asset, uint32_t *width, uint32_t *height);
izs_status_t izs_pub_asset_set_crop(izs_pub_asset_t asset, double x, double y, double width, double height);
izs_status_t izs_pub_asset_set_wrap(izs_pub_asset_t asset, uint32_t mode, double offset_pt);
izs_status_t izs_pub_vector_import_svg(izs_pub_project_t project, const void *bytes, size_t size, izs_pub_asset_t *out_asset);
izs_status_t izs_pub_layer_create(izs_pub_page_t page, const char *name, izs_pub_layer_t *out_layer);
izs_status_t izs_pub_layer_set_visible(izs_pub_layer_t layer, uint8_t visible);
izs_status_t izs_pub_layer_set_locked(izs_pub_layer_t layer, uint8_t locked);
izs_status_t izs_pub_layer_reorder(izs_pub_layer_t layer, size_t index);

/* Print production, preflight and export (15). */
izs_status_t izs_pub_preflight_run(izs_pub_project_t project, uint32_t profile, izs_pub_preflight_t *out_report);
izs_status_t izs_pub_preflight_issue_count(izs_pub_preflight_t report, size_t *out_count);
izs_status_t izs_pub_preflight_issue_get(izs_pub_preflight_t report, size_t index, izs_pub_preflight_issue *out_issue);
izs_status_t izs_pub_preflight_close(izs_pub_preflight_t report);
izs_status_t izs_pub_export_pdf(izs_pub_project_t project, const izs_pub_export_options *options, izs_pub_export_job_t *out_job);
izs_status_t izs_pub_export_pdfx(izs_pub_project_t project, uint32_t pdfx_version, const izs_pub_export_options *options, izs_pub_export_job_t *out_job);
izs_status_t izs_pub_export_svg(izs_pub_page_t page, const char *path, uint32_t flags);
izs_status_t izs_pub_export_png(izs_pub_page_t page, const char *path, uint32_t dpi);
izs_status_t izs_pub_export_package(izs_pub_project_t project, const char *path, uint32_t flags);
izs_status_t izs_pub_export_job_status(izs_pub_export_job_t job, uint32_t *out_state, uint32_t *out_progress);
izs_status_t izs_pub_export_job_cancel(izs_pub_export_job_t job);
izs_status_t izs_pub_export_job_close(izs_pub_export_job_t job);
izs_status_t izs_pub_set_overprint_preview(izs_pub_project_t project, uint8_t enabled);
izs_status_t izs_pub_set_trapping(izs_pub_project_t project, double trap_width_pt);
izs_status_t izs_pub_set_rich_black(izs_pub_project_t project, const izs_pub_color *color);

#ifdef __cplusplus
}
#endif

#endif /* IZS64_PUBLISHER_H */
