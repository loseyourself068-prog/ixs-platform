#ifndef IZS64_LICENSING_H
#define IZS64_LICENSING_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Digital Rights and Licensing. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_license_license_store_add(const void* license_data, uint64_t size, uint64_t* out_license);
izs_status_t izs_license_license_store_remove(uint64_t license);
izs_status_t izs_license_license_query(uint64_t license, izs_data_buffer* out_info);
izs_status_t izs_license_license_validate(uint64_t license, uint32_t* out_status);
izs_status_t izs_license_entitlement_check(uint64_t license, const char* feature, uint32_t* out_allowed);
izs_status_t izs_license_activation_begin(uint64_t license, uint64_t* out_request);
izs_status_t izs_license_activation_complete(uint64_t request, const void* response, uint64_t size);
izs_status_t izs_license_deactivation_begin(uint64_t license, uint64_t* out_request);
izs_status_t izs_license_usage_report_create(uint64_t license, izs_data_buffer* out_report);
izs_status_t izs_license_policy_get(uint64_t license, izs_data_buffer* out_policy);
izs_status_t izs_license_policy_set(uint64_t license, const void* policy, uint64_t size);
izs_status_t izs_license_expiration_query(uint64_t license, uint64_t* out_timestamp);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_LICENSING_H */
