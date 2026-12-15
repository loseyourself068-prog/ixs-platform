#ifndef IZS64_USER_SESSIONS_H
#define IZS64_USER_SESSIONS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* User and Session Management. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_user_enumerate(izs_data_buffer* out_users);
izs_status_t izs_user_get_info(uint64_t user, izs_user_info* out_info);
izs_status_t izs_session_create(uint64_t user, uint32_t flags, uint64_t* out_session);
izs_status_t izs_session_terminate(uint64_t session);
izs_status_t izs_session_lock(uint64_t session);
izs_status_t izs_session_unlock(uint64_t session);
izs_status_t izs_session_enumerate(izs_data_buffer* out_sessions);
izs_status_t izs_session_get_state(uint64_t session, uint32_t* out_state);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_USER_SESSIONS_H */
