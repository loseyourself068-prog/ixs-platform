#ifndef IZS64_DIAGNOSTICS_H
#define IZS64_DIAGNOSTICS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* System diagnostics, tracing and crash reporting. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_diagnostics_log_write(uint32_t level, const char* component, const void* message, uint64_t size);
izs_status_t izs_diagnostics_log_query(const izs_log_query* query, izs_data_buffer* out_records);
izs_status_t izs_diagnostics_trace_start(const izs_trace_config* config, izs_trace_handle_t* out_trace);
izs_status_t izs_diagnostics_trace_stop(izs_trace_handle_t trace, izs_data_buffer* out_trace_data);
izs_status_t izs_diagnostics_crash_report_get(uint64_t report_id, izs_data_buffer* out_report);
izs_status_t izs_diagnostics_crash_report_list(uint64_t since_timestamp, izs_data_buffer* out_reports);
izs_status_t izs_diagnostics_health_get(izs_data_buffer* out_health);
izs_status_t izs_diagnostics_event_subscribe(uint64_t event_mask, izs_event_subscription_t* out_subscription);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_DIAGNOSTICS_H */
