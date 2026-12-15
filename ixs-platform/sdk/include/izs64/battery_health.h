#ifndef IZS64_BATTERY_HEALTH_H
#define IZS64_BATTERY_HEALTH_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Power and Battery Health: Battery telemetry, charge limits, cycle history and policy-based longevity controls. */
/* ABI declarations only. Implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_battery_health_battery_enumerate(izs_data_buffer* out_batteries);
izs_status_t izs_battery_health_battery_get_telemetry(uint64_t battery, izs_data_buffer* out_telemetry);
izs_status_t izs_battery_health_battery_get_health(uint64_t battery, izs_data_buffer* out_health);
izs_status_t izs_battery_health_battery_get_cycle_history(uint64_t battery, izs_data_buffer* out_history);
izs_status_t izs_battery_health_battery_get_temperature(uint64_t battery, int32_t* out_millidegrees_c);
izs_status_t izs_battery_health_charge_limit_set(uint64_t battery, uint32_t maximum_percent);
izs_status_t izs_battery_health_charge_limit_get(uint64_t battery, uint32_t* out_maximum_percent);
izs_status_t izs_battery_health_charge_schedule_set(uint64_t battery, const izs_data_buffer* schedule);
izs_status_t izs_battery_health_battery_calibration_status(uint64_t battery, izs_data_buffer* out_status);
izs_status_t izs_battery_health_battery_estimate_runtime(uint64_t battery, uint32_t workload_profile, uint64_t* out_seconds);
izs_status_t izs_battery_health_battery_event_subscribe(uint64_t battery, uint32_t event_mask, uint64_t* out_subscription);
izs_status_t izs_battery_health_battery_event_unsubscribe(uint64_t subscription);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_BATTERY_HEALTH_H */
