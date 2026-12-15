#ifndef IZS64_REALTIME_H
#define IZS64_REALTIME_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Real-Time Systems: Deadline-aware scheduling, periodic jobs, bounded-latency execution and timing telemetry. */
/* ABI declarations only. Implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_realtime_clock_get_monotonic_ns(uint64_t* out_nanoseconds);
izs_status_t izs_realtime_clock_get_realtime_ns(uint64_t* out_nanoseconds);
izs_status_t izs_realtime_domain_create(const izs_data_buffer* definition, uint64_t* out_domain);
izs_status_t izs_realtime_domain_destroy(uint64_t domain);
izs_status_t izs_realtime_task_register(uint64_t domain, const izs_data_buffer* task_spec, uint64_t* out_task);
izs_status_t izs_realtime_task_set_deadline(uint64_t task, uint64_t absolute_deadline_ns);
izs_status_t izs_realtime_task_set_period(uint64_t task, uint64_t period_ns);
izs_status_t izs_realtime_task_set_budget(uint64_t task, uint64_t execution_budget_ns);
izs_status_t izs_realtime_task_set_priority(uint64_t task, int32_t priority);
izs_status_t izs_realtime_task_wait_release(uint64_t task, uint64_t* out_release_ns);
izs_status_t izs_realtime_task_report_completion(uint64_t task, uint64_t completion_ns);
izs_status_t izs_realtime_domain_get_timing_report(uint64_t domain, izs_data_buffer* out_report);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_REALTIME_H */
