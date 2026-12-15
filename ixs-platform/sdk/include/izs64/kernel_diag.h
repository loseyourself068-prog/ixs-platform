#ifndef IZS64_KERNEL_DIAG_H
#define IZS64_KERNEL_DIAG_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Kernel diagnostics and module inspection. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_kernel_diag_get_version(izs_data_buffer* out_version);
izs_status_t izs_kernel_diag_get_runtime_stats(izs_data_buffer* out_stats);
izs_status_t izs_kernel_diag_list_modules(izs_data_buffer* out_modules);
izs_status_t izs_kernel_diag_module_get_info(uint64_t module_id, izs_data_buffer* out_info);
izs_status_t izs_kernel_diag_get_boot_log(izs_data_buffer* out_log);
izs_status_t izs_kernel_diag_get_fault_counters(izs_data_buffer* out_counters);
izs_status_t izs_kernel_diag_request_debug_snapshot(uint32_t flags, izs_data_buffer* out_snapshot);
izs_status_t izs_kernel_diag_subscribe_events(uint64_t event_mask, izs_event_subscription_t* out_subscription);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_KERNEL_DIAG_H */
