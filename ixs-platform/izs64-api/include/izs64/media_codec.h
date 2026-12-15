#ifndef IZS64_MEDIA_CODEC_H
#define IZS64_MEDIA_CODEC_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Media Codec Framework: Codec capability discovery, format negotiation, bounded decode/encode sessions and frame queues. */
/* ABI declarations only. Implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_media_codec_codec_enumerate(uint32_t media_kind, izs_data_buffer* out_codecs);
izs_status_t izs_media_codec_codec_open(const char* codec_id, uint32_t direction, uint64_t* out_session);
izs_status_t izs_media_codec_codec_close(uint64_t session);
izs_status_t izs_media_codec_codec_set_input_format(uint64_t session, const izs_data_buffer* format);
izs_status_t izs_media_codec_codec_set_output_format(uint64_t session, const izs_data_buffer* format);
izs_status_t izs_media_codec_codec_submit_packet(uint64_t session, const izs_data_buffer* packet, uint64_t* out_token);
izs_status_t izs_media_codec_codec_receive_frame(uint64_t session, izs_data_buffer* out_frame);
izs_status_t izs_media_codec_codec_submit_frame(uint64_t session, const izs_data_buffer* frame, uint64_t* out_token);
izs_status_t izs_media_codec_codec_receive_packet(uint64_t session, izs_data_buffer* out_packet);
izs_status_t izs_media_codec_codec_drain(uint64_t session);
izs_status_t izs_media_codec_codec_flush(uint64_t session);
izs_status_t izs_media_codec_codec_get_statistics(uint64_t session, izs_data_buffer* out_statistics);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_MEDIA_CODEC_H */
