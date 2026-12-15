#ifndef IZS64_SENSORS_H
#define IZS64_SENSORS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Sensor discovery, subscriptions and privacy-aware readings. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_sensors_handle_t;

izs_status_t izs_sensors_sensor_enumerate(izs_data_buffer* out_devices);
izs_status_t izs_sensors_sensor_get_info(uint32_t sensor_id, izs_data_buffer* out_info);
izs_status_t izs_sensors_sensor_open(uint32_t sensor_id, uint64_t* out_handle);
izs_status_t izs_sensors_sensor_close(uint64_t handle);
izs_status_t izs_sensors_sensor_subscribe(uint64_t handle, uint32_t sample_period_ms, uint64_t* out_subscription);
izs_status_t izs_sensors_sensor_unsubscribe(uint64_t subscription);
izs_status_t izs_sensors_sensor_read(uint64_t handle, izs_data_buffer* out_sample);
izs_status_t izs_sensors_sensor_set_sampling_rate(uint64_t handle, uint32_t sample_period_ms);
izs_status_t izs_sensors_sensor_get_calibration(uint64_t handle, izs_data_buffer* out_calibration);
izs_status_t izs_sensors_sensor_set_calibration(uint64_t handle, const izs_data_buffer* calibration);
izs_status_t izs_sensors_sensor_request_permission(uint32_t sensor_id, uint32_t purpose, uint64_t* out_permission);
izs_status_t izs_sensors_sensor_revoke_permission(uint64_t permission);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_SENSORS_H */
