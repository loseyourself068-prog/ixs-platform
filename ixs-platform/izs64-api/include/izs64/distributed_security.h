#ifndef IZS64_DISTRIBUTED_SECURITY_H
#define IZS64_DISTRIBUTED_SECURITY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Distributed Identity and Security. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_dsec_peer_identity_query(uint64_t peer, izs_data_buffer* out_identity);
izs_status_t izs_dsec_peer_trust_evaluate(uint64_t peer, uint32_t* out_trust);
izs_status_t izs_dsec_credential_issue(uint64_t subject, const void* claims, uint64_t size, izs_data_buffer* out_credential);
izs_status_t izs_dsec_credential_validate(const void* credential, uint64_t size, uint32_t* out_status);
izs_status_t izs_dsec_credential_revoke(uint64_t credential_id);
izs_status_t izs_dsec_policy_create(const void* policy, uint64_t size, uint64_t* out_policy);
izs_status_t izs_dsec_policy_evaluate(uint64_t policy, uint64_t subject, uint64_t resource, uint32_t* out_decision);
izs_status_t izs_dsec_device_pair_begin(uint64_t peer, uint64_t* out_request);
izs_status_t izs_dsec_device_pair_complete(uint64_t request, const void* proof, uint64_t size);
izs_status_t izs_dsec_session_key_negotiate(uint64_t peer, uint64_t* out_session);
izs_status_t izs_dsec_session_revoke(uint64_t session);
izs_status_t izs_dsec_security_audit_export(uint64_t peer, izs_data_buffer* out_events);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_DISTRIBUTED_SECURITY_H */
