#ifndef IZS64_BROADCAST_H
#define IZS64_BROADCAST_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Broadcasting and live media transport. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_broadcast_session_create(const izs_broadcast_config* config, izs_broadcast_session_t* out_session);
izs_status_t izs_broadcast_input_add(izs_broadcast_session_t session, const izs_broadcast_input* input);
izs_status_t izs_broadcast_output_add(izs_broadcast_session_t session, const izs_broadcast_output* output);
izs_status_t izs_broadcast_scene_set_active(izs_broadcast_session_t session, uint64_t scene_id);
izs_status_t izs_broadcast_stream_start(izs_broadcast_session_t session);
izs_status_t izs_broadcast_stream_stop(izs_broadcast_session_t session);
izs_status_t izs_broadcast_session_get_stats(izs_broadcast_session_t session, izs_data_buffer* out_stats);
izs_status_t izs_broadcast_session_destroy(izs_broadcast_session_t session);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_BROADCAST_H */
