#ifndef IZS64_POWER_OPTIMIZATION_H
#define IZS64_POWER_OPTIMIZATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Power Optimization. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_popt_profile_enumerate(izs_data_buffer* out_profiles);
izs_status_t izs_popt_profile_apply(uint64_t profile);
izs_status_t izs_popt_workload_register(const void* descriptor, uint64_t size, uint64_t* out_workload);
izs_status_t izs_popt_workload_unregister(uint64_t workload);
izs_status_t izs_popt_energy_estimate(uint64_t workload, uint64_t duration_ms, uint64_t* out_microjoules);
izs_status_t izs_popt_budget_get(uint32_t domain, uint64_t* out_budget);
izs_status_t izs_popt_budget_set(uint32_t domain, uint64_t budget);
izs_status_t izs_popt_idle_policy_set(uint32_t device_class, uint32_t policy);
izs_status_t izs_popt_wake_source_enumerate(izs_data_buffer* out_sources);
izs_status_t izs_popt_wake_source_configure(uint64_t source, uint32_t enabled);
izs_status_t izs_popt_efficiency_hint_submit(uint64_t workload, uint32_t hint);
izs_status_t izs_popt_optimization_report(uint64_t workload, izs_data_buffer* out_report);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_POWER_OPTIMIZATION_H */
