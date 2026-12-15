#ifndef IZS64_V8_CONFIGURATION_SCHEMA_H
#define IZS64_V8_CONFIGURATION_SCHEMA_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Configuration Schema. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_configuration_schema_v8_register_schema(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_unregister_schema(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_get_schema(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_validate_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_apply_defaults(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_migrate_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_diff_documents(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_merge_documents(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_watch_changes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_unwatch_changes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_begin_transaction(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_commit_transaction(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_rollback_transaction(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_get_revision(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_list_namespaces(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_get_namespace_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_export_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_import_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_lock_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_configuration_schema_v8_unlock_document(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_CONFIGURATION_SCHEMA_H */
