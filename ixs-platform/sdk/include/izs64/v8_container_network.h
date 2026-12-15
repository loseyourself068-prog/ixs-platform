#ifndef IZS64_V8_CONTAINER_NETWORK_H
#define IZS64_V8_CONTAINER_NETWORK_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Container Network. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_container_network_v8_create_network(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_destroy_network(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_inspect_network(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_connect_container(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_disconnect_container(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_enumerate_endpoints(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_get_endpoint_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_set_network_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_get_network_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_publish_port(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_unpublish_port(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_set_dns_config(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_get_dns_config(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_set_mtu(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_get_mtu(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_get_network_stats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_watch_network(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_unwatch_network(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_validate_topology(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_network_v8_export_topology(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_CONTAINER_NETWORK_H */
