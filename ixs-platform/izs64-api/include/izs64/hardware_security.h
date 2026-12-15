#ifndef IZS64_HARDWARE_SECURITY_H
#define IZS64_HARDWARE_SECURITY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Hardware Security Services. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_hwsec_provider_enumerate(izs_data_buffer* out_providers);
izs_status_t izs_hwsec_capabilities_query(uint64_t provider, izs_data_buffer* out_caps);
izs_status_t izs_hwsec_key_create(uint64_t provider, const void* policy, uint64_t size, uint64_t* out_key);
izs_status_t izs_hwsec_key_destroy(uint64_t key);
izs_status_t izs_hwsec_key_seal(uint64_t key, const void* data, uint64_t size, izs_data_buffer* out_blob);
izs_status_t izs_hwsec_key_unseal(uint64_t key, const void* blob, uint64_t size, izs_data_buffer* out_data);
izs_status_t izs_hwsec_quote_create(uint64_t provider, const void* nonce, uint64_t nonce_size, izs_data_buffer* out_quote);
izs_status_t izs_hwsec_quote_verify(const void* quote, uint64_t size, uint32_t* out_status);
izs_status_t izs_hwsec_random_generate(uint64_t provider, uint64_t size, izs_data_buffer* out_random);
izs_status_t izs_hwsec_counter_read(uint64_t provider, uint64_t counter_id, uint64_t* out_value);
izs_status_t izs_hwsec_provisioning_status(uint64_t provider, uint32_t* out_status);
izs_status_t izs_hwsec_audit_event_read(uint64_t provider, izs_data_buffer* out_events);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_HARDWARE_SECURITY_H */
