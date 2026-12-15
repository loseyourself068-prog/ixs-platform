#ifndef IZS64_DISCOVERY_H
#define IZS64_DISCOVERY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Local device discovery, pairing and connection lifecycle. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_discovery_handle_t;

izs_status_t izs_discovery_device_discovery_start(uint32_t transport_mask, uint64_t* out_session);
izs_status_t izs_discovery_device_discovery_stop(uint64_t session);
izs_status_t izs_discovery_device_discovery_get_results(uint64_t session, izs_data_buffer* out_devices);
izs_status_t izs_discovery_device_get_capabilities(uint32_t device_id, izs_data_buffer* out_capabilities);
izs_status_t izs_discovery_device_pair_begin(uint32_t device_id, const izs_data_buffer* options, uint64_t* out_pairing);
izs_status_t izs_discovery_device_pair_confirm(uint64_t pairing, const izs_data_buffer* confirmation);
izs_status_t izs_discovery_device_pair_cancel(uint64_t pairing);
izs_status_t izs_discovery_device_connect(uint32_t device_id, uint64_t* out_connection);
izs_status_t izs_discovery_device_disconnect(uint64_t connection);
izs_status_t izs_discovery_device_get_connection_state(uint64_t connection, uint32_t* out_state);
izs_status_t izs_discovery_device_get_trust_record(uint32_t device_id, izs_data_buffer* out_record);
izs_status_t izs_discovery_device_revoke_trust(uint32_t device_id);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_DISCOVERY_H */
