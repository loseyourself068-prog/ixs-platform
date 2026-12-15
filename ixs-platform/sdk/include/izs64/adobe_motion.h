#ifndef IZS64_ADOBE_MOTION_H
#define IZS64_ADOBE_MOTION_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Compositing, motion graphics, keyframes, expressions, tracking, rotoscoping, character rigs and animation rendering. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_motion_composition_t;
typedef uint64_t izs_adobe_motion_layer_t;
typedef uint64_t izs_adobe_motion_property_t;
typedef uint64_t izs_adobe_motion_keyframe_t;
typedef uint64_t izs_adobe_motion_tracker_t;
typedef uint64_t izs_adobe_motion_rig_t;
typedef uint64_t izs_adobe_motion_render_job_t;


izs_status_t izs_adobe_motion_motion_composition_create(uint32_t width, uint32_t height, uint32_t fps_num, uint32_t fps_den, int64_t duration, izs_adobe_motion_composition_t* out_comp);
izs_status_t izs_adobe_motion_motion_composition_open(const char* path, izs_adobe_motion_composition_t* out_comp);
izs_status_t izs_adobe_motion_motion_composition_save(izs_adobe_motion_composition_t comp, const char* path);
izs_status_t izs_adobe_motion_motion_composition_close(izs_adobe_motion_composition_t comp);
izs_status_t izs_adobe_motion_motion_layer_create(izs_adobe_motion_composition_t comp, uint32_t layer_type, const char* name, izs_adobe_motion_layer_t* out_layer);
izs_status_t izs_adobe_motion_motion_layer_duplicate(izs_adobe_motion_layer_t layer, izs_adobe_motion_layer_t* out_layer);
izs_status_t izs_adobe_motion_motion_layer_set_parent(izs_adobe_motion_layer_t child, izs_adobe_motion_layer_t parent);
izs_status_t izs_adobe_motion_motion_layer_set_blend_mode(izs_adobe_motion_layer_t layer, uint32_t mode);
izs_status_t izs_adobe_motion_motion_layer_set_3d(izs_adobe_motion_layer_t layer, uint32_t enabled);
izs_status_t izs_adobe_motion_motion_property_get(izs_adobe_motion_layer_t layer, uint32_t property_id, izs_data_buffer* out_value);
izs_status_t izs_adobe_motion_motion_property_set(izs_adobe_motion_layer_t layer, uint32_t property_id, const izs_data_buffer* value);
izs_status_t izs_adobe_motion_motion_keyframe_add(izs_adobe_motion_layer_t layer, uint32_t property_id, int64_t tick, const izs_data_buffer* value, izs_adobe_motion_keyframe_t* out_keyframe);
izs_status_t izs_adobe_motion_motion_keyframe_remove(izs_adobe_motion_keyframe_t keyframe);
izs_status_t izs_adobe_motion_motion_keyframe_set_interpolation(izs_adobe_motion_keyframe_t keyframe, uint32_t interpolation);
izs_status_t izs_adobe_motion_motion_expression_set(izs_adobe_motion_layer_t layer, uint32_t property_id, const char* expression, uint32_t language);
izs_status_t izs_adobe_motion_motion_expression_validate(const char* expression, izs_data_buffer* out_diagnostics);
izs_status_t izs_adobe_motion_motion_effect_apply(izs_adobe_motion_layer_t layer, uint32_t effect_id, const izs_data_buffer* parameters);
izs_status_t izs_adobe_motion_motion_mask_create(izs_adobe_motion_layer_t layer, uint32_t mask_mode, uint64_t* out_mask);
izs_status_t izs_adobe_motion_motion_mask_set_path(uint64_t mask, const izs_data_buffer* path_data);
izs_status_t izs_adobe_motion_motion_track_analyze(izs_adobe_motion_composition_t comp, uint64_t footage_id, const izs_data_buffer* settings, izs_adobe_motion_tracker_t* out_tracker);
izs_status_t izs_adobe_motion_motion_track_apply(izs_adobe_motion_tracker_t tracker, izs_adobe_motion_layer_t target);
izs_status_t izs_adobe_motion_motion_roto_brush_refine(izs_adobe_motion_layer_t layer, const izs_data_buffer* strokes, izs_adobe_job_t* out_job);
izs_status_t izs_adobe_motion_motion_character_rig_create(izs_adobe_motion_composition_t comp, izs_adobe_motion_rig_t* out_rig);
izs_status_t izs_adobe_motion_motion_character_bind_parameter(izs_adobe_motion_rig_t rig, const char* parameter, uint64_t source_id);
izs_status_t izs_adobe_motion_motion_lipsync_analyze(izs_adobe_motion_rig_t rig, const char* audio_path, izs_adobe_job_t* out_job);
izs_status_t izs_adobe_motion_motion_render_submit(izs_adobe_motion_composition_t comp, const char* preset_id, const char* output_path, izs_adobe_motion_render_job_t* out_job);
izs_status_t izs_adobe_motion_motion_render_cancel(izs_adobe_motion_render_job_t job);
izs_status_t izs_adobe_motion_motion_render_get_status(izs_adobe_motion_render_job_t job, izs_data_buffer* out_status);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_MOTION_H */
