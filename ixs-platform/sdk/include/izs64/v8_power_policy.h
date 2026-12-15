#ifndef IZS64_V8_POWER_POLICY_H
#define IZS64_V8_POWER_POLICY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Power Policy. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_power_policy_v8_create_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_destroy_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_get_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_set_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_enumerate_policies(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_validate_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_apply_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_revert_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_get_budget(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_set_budget(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_get_constraints(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_set_constraints(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_get_idle_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_request_idle_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_get_wake_sources(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_set_wake_sources(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_get_energy_estimate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_watch_power_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_unwatch_power_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_power_policy_v8_export_policy(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_POWER_POLICY_H */
