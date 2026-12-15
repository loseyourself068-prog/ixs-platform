#ifndef IZS64_PACKAGE_H
#define IZS64_PACKAGE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Package installation, updates, signatures and dependency resolution. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_package_handle_t;

izs_status_t izs_package_package_catalog_search(const char* query, izs_data_buffer* out_results);
izs_status_t izs_package_package_get_metadata(const char* package_id, izs_data_buffer* out_metadata);
izs_status_t izs_package_package_verify_signature(const char* package_path, izs_data_buffer* out_report);
izs_status_t izs_package_package_install_begin(const char* package_path, uint64_t* out_transaction);
izs_status_t izs_package_package_install_commit(uint64_t transaction);
izs_status_t izs_package_package_install_rollback(uint64_t transaction);
izs_status_t izs_package_package_uninstall(const char* package_id, uint32_t flags);
izs_status_t izs_package_package_update_check(const char* package_id, izs_data_buffer* out_updates);
izs_status_t izs_package_package_update_apply(const char* package_id, const char* version);
izs_status_t izs_package_package_list_installed(izs_data_buffer* out_packages);
izs_status_t izs_package_package_resolve_dependencies(const char* package_id, izs_data_buffer* out_plan);
izs_status_t izs_package_package_get_permissions(const char* package_id, izs_data_buffer* out_permissions);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_PACKAGE_H */
