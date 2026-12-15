#ifndef IZS64_ENTERPRISE_H
#define IZS64_ENTERPRISE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Enterprise policy and managed-device controls. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_enterprise_policy_get(const char* policy_key, izs_data_buffer* out_value);
izs_status_t izs_enterprise_policy_set_local(const char* policy_key, const void* value, uint64_t size);
izs_status_t izs_enterprise_device_get_compliance(izs_data_buffer* out_report);
izs_status_t izs_enterprise_device_enroll(const izs_device_enrollment_info* info, izs_enrollment_t* out_enrollment);
izs_status_t izs_enterprise_device_unenroll(izs_enrollment_t enrollment, uint32_t flags);
izs_status_t izs_enterprise_audit_query(const izs_audit_query* query, izs_data_buffer* out_records);
izs_status_t izs_enterprise_app_restriction_set(uint64_t app_id, const izs_app_restriction* restriction);
izs_status_t izs_enterprise_managed_config_get(uint64_t app_id, izs_data_buffer* out_config);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_ENTERPRISE_H */
