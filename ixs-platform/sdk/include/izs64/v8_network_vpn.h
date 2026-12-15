#ifndef IZS64_V8_NETWORK_VPN_H
#define IZS64_V8_NETWORK_VPN_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Network Vpn. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_network_vpn_v8_create_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_destroy_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_get_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_set_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_enumerate_profiles(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_validate_profile(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_connect(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_disconnect(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_get_connection_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_get_peer_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_get_tunnel_stats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_rotate_credentials(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_get_split_rules(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_set_split_rules(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_add_exclusion(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_remove_exclusion(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_watch_connection(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_unwatch_connection(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_export_diagnostics(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_network_vpn_v8_import_profile(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_NETWORK_VPN_H */
