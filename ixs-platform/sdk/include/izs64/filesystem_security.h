#ifndef IZS64_FILESYSTEM_SECURITY_H
#define IZS64_FILESYSTEM_SECURITY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Filesystem Security. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_fssec_encrypt_file(const char* path, uint64_t key, uint32_t flags);
izs_status_t izs_fssec_decrypt_file(const char* path, uint64_t key, uint32_t flags);
izs_status_t izs_fssec_set_access_policy(const char* path, const void* policy, uint64_t size);
izs_status_t izs_fssec_get_access_policy(const char* path, izs_data_buffer* out_policy);
izs_status_t izs_fssec_acl_add_entry(const char* path, uint64_t principal, uint32_t rights);
izs_status_t izs_fssec_acl_remove_entry(const char* path, uint64_t principal);
izs_status_t izs_fssec_acl_enumerate(const char* path, izs_data_buffer* out_acl);
izs_status_t izs_fssec_integrity_enable(const char* path, uint32_t mode);
izs_status_t izs_fssec_integrity_verify(const char* path, uint32_t* out_status);
izs_status_t izs_fssec_secure_delete_request(const char* path, uint32_t policy);
izs_status_t izs_fssec_key_rotation_start(const char* path, uint64_t new_key, uint64_t* out_job);
izs_status_t izs_fssec_key_rotation_status(uint64_t job, uint32_t* out_status);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_FILESYSTEM_SECURITY_H */
