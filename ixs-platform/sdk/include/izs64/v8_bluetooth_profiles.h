#ifndef IZS64_V8_BLUETOOTH_PROFILES_H
#define IZS64_V8_BLUETOOTH_PROFILES_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Bluetooth Profiles. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_bluetooth_profiles_v8_enumerate_services(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_get_service_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_register_service(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_unregister_service(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_connect_service(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_disconnect_service(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_get_channel_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_open_channel(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_close_channel(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_send_message(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_receive_message(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_set_security_level(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_get_security_level(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_pair_device(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_unpair_device(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_get_link_quality(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_watch_service(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_unwatch_service(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_export_pairing_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_bluetooth_profiles_v8_import_pairing_info(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_BLUETOOTH_PROFILES_H */
