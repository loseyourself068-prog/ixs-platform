#ifndef IZS64_NETWORK_SECURITY_H
#define IZS64_NETWORK_SECURITY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Network Security. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_netsec_tls_context_create(const void* config, uint64_t size, uint64_t* out_context);
izs_status_t izs_netsec_tls_context_destroy(uint64_t context);
izs_status_t izs_netsec_tls_peer_info(uint64_t connection, izs_data_buffer* out_info);
izs_status_t izs_netsec_tls_set_trust_store(uint64_t context, uint64_t store);
izs_status_t izs_netsec_tls_set_client_identity(uint64_t context, uint64_t identity);
izs_status_t izs_netsec_certificate_pin_add(uint64_t context, const void* pin, uint64_t size);
izs_status_t izs_netsec_certificate_pin_remove(uint64_t context, const void* pin, uint64_t size);
izs_status_t izs_netsec_certificate_pin_check(uint64_t connection, uint32_t* out_status);
izs_status_t izs_netsec_security_policy_get(uint64_t endpoint, izs_data_buffer* out_policy);
izs_status_t izs_netsec_security_policy_set(uint64_t endpoint, const void* policy, uint64_t size);
izs_status_t izs_netsec_secure_channel_exporter(uint64_t connection, const char* label, uint64_t length, izs_data_buffer* out_key);
izs_status_t izs_netsec_security_event_subscribe(uint64_t endpoint, uint64_t* out_subscription);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_NETWORK_SECURITY_H */
