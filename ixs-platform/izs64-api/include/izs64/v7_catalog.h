#ifndef IZS64_V7_CATALOG_H
#define IZS64_V7_CATALOG_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v7 catalog discovery and ABI negotiation. Draft declarations only. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_catalog_v7_get_revision(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_get_module_count(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_get_module_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_find_module(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_get_api_count(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_find_api(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_get_api_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_query_capabilities(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_negotiate_abi(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_get_schema_version(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_validate_request(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_validate_response(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_get_deprecation_status(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_catalog_v7_get_compatibility_report(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V7_CATALOG_H */
