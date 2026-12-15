#ifndef IZS64_NETWORK_QOS_H
#define IZS64_NETWORK_QOS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Networking Quality of Service: Traffic classification, bandwidth reservations, latency targets and flow statistics. */
/* ABI declarations only. Implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_network_qos_qos_policy_create(const izs_data_buffer* definition, uint64_t* out_policy);
izs_status_t izs_network_qos_qos_policy_update(uint64_t policy, const izs_data_buffer* definition);
izs_status_t izs_network_qos_qos_policy_destroy(uint64_t policy);
izs_status_t izs_network_qos_flow_classify(uint64_t interface_handle, const izs_data_buffer* flow, uint32_t* out_class);
izs_status_t izs_network_qos_flow_attach_policy(uint64_t flow_handle, uint64_t policy);
izs_status_t izs_network_qos_bandwidth_reserve(uint64_t interface_handle, uint64_t bits_per_second, uint64_t* out_reservation);
izs_status_t izs_network_qos_bandwidth_release(uint64_t reservation);
izs_status_t izs_network_qos_latency_target_set(uint64_t flow_handle, uint64_t target_microseconds);
izs_status_t izs_network_qos_queue_configure(uint64_t interface_handle, uint32_t queue_id, const izs_data_buffer* config);
izs_status_t izs_network_qos_traffic_mark_set(uint64_t flow_handle, uint32_t marking);
izs_status_t izs_network_qos_flow_get_statistics(uint64_t flow_handle, izs_data_buffer* out_statistics);
izs_status_t izs_network_qos_qos_get_capabilities(uint64_t interface_handle, izs_data_buffer* out_capabilities);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_NETWORK_QOS_H */
