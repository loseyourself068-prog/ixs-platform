#ifndef IZS64_APP_COMPATIBILITY_H
#define IZS64_APP_COMPATIBILITY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Application Compatibility. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_compat_environment_query(izs_data_buffer* out_environment);
izs_status_t izs_compat_capability_query(const char* capability, uint32_t* out_supported);
izs_status_t izs_compat_requirements_validate(const void* requirements, uint64_t size, izs_data_buffer* out_report);
izs_status_t izs_compat_profile_create(const char* name, uint64_t* out_profile);
izs_status_t izs_compat_profile_set_flags(uint64_t profile, uint64_t flags);
izs_status_t izs_compat_profile_apply(uint64_t app, uint64_t profile);
izs_status_t izs_compat_profile_remove(uint64_t app);
izs_status_t izs_compat_runtime_select(uint64_t app, izs_data_buffer* out_runtime);
izs_status_t izs_compat_api_level_query(uint32_t* out_level);
izs_status_t izs_compat_deprecated_api_report(uint64_t app, izs_data_buffer* out_report);
izs_status_t izs_compat_compatibility_test_start(uint64_t app, uint64_t* out_test);
izs_status_t izs_compat_compatibility_test_result(uint64_t test, izs_data_buffer* out_result);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_APP_COMPATIBILITY_H */
