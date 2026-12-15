#ifndef IZS64_THERMAL_H
#define IZS64_THERMAL_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Thermal zones, cooling policy and hardware diagnostics. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_thermal_handle_t;

izs_status_t izs_thermal_thermal_enumerate_zones(izs_data_buffer* out_zones);
izs_status_t izs_thermal_thermal_get_zone_info(uint32_t zone_id, izs_data_buffer* out_info);
izs_status_t izs_thermal_thermal_get_temperature(uint32_t zone_id, int32_t* out_millicelsius);
izs_status_t izs_thermal_thermal_get_state(uint32_t* out_state);
izs_status_t izs_thermal_thermal_get_throttle_status(izs_data_buffer* out_status);
izs_status_t izs_thermal_thermal_get_cooling_devices(izs_data_buffer* out_devices);
izs_status_t izs_thermal_thermal_set_policy(uint32_t policy_id);
izs_status_t izs_thermal_thermal_get_policy(uint32_t* out_policy);
izs_status_t izs_thermal_thermal_get_power_budget(uint32_t domain_id, uint64_t* out_microwatts);
izs_status_t izs_thermal_thermal_get_diagnostics(uint64_t since_timestamp, izs_data_buffer* out_report);
izs_status_t izs_thermal_thermal_subscribe_events(uint64_t* out_subscription);
izs_status_t izs_thermal_thermal_unsubscribe_events(uint64_t subscription);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_THERMAL_H */
