#ifndef IZS64_FAULT_TOLERANCE_H
#define IZS64_FAULT_TOLERANCE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Fault-Tolerant Systems: Service redundancy, health monitoring, failover coordination and recovery checkpoints. */
/* ABI declarations only. Implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_fault_tolerance_group_create(const izs_data_buffer* policy, uint64_t* out_group);
izs_status_t izs_fault_tolerance_group_destroy(uint64_t group);
izs_status_t izs_fault_tolerance_member_register(uint64_t group, const char* service_id, uint64_t* out_member);
izs_status_t izs_fault_tolerance_member_unregister(uint64_t member);
izs_status_t izs_fault_tolerance_health_report(uint64_t member, uint32_t health_state, const izs_data_buffer* details);
izs_status_t izs_fault_tolerance_heartbeat_configure(uint64_t member, uint64_t interval_ms, uint64_t timeout_ms);
izs_status_t izs_fault_tolerance_failover_policy_set(uint64_t group, const izs_data_buffer* policy);
izs_status_t izs_fault_tolerance_failover_request(uint64_t group, uint64_t failed_member, uint64_t* out_operation);
izs_status_t izs_fault_tolerance_failover_get_state(uint64_t operation, izs_data_buffer* out_state);
izs_status_t izs_fault_tolerance_checkpoint_create(uint64_t group, const izs_data_buffer* metadata, uint64_t* out_checkpoint);
izs_status_t izs_fault_tolerance_checkpoint_restore(uint64_t group, uint64_t checkpoint);
izs_status_t izs_fault_tolerance_group_get_health(uint64_t group, izs_data_buffer* out_report);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_FAULT_TOLERANCE_H */
