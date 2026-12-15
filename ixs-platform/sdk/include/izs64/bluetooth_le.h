#ifndef IZS64_BLUETOOTH_LE_H
#define IZS64_BLUETOOTH_LE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Bluetooth LE Advanced. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_ble_adapter_enumerate(izs_data_buffer* out_adapters);
izs_status_t izs_ble_scan_start(uint64_t adapter, const void* filter, uint64_t size, uint64_t* out_scan);
izs_status_t izs_ble_scan_stop(uint64_t scan);
izs_status_t izs_ble_device_connect(uint64_t adapter, const char* address, uint64_t* out_device);
izs_status_t izs_ble_device_disconnect(uint64_t device);
izs_status_t izs_ble_gatt_service_discover(uint64_t device, izs_data_buffer* out_services);
izs_status_t izs_ble_gatt_characteristic_read(uint64_t device, uint64_t characteristic, izs_data_buffer* out_value);
izs_status_t izs_ble_gatt_characteristic_write(uint64_t device, uint64_t characteristic, const void* value, uint64_t size);
izs_status_t izs_ble_gatt_notify_subscribe(uint64_t device, uint64_t characteristic, uint64_t* out_subscription);
izs_status_t izs_ble_gatt_notify_unsubscribe(uint64_t subscription);
izs_status_t izs_ble_pairing_request(uint64_t device, uint32_t method, uint64_t* out_request);
izs_status_t izs_ble_privacy_address_rotate(uint64_t adapter);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_BLUETOOTH_LE_H */
