#ifndef IZS64_RESOURCE_GOVERNANCE_H
#define IZS64_RESOURCE_GOVERNANCE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Resource Governance. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_resource_group_create(const izs_resource_limits* limits, uint64_t* out_group);
izs_status_t izs_resource_group_destroy(uint64_t group);
izs_status_t izs_resource_group_set_limits(uint64_t group, const izs_resource_limits* limits);
izs_status_t izs_resource_group_get_usage(uint64_t group, izs_resource_usage* out_usage);
izs_status_t izs_resource_group_assign_process(uint64_t group, izs_process_handle_t process);
izs_status_t izs_resource_group_enumerate(izs_data_buffer* out_groups);
izs_status_t izs_resource_policy_apply(uint64_t group, uint32_t policy);
izs_status_t izs_resource_pressure_query(uint32_t resource_type, uint32_t* out_level);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_RESOURCE_GOVERNANCE_H */
