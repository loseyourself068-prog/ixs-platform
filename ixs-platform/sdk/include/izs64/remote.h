#ifndef IZS64_REMOTE_H
#define IZS64_REMOTE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Remote sessions, secure display streaming and input forwarding. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_remote_handle_t;

izs_status_t izs_remote_remote_session_create(const izs_data_buffer* config, uint64_t* out_session);
izs_status_t izs_remote_remote_session_connect(uint64_t session);
izs_status_t izs_remote_remote_session_disconnect(uint64_t session);
izs_status_t izs_remote_remote_session_get_state(uint64_t session, izs_data_buffer* out_state);
izs_status_t izs_remote_remote_session_set_permissions(uint64_t session, uint64_t permission_mask);
izs_status_t izs_remote_remote_session_send_input(uint64_t session, const izs_data_buffer* input_events);
izs_status_t izs_remote_remote_session_receive_frame(uint64_t session, izs_data_buffer* out_frame);
izs_status_t izs_remote_remote_session_set_quality(uint64_t session, uint32_t quality_profile);
izs_status_t izs_remote_remote_session_get_latency(uint64_t session, uint32_t* out_milliseconds);
izs_status_t izs_remote_remote_session_revoke(uint64_t session);
izs_status_t izs_remote_remote_session_list_peers(izs_data_buffer* out_peers);
izs_status_t izs_remote_remote_session_audit(uint64_t session, izs_data_buffer* out_audit);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_REMOTE_H */
