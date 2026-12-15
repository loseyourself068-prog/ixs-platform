#ifndef IZS64_FAULT_MANAGEMENT_H
#define IZS64_FAULT_MANAGEMENT_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Error and Fault Management. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_error_describe(izs_status_t status, izs_error_info* out_info);
izs_status_t izs_error_get_context(uint64_t error_id, izs_data_buffer* out_context);
izs_status_t izs_fault_register_handler(uint32_t fault_class, uint64_t callback_token);
izs_status_t izs_fault_unregister_handler(uint64_t registration);
izs_status_t izs_fault_get_report(uint64_t fault_id, izs_data_buffer* out_report);
izs_status_t izs_fault_isolation_query(uint64_t object, uint32_t* out_isolated);
izs_status_t izs_recovery_plan_create(uint64_t fault_id, uint64_t* out_plan);
izs_status_t izs_recovery_plan_execute(uint64_t plan);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_FAULT_MANAGEMENT_H */
