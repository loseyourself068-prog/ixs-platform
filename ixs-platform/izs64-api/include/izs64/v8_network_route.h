#ifndef IZS64_V8_NETWORK_ROUTE_H
#define IZS64_V8_NETWORK_ROUTE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Network Route. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_network_route_v8_enumerate_routes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_get_route(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_add_route(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_update_route(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_remove_route(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_lookup_route(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_get_route_metrics(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_set_route_metrics(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_get_policy_rules(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_add_policy_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_update_policy_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_remove_policy_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_flush_cache(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_get_table_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_enumerate_tables(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_create_table(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_destroy_table(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_watch_routes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_unwatch_routes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_route_v8_export_routes(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_NETWORK_ROUTE_H */
