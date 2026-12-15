#ifndef IZS64_V8_PACKAGE_SIGNING_H
#define IZS64_V8_PACKAGE_SIGNING_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Package Signing. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_package_signing_v8_create_signing_request(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_get_signing_request(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_cancel_signing_request(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_sign_package(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_verify_package_signature(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_get_signature_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_attach_signature(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_detach_signature(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_list_signatures(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_set_signing_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_get_signing_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_rotate_signing_key(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_revoke_signing_key(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_get_key_status(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_validate_timestamp(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_verify_transparency_proof(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_export_attestation(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_import_attestation(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_watch_signing(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_package_signing_v8_unwatch_signing(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_PACKAGE_SIGNING_H */
