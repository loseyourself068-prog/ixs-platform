#ifndef IZS64_ABI_MANAGEMENT_H
#define IZS64_ABI_MANAGEMENT_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* ABI and Compatibility Management. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_abi_query_version(uint32_t* out_major, uint32_t* out_minor, uint32_t* out_patch);
izs_status_t izs_abi_negotiate(const izs_abi_requirements* requirements, izs_abi_result* out_result);
izs_status_t izs_abi_feature_query(uint64_t feature_id, uint32_t* out_supported);
izs_status_t izs_abi_deprecation_query(uint64_t api_id, izs_deprecation_info* out_info);
izs_status_t izs_abi_symbol_resolve(const char* symbol, uint32_t version, uint64_t* out_address);
izs_status_t izs_abi_contract_validate(const void* contract, uint64_t contract_size, uint32_t* out_result);
izs_status_t izs_abi_module_enumerate(izs_data_buffer* out_modules);
izs_status_t izs_abi_compatibility_report(uint64_t module, izs_data_buffer* out_report);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_ABI_MANAGEMENT_H */
