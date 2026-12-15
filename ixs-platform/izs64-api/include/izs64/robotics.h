#ifndef IZS64_ROBOTICS_H
#define IZS64_ROBOTICS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Robotics device and motion interfaces. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_robotics_device_discover(izs_data_buffer* out_devices);
izs_status_t izs_robotics_device_connect(uint64_t device_id, uint32_t permissions, izs_robot_device_t* out_device);
izs_status_t izs_robotics_sensor_read(izs_robot_device_t device, uint32_t sensor_id, izs_data_buffer* out_sample);
izs_status_t izs_robotics_actuator_command(izs_robot_device_t device, uint32_t actuator_id, const void* command, uint64_t size);
izs_status_t izs_robotics_trajectory_submit(izs_robot_device_t device, const izs_robot_trajectory* trajectory, uint64_t* out_job);
izs_status_t izs_robotics_job_get_status(uint64_t job_id, izs_data_buffer* out_status);
izs_status_t izs_robotics_emergency_stop(izs_robot_device_t device, uint32_t stop_scope);
izs_status_t izs_robotics_device_disconnect(izs_robot_device_t device);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_ROBOTICS_H */
