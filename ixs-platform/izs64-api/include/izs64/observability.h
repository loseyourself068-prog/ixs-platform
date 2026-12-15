#ifndef IZS64_OBSERVABILITY_H
#define IZS64_OBSERVABILITY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* System Observability and Performance. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_trace_session_create(const izs_trace_config* config, uint64_t* out_session);
izs_status_t izs_trace_session_start(uint64_t session);
izs_status_t izs_trace_session_stop(uint64_t session);
izs_status_t izs_trace_session_read(uint64_t session, izs_data_buffer* out_events);
izs_status_t izs_profile_start(uint64_t target, uint32_t profile_kind, uint64_t* out_profile);
izs_status_t izs_profile_stop(uint64_t profile);
izs_status_t izs_performance_counter_query(uint64_t counter, uint64_t* out_value);
izs_status_t izs_metrics_subscribe(const izs_metrics_filter* filter, uint64_t* out_subscription);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_OBSERVABILITY_H */
