#ifndef IZS64_ADOBE_VIDEO_H
#define IZS64_ADOBE_VIDEO_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Non-linear video editing, projects, sequences, tracks, clips, transitions, effects, captions and encoding handoff. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_video_project_t;
typedef uint64_t izs_adobe_video_sequence_t;
typedef uint64_t izs_adobe_video_track_t;
typedef uint64_t izs_adobe_video_clip_t;
typedef uint64_t izs_adobe_video_transition_t;
typedef uint64_t izs_adobe_video_marker_t;
typedef uint64_t izs_adobe_video_export_job_t;


izs_status_t izs_adobe_video_video_project_create(izs_adobe_video_project_t* out_project);
izs_status_t izs_adobe_video_video_project_open(const char* path, izs_adobe_video_project_t* out_project);
izs_status_t izs_adobe_video_video_project_save(izs_adobe_video_project_t project, const char* path);
izs_status_t izs_adobe_video_video_project_close(izs_adobe_video_project_t project);
izs_status_t izs_adobe_video_video_project_import_media(izs_adobe_video_project_t project, const char* media_path, uint64_t* out_asset_id);
izs_status_t izs_adobe_video_video_sequence_create(izs_adobe_video_project_t project, uint32_t width, uint32_t height, uint32_t fps_num, uint32_t fps_den, izs_adobe_video_sequence_t* out_sequence);
izs_status_t izs_adobe_video_video_sequence_set_color_pipeline(izs_adobe_video_sequence_t sequence, uint32_t color_pipeline);
izs_status_t izs_adobe_video_video_sequence_get_duration(izs_adobe_video_sequence_t sequence, int64_t* out_ticks);
izs_status_t izs_adobe_video_video_track_create(izs_adobe_video_sequence_t sequence, uint32_t track_type, izs_adobe_video_track_t* out_track);
izs_status_t izs_adobe_video_video_track_set_mute(izs_adobe_video_track_t track, uint32_t muted);
izs_status_t izs_adobe_video_video_track_set_lock(izs_adobe_video_track_t track, uint32_t locked);
izs_status_t izs_adobe_video_video_clip_insert(izs_adobe_video_track_t track, uint64_t asset_id, int64_t timeline_in, int64_t source_in, int64_t duration, izs_adobe_video_clip_t* out_clip);
izs_status_t izs_adobe_video_video_clip_trim(izs_adobe_video_clip_t clip, int64_t new_source_in, int64_t new_duration);
izs_status_t izs_adobe_video_video_clip_move(izs_adobe_video_clip_t clip, int64_t new_timeline_in);
izs_status_t izs_adobe_video_video_clip_split(izs_adobe_video_clip_t clip, int64_t split_tick, izs_adobe_video_clip_t* out_right_clip);
izs_status_t izs_adobe_video_video_clip_set_speed(izs_adobe_video_clip_t clip, double speed);
izs_status_t izs_adobe_video_video_clip_set_transform(izs_adobe_video_clip_t clip, const double transform[9]);
izs_status_t izs_adobe_video_video_clip_set_audio_gain(izs_adobe_video_clip_t clip, float gain_db);
izs_status_t izs_adobe_video_video_transition_create(izs_adobe_video_sequence_t sequence, uint32_t transition_type, izs_adobe_video_transition_t* out_transition);
izs_status_t izs_adobe_video_video_transition_attach(izs_adobe_video_transition_t transition, izs_adobe_video_clip_t left, izs_adobe_video_clip_t right, int64_t duration);
izs_status_t izs_adobe_video_video_marker_create(izs_adobe_video_sequence_t sequence, int64_t tick, const char* label, izs_adobe_video_marker_t* out_marker);
izs_status_t izs_adobe_video_video_marker_delete(izs_adobe_video_marker_t marker);
izs_status_t izs_adobe_video_video_caption_import(izs_adobe_video_sequence_t sequence, const char* path, uint32_t format);
izs_status_t izs_adobe_video_video_caption_export(izs_adobe_video_sequence_t sequence, const char* path, uint32_t format);
izs_status_t izs_adobe_video_video_render_preview(izs_adobe_video_sequence_t sequence, int64_t tick, uint32_t quality, izs_data_buffer* out_frame);
izs_status_t izs_adobe_video_video_export_submit(izs_adobe_video_sequence_t sequence, const char* preset_id, const char* output_path, izs_adobe_video_export_job_t* out_job);
izs_status_t izs_adobe_video_video_export_cancel(izs_adobe_video_export_job_t job);
izs_status_t izs_adobe_video_video_export_get_progress(izs_adobe_video_export_job_t job, uint32_t* out_percent);
izs_status_t izs_adobe_video_video_export_get_report(izs_adobe_video_export_job_t job, izs_data_buffer* out_report);
izs_status_t izs_adobe_video_video_proxy_generate(izs_adobe_video_project_t project, uint64_t asset_id, const char* preset_id, uint64_t* out_job_id);
izs_status_t izs_adobe_video_video_audio_waveform(uint64_t asset_id, uint32_t channel, izs_data_buffer* out_waveform);
izs_status_t izs_adobe_video_video_media_probe(const char* path, izs_data_buffer* out_metadata);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_VIDEO_H */
