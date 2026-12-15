#ifndef IZS64_V8_USB_DEVICE_H
#define IZS64_V8_USB_DEVICE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Usb Device. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_usb_device_v8_enumerate_devices(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_get_device_descriptor(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_get_configuration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_select_configuration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_claim_interface(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_release_interface(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_select_alternate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_submit_transfer(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_cancel_transfer(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_get_transfer_result(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_reset_device(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_clear_halt(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_get_endpoint_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_set_power_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_get_speed(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_get_topology(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_watch_devices(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_unwatch_devices(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_open_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_usb_device_v8_close_session(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_USB_DEVICE_H */
