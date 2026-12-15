#ifndef IZS64_V8_DATABASE_SCHEMA_H
#define IZS64_V8_DATABASE_SCHEMA_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Database Schema. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_database_schema_v8_enumerate_schemas(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_get_schema_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_create_schema(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_drop_schema(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_enumerate_tables(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_get_table_schema(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_create_table(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_alter_table(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_drop_table(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_enumerate_indexes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_create_index(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_drop_index(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_enumerate_constraints(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_add_constraint(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_drop_constraint(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_validate_schema(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_diff_schema(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_apply_migration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_rollback_migration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_schema_v8_export_schema(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_DATABASE_SCHEMA_H */
