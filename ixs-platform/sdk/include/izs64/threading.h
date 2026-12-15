#ifndef IZS64_THREADING_H
#define IZS64_THREADING_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Thread and synchronization management. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_threading_create(izs_process_handle_t process, const izs_thread_create_info* info, izs_thread_handle_t* out_thread);
izs_status_t izs_threading_exit(int32_t exit_code);
izs_status_t izs_threading_join(izs_thread_handle_t thread, uint64_t timeout_ns, int32_t* out_exit_code);
izs_status_t izs_threading_set_priority(izs_thread_handle_t thread, int32_t priority);
izs_status_t izs_threading_get_priority(izs_thread_handle_t thread, int32_t* out_priority);
izs_status_t izs_threading_yield(void);
izs_status_t izs_threading_sleep(uint64_t duration_ns);
izs_status_t izs_threading_get_current(izs_thread_handle_t* out_thread);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_THREADING_H */
