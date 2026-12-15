#ifndef IZS64_ADOBE_AUDIO_H
#define IZS64_ADOBE_AUDIO_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Digital audio workstations, multitrack sessions, waveforms, mixing, routing, effects, automation and loudness analysis. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_audio_session_t;
typedef uint64_t izs_adobe_audio_track_t;
typedef uint64_t izs_adobe_audio_clip_t;
typedef uint64_t izs_adobe_audio_bus_t;
typedef uint64_t izs_adobe_audio_effect_t;
typedef uint64_t izs_adobe_audio_automation_t;

izs_status_t izs_adobe_audio_audio_session_create(uint32_t sample_rate, uint32_t channel_count, izs_adobe_audio_session_t* out_session);
izs_status_t izs_adobe_audio_audio_session_open(const char* path, izs_adobe_audio_session_t* out_session);
izs_status_t izs_adobe_audio_audio_session_save(izs_adobe_audio_session_t session, const char* path);
izs_status_t izs_adobe_audio_audio_session_close(izs_adobe_audio_session_t session);
izs_status_t izs_adobe_audio_audio_track_create(izs_adobe_audio_session_t session, uint32_t track_type, izs_adobe_audio_track_t* out_track);
izs_status_t izs_adobe_audio_audio_track_set_pan(izs_adobe_audio_track_t track, float pan);
izs_status_t izs_adobe_audio_audio_track_set_gain(izs_adobe_audio_track_t track, float gain_db);
izs_status_t izs_adobe_audio_audio_track_set_solo(izs_adobe_audio_track_t track, uint32_t enabled);
izs_status_t izs_adobe_audio_audio_track_set_mute(izs_adobe_audio_track_t track, uint32_t enabled);
izs_status_t izs_adobe_audio_audio_clip_import(izs_adobe_audio_session_t session, izs_adobe_audio_track_t track, const char* path, izs_adobe_audio_clip_t* out_clip);
izs_status_t izs_adobe_audio_audio_clip_trim(izs_adobe_audio_clip_t clip, int64_t start_sample, int64_t end_sample);
izs_status_t izs_adobe_audio_audio_clip_move(izs_adobe_audio_clip_t clip, int64_t timeline_sample);
izs_status_t izs_adobe_audio_audio_clip_split(izs_adobe_audio_clip_t clip, int64_t sample, izs_adobe_audio_clip_t* out_right);
izs_status_t izs_adobe_audio_audio_bus_create(izs_adobe_audio_session_t session, const char* name, izs_adobe_audio_bus_t* out_bus);
izs_status_t izs_adobe_audio_audio_bus_route_track(izs_adobe_audio_track_t track, izs_adobe_audio_bus_t bus);
izs_status_t izs_adobe_audio_audio_effect_insert(uint64_t channel_handle, uint32_t effect_id, izs_adobe_audio_effect_t* out_effect);
izs_status_t izs_adobe_audio_audio_effect_set_parameter(izs_adobe_audio_effect_t effect, uint32_t parameter_id, double value);
izs_status_t izs_adobe_audio_audio_effect_bypass(izs_adobe_audio_effect_t effect, uint32_t bypass);
izs_status_t izs_adobe_audio_audio_automation_create(uint64_t target_handle, uint32_t parameter_id, izs_adobe_audio_automation_t* out_automation);
izs_status_t izs_adobe_audio_audio_automation_add_point(izs_adobe_audio_automation_t automation, int64_t sample, double value);
izs_status_t izs_adobe_audio_audio_render_mixdown(izs_adobe_audio_session_t session, const char* path, uint32_t format, izs_adobe_job_t* out_job);
izs_status_t izs_adobe_audio_audio_analyze_loudness(const char* path, izs_data_buffer* out_measurements);
izs_status_t izs_adobe_audio_audio_analyze_spectrum(const char* path, uint32_t fft_size, izs_data_buffer* out_spectrum);
izs_status_t izs_adobe_audio_audio_noise_profile_capture(izs_adobe_audio_session_t session, uint64_t selection_id);
izs_status_t izs_adobe_audio_audio_noise_reduction_apply(izs_adobe_audio_session_t session, uint64_t selection_id, const izs_data_buffer* settings);
izs_status_t izs_adobe_audio_audio_time_stretch(izs_adobe_audio_clip_t clip, double ratio, uint32_t preserve_pitch);
izs_status_t izs_adobe_audio_audio_pitch_shift(izs_adobe_audio_clip_t clip, double semitones, uint32_t preserve_formants);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_AUDIO_H */
