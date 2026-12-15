#ifndef IZS64_V8_POLICY_SIMULATION_H
#define IZS64_V8_POLICY_SIMULATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Policy Simulation. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_policy_simulation_v8_create_scenario(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_destroy_scenario(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_add_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_remove_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_set_context(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_get_context(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_evaluate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_evaluate_batch(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_explain_decision(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_get_trace(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_compare_scenarios(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_validate_scenario(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_clone_scenario(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_export_scenario(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_import_scenario(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_set_time_window(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_get_time_window(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_set_subject(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_set_resource(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_policy_simulation_v8_reset_scenario(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_POLICY_SIMULATION_H */
