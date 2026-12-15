#ifndef IZS64_SPEECH_H
#define IZS64_SPEECH_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Speech Framework. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_speech_engine_enumerate(izs_data_buffer* out_engines);
izs_status_t izs_speech_recognizer_create(const void* config, uint64_t size, uint64_t* out_recognizer);
izs_status_t izs_speech_recognizer_destroy(uint64_t recognizer);
izs_status_t izs_speech_recognizer_start(uint64_t recognizer, uint64_t* out_session);
izs_status_t izs_speech_recognizer_push_audio(uint64_t session, const void* pcm, uint64_t size);
izs_status_t izs_speech_recognizer_get_result(uint64_t session, izs_data_buffer* out_result);
izs_status_t izs_speech_recognizer_stop(uint64_t session);
izs_status_t izs_speech_synthesizer_create(const void* config, uint64_t size, uint64_t* out_synth);
izs_status_t izs_speech_synthesizer_speak(uint64_t synth, const char* text, uint64_t* out_job);
izs_status_t izs_speech_synthesizer_get_audio(uint64_t job, izs_data_buffer* out_audio);
izs_status_t izs_speech_voice_list(izs_data_buffer* out_voices);
izs_status_t izs_speech_privacy_mode_set(uint32_t mode);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_SPEECH_H */
