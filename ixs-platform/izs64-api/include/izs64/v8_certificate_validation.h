#ifndef IZS64_V8_CERTIFICATE_VALIDATION_H
#define IZS64_V8_CERTIFICATE_VALIDATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Certificate Validation. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_certificate_validation_v8_validate_chain(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_validate_usage(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_check_revocation(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_check_transparency(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_get_constraints(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_evaluate_name(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_evaluate_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_get_path(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_get_diagnostics(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_set_trust_anchor(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_remove_trust_anchor(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_enumerate_trust_anchors(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_get_trust_anchor(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_set_pinning_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_remove_pinning_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_enumerate_pinning_rules(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_verify_timestamp(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_validate_signature_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_watch_trust_store(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_certificate_validation_v8_unwatch_trust_store(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_CERTIFICATE_VALIDATION_H */
