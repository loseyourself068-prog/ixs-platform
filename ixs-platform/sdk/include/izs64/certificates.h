#ifndef IZS64_CERTIFICATES_H
#define IZS64_CERTIFICATES_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Identity and Certificate Services. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_certificate_store_import(const void* der, uint64_t size, uint64_t* out_cert);
izs_status_t izs_certificate_store_export(uint64_t cert, izs_data_buffer* out_der);
izs_status_t izs_certificate_store_enumerate(izs_data_buffer* out_certificates);
izs_status_t izs_certificate_store_remove(uint64_t cert);
izs_status_t izs_certificate_chain_build(uint64_t cert, izs_data_buffer* out_chain);
izs_status_t izs_certificate_chain_validate(const void* chain, uint64_t size, uint32_t* out_status);
izs_status_t izs_certificate_request_create(const void* request, uint64_t size, uint64_t* out_request);
izs_status_t izs_certificate_request_get_result(uint64_t request, izs_data_buffer* out_result);
izs_status_t izs_certificate_revocation_check(uint64_t cert, uint32_t* out_status);
izs_status_t izs_certificate_trust_policy_get(izs_data_buffer* out_policy);
izs_status_t izs_certificate_trust_policy_set(const void* policy, uint64_t size);
izs_status_t izs_certificate_identity_bind_certificate(uint64_t identity, uint64_t cert);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_CERTIFICATES_H */
