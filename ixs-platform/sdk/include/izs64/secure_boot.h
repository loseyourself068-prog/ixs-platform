#ifndef IZS64_SECURE_BOOT_H
#define IZS64_SECURE_BOOT_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Secure Boot and Attestation. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_secure_boot_get_state(uint32_t* out_state);
izs_status_t izs_secure_boot_verify_image(const void* image, uint64_t image_size, uint32_t* out_result);
izs_status_t izs_secure_boot_get_policy(izs_data_buffer* out_policy);
izs_status_t izs_secure_boot_set_policy(const void* policy, uint64_t policy_size);
izs_status_t izs_attestation_create(uint64_t nonce, izs_data_buffer* out_evidence);
izs_status_t izs_attestation_verify(const void* evidence, uint64_t evidence_size, uint32_t* out_result);
izs_status_t izs_trust_anchor_enumerate(izs_data_buffer* out_anchors);
izs_status_t izs_trust_anchor_revoke(uint64_t anchor_id);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_SECURE_BOOT_H */
