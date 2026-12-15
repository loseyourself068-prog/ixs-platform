#ifndef IZS64_PROCESS_H
#define IZS64_PROCESS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Process and lifecycle management. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_process_create(const izs_process_create_info* info, izs_process_handle_t* out_process);
izs_status_t izs_process_exit(izs_process_handle_t process, int32_t exit_code);
izs_status_t izs_process_wait(izs_process_handle_t process, uint64_t timeout_ns, int32_t* out_exit_code);
izs_status_t izs_process_terminate(izs_process_handle_t process, uint32_t reason);
izs_status_t izs_process_suspend(izs_process_handle_t process);
izs_status_t izs_process_resume(izs_process_handle_t process);
izs_status_t izs_process_get_state(izs_process_handle_t process, uint32_t* out_state);
izs_status_t izs_process_enumerate(izs_data_buffer* out_processes);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_PROCESS_H */
