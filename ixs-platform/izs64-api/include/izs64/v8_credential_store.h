#ifndef IZS64_V8_CREDENTIAL_STORE_H
#define IZS64_V8_CREDENTIAL_STORE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Credential Store. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_credential_store_v8_create_store(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_destroy_store(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_open_store(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_close_store(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_put_credential(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_get_credential(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_update_credential(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_delete_credential(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_enumerate_credentials(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_get_credential_metadata(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_set_credential_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_get_credential_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_rotate_credential(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_validate_credential(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_lock_store(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_unlock_store(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_export_public_metadata(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_watch_store(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_unwatch_store(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_credential_store_v8_audit_store(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_CREDENTIAL_STORE_H */
