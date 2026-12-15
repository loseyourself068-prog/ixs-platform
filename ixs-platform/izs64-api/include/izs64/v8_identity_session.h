#ifndef IZS64_V8_IDENTITY_SESSION_H
#define IZS64_V8_IDENTITY_SESSION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Identity Session. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_identity_session_v8_create_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_destroy_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_get_session_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_enumerate_sessions(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_renew_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_revoke_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_set_session_scope(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_get_session_scope(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_bind_device(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_unbind_device(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_set_auth_strength(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_get_auth_strength(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_set_expiry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_get_expiry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_validate_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_export_session_audit(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_watch_sessions(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_unwatch_sessions(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_suspend_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_identity_session_v8_resume_session(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_IDENTITY_SESSION_H */
