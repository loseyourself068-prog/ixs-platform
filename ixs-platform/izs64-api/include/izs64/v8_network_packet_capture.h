#ifndef IZS64_V8_NETWORK_PACKET_CAPTURE_H
#define IZS64_V8_NETWORK_PACKET_CAPTURE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Network Packet Capture. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_network_packet_capture_v8_create_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_destroy_session(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_start_capture(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_stop_capture(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_pause_capture(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_resume_capture(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_set_filter(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_get_filter(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_get_statistics(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_get_packet(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_read_batch(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_set_snap_length(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_set_buffer_limit(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_set_direction(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_set_interface(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_enumerate_interfaces(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_export_capture(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_get_drop_count(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_watch_capture(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_packet_capture_v8_unwatch_capture(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_NETWORK_PACKET_CAPTURE_H */
