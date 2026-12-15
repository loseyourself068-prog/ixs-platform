#ifndef IZS64_CONTENT_PROTECTION_H
#define IZS64_CONTENT_PROTECTION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Content Protection. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_content_protection_session_create(uint32_t media_kind, uint64_t* out_session);
izs_status_t izs_content_protection_session_close(uint64_t session);
izs_status_t izs_content_output_policy_get(uint64_t session, izs_data_buffer* out_policy);
izs_status_t izs_content_output_policy_set(uint64_t session, const void* policy, uint64_t size);
izs_status_t izs_content_secure_path_query(uint64_t session, uint32_t* out_status);
izs_status_t izs_content_protected_buffer_create(uint64_t session, uint64_t size, uint64_t* out_buffer);
izs_status_t izs_content_protected_buffer_release(uint64_t buffer);
izs_status_t izs_content_protected_buffer_copy(uint64_t buffer, uint64_t offset, const void* data, uint64_t size);
izs_status_t izs_content_watermark_configure(uint64_t session, const void* config, uint64_t size);
izs_status_t izs_content_output_restrictions_query(uint64_t session, izs_data_buffer* out_restrictions);
izs_status_t izs_content_revocation_status(uint64_t session, uint32_t* out_status);
izs_status_t izs_content_audit_protection_event(uint64_t session, uint32_t event_kind);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_CONTENT_PROTECTION_H */
