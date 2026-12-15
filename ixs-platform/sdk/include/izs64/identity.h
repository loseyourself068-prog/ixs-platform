#ifndef IZS64_IDENTITY_H
#define IZS64_IDENTITY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* User, group and identity management. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_identity_user_get_current(izs_data_buffer* out_user);
izs_status_t izs_identity_user_lookup(const char* name, izs_data_buffer* out_user);
izs_status_t izs_identity_group_lookup(const char* name, izs_data_buffer* out_group);
izs_status_t izs_identity_user_list_groups(uint64_t user_id, izs_data_buffer* out_groups);
izs_status_t izs_identity_permission_check(uint64_t subject_id, const char* resource, uint64_t rights, uint32_t* out_allowed);
izs_status_t izs_identity_role_assign(uint64_t subject_id, uint64_t role_id);
izs_status_t izs_identity_role_revoke(uint64_t subject_id, uint64_t role_id);
izs_status_t izs_identity_session_get_info(uint64_t session_id, izs_data_buffer* out_info);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_IDENTITY_H */
