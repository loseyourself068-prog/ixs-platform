#ifndef IZS64_NETWORK_ADVANCED_H
#define IZS64_NETWORK_ADVANCED_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Advanced Networking. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_firewall_rule_add(const izs_firewall_rule* rule, uint64_t* out_rule);
izs_status_t izs_firewall_rule_remove(uint64_t rule);
izs_status_t izs_firewall_rules_list(izs_data_buffer* out_rules);
izs_status_t izs_dns_resolve_async(const char* name, uint32_t flags, uint64_t* out_request);
izs_status_t izs_dns_cancel(uint64_t request);
izs_status_t izs_route_enumerate(izs_data_buffer* out_routes);
izs_status_t izs_network_qos_set(uint64_t socket, const izs_network_qos* qos);
izs_status_t izs_vpn_profile_enumerate(izs_data_buffer* out_profiles);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_NETWORK_ADVANCED_H */
