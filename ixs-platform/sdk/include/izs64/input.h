#ifndef IZS64_INPUT_H
#define IZS64_INPUT_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Touch, pen, gesture, keyboard, pointer and controller input. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_input_handle_t;

izs_status_t izs_input_input_enumerate_devices(izs_data_buffer* out_devices);
izs_status_t izs_input_input_get_device_info(uint32_t device_id, izs_data_buffer* out_info);
izs_status_t izs_input_input_open_device(uint32_t device_id, uint64_t* out_handle);
izs_status_t izs_input_input_close_device(uint64_t handle);
izs_status_t izs_input_input_subscribe_events(uint64_t handle, uint64_t* out_subscription);
izs_status_t izs_input_input_unsubscribe_events(uint64_t subscription);
izs_status_t izs_input_input_get_pointer_state(uint32_t seat_id, izs_data_buffer* out_state);
izs_status_t izs_input_input_set_pointer_acceleration(uint32_t seat_id, float acceleration);
izs_status_t izs_input_input_get_touch_contacts(uint64_t handle, izs_data_buffer* out_contacts);
izs_status_t izs_input_input_get_pen_state(uint64_t handle, izs_data_buffer* out_state);
izs_status_t izs_input_input_register_gesture(uint32_t gesture_id, uint64_t* out_registration);
izs_status_t izs_input_input_unregister_gesture(uint64_t registration);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_INPUT_H */
