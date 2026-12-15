#ifndef IZS64_POWER_H
#define IZS64_POWER_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Power management, battery and energy policy. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_power_handle_t;

izs_status_t izs_power_battery_get_state(uint32_t device_id, izs_data_buffer* out_state);
izs_status_t izs_power_battery_get_capacity(uint32_t device_id, uint32_t* out_percent);
izs_status_t izs_power_battery_get_health(uint32_t device_id, izs_data_buffer* out_health);
izs_status_t izs_power_battery_get_charge_rate(uint32_t device_id, int64_t* out_microwatts);
izs_status_t izs_power_battery_set_charge_limit(uint32_t device_id, uint32_t limit_percent);
izs_status_t izs_power_power_profile_list(izs_data_buffer* out_profiles);
izs_status_t izs_power_power_profile_get_active(uint32_t* out_profile);
izs_status_t izs_power_power_profile_set_active(uint32_t profile_id);
izs_status_t izs_power_power_request_sleep(uint32_t sleep_state, uint32_t flags);
izs_status_t izs_power_power_get_wake_sources(izs_data_buffer* out_sources);
izs_status_t izs_power_power_set_idle_timeout(uint32_t timeout_seconds);
izs_status_t izs_power_power_get_energy_report(uint64_t since_timestamp, izs_data_buffer* out_report);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_POWER_H */
