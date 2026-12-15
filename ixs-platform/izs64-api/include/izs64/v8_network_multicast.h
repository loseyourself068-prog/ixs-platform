#ifndef IZS64_V8_NETWORK_MULTICAST_H
#define IZS64_V8_NETWORK_MULTICAST_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Network Multicast. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_network_multicast_v8_join_group(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_leave_group(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_enumerate_groups(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_get_group_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_set_interface(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_get_interface(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_set_loopback(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_get_loopback(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_set_hop_limit(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_get_hop_limit(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_set_source_filter(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_get_source_filter(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_add_source(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_remove_source(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_get_membership_stats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_watch_memberships(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_unwatch_memberships(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_validate_group(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_export_memberships(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_multicast_v8_clear_memberships(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_NETWORK_MULTICAST_H */
