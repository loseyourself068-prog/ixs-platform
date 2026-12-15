#ifndef IZS64_ACCESS_H
#define IZS64_ACCESS_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Relational Database and Access-style Application API: public ABI declarations only; services require separate implementations. */
#include <stddef.h>
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_db_connection_t;
typedef uint64_t izs_db_database_t;
typedef uint64_t izs_db_schema_t;
typedef uint64_t izs_db_table_t;
typedef uint64_t izs_db_column_t;
typedef uint64_t izs_db_row_t;
typedef uint64_t izs_access_cursor_t;
typedef uint64_t izs_db_statement_t;
typedef uint64_t izs_db_transaction_t;
typedef uint64_t izs_db_index_t;
typedef uint64_t izs_db_relation_t;
typedef uint64_t izs_db_query_t;
typedef uint64_t izs_db_form_t;
typedef uint64_t izs_db_report_t;
typedef uint64_t izs_db_user_t;
typedef uint64_t izs_db_role_t;
typedef uint64_t izs_db_backup_t;
typedef uint64_t izs_db_migration_t;

typedef enum izs_db_type { IZS_DB_NULL=0, IZS_DB_BOOL=1, IZS_DB_INT64=2, IZS_DB_DOUBLE=3, IZS_DB_TEXT=4, IZS_DB_BLOB=5, IZS_DB_DATE=6, IZS_DB_DECIMAL=7, IZS_DB_UUID=8 } izs_db_type;
typedef struct izs_access_value { uint32_t struct_size, type, flags, reserved; int64_t integer_value; double real_value; const void *data; size_t data_size; } izs_access_value;
typedef struct izs_db_column_info { uint32_t struct_size, type, flags, ordinal; char name[128]; uint32_t max_length, precision, scale, reserved; } izs_db_column_info;
typedef struct izs_db_connection_options { uint32_t struct_size, flags, busy_timeout_ms, isolation_level; uint32_t max_connections, cache_pages, enable_foreign_keys, read_only; const char *database_path; } izs_db_connection_options;
typedef struct izs_db_query_options { uint32_t struct_size, flags, max_rows, timeout_ms; uint64_t memory_limit_bytes; } izs_db_query_options;
typedef struct izs_db_constraint_info { uint32_t struct_size, kind, flags, column_count; char name[128]; } izs_db_constraint_info;

/* Database, connection and schema lifecycle (14). */
izs_status_t izs_db_database_create(const char *path, uint32_t flags, izs_db_database_t *out_database);
izs_status_t izs_db_database_open(const char *path, const izs_db_connection_options *options, izs_db_database_t *out_database);
izs_status_t izs_db_database_close(izs_db_database_t database);
izs_status_t izs_db_database_attach(izs_db_database_t database, const char *alias, const char *path);
izs_status_t izs_db_database_detach(izs_db_database_t database, const char *alias);
izs_status_t izs_db_database_integrity_check(izs_db_database_t database, izs_data_buffer *out_report);
izs_status_t izs_db_database_vacuum(izs_db_database_t database, uint32_t flags);
izs_status_t izs_db_database_get_schema(izs_db_database_t database, izs_db_schema_t *out_schema);
izs_status_t izs_db_schema_refresh(izs_db_schema_t schema);
izs_status_t izs_db_schema_table_count(izs_db_schema_t schema, size_t *out_count);
izs_status_t izs_db_schema_get_table(izs_db_schema_t schema, size_t index, izs_db_table_t *out_table);
izs_status_t izs_db_table_create(izs_db_database_t database, const char *sql, izs_db_table_t *out_table);
izs_status_t izs_db_table_drop(izs_db_database_t database, const char *table_name);
izs_status_t izs_db_table_rename(izs_db_table_t table, const char *new_name);

/* Tables, columns, rows and constraints (15). */
izs_status_t izs_db_table_get_name(izs_db_table_t table, izs_data_buffer *out_name);
izs_status_t izs_db_table_column_count(izs_db_table_t table, size_t *out_count);
izs_status_t izs_db_table_get_column(izs_db_table_t table, size_t index, izs_db_column_t *out_column);
izs_status_t izs_db_column_get_info(izs_db_column_t column, izs_db_column_info *out_info);
izs_status_t izs_db_column_add(izs_db_table_t table, const izs_db_column_info *info);
izs_status_t izs_db_column_drop(izs_db_table_t table, const char *name);
izs_status_t izs_db_column_rename(izs_db_table_t table, const char *old_name, const char *new_name);
izs_status_t izs_db_row_insert(izs_db_table_t table, const izs_access_value *values, size_t count, izs_db_row_t *out_row);
izs_status_t izs_db_row_update(izs_db_row_t row, const izs_access_value *values, size_t count);
izs_status_t izs_db_row_delete(izs_db_row_t row);
izs_status_t izs_db_row_get_value(izs_db_row_t row, size_t column, izs_access_value *out_value);
izs_status_t izs_db_row_set_value(izs_db_row_t row, size_t column, const izs_access_value *value);
izs_status_t izs_db_table_row_count(izs_db_table_t table, uint64_t *out_count);
izs_status_t izs_db_constraint_add(izs_db_table_t table, const izs_db_constraint_info *constraint);
izs_status_t izs_db_constraint_drop(izs_db_table_t table, const char *name);

/* SQL statements, query designer and cursors (22). */
izs_status_t izs_db_prepare(izs_db_connection_t connection, const char *sql, izs_db_statement_t *out_statement);
izs_status_t izs_db_bind_null(izs_db_statement_t statement, uint32_t index);
izs_status_t izs_db_bind_int64(izs_db_statement_t statement, uint32_t index, int64_t value);
izs_status_t izs_db_bind_double(izs_db_statement_t statement, uint32_t index, double value);
izs_status_t izs_db_bind_text(izs_db_statement_t statement, uint32_t index, const char *value, size_t length);
izs_status_t izs_db_bind_blob(izs_db_statement_t statement, uint32_t index, const void *value, size_t length);
izs_status_t izs_db_statement_step(izs_db_statement_t statement, uint32_t *out_result);
izs_status_t izs_db_statement_reset(izs_db_statement_t statement);
izs_status_t izs_db_statement_finalize(izs_db_statement_t statement);
izs_status_t izs_db_statement_column_count(izs_db_statement_t statement, size_t *out_count);
izs_status_t izs_db_statement_column_value(izs_db_statement_t statement, size_t column, izs_access_value *out_value);
izs_status_t izs_db_query_create(izs_db_database_t database, izs_db_query_t *out_query);
izs_status_t izs_db_query_set_source(izs_db_query_t query, const char *table_or_view);
izs_status_t izs_db_query_add_field(izs_db_query_t query, const char *expression, const char *alias);
izs_status_t izs_db_query_add_filter(izs_db_query_t query, const char *expression);
izs_status_t izs_db_query_add_sort(izs_db_query_t query, const char *expression, uint32_t direction);
izs_status_t izs_db_query_set_group(izs_db_query_t query, const char *expression);
izs_status_t izs_db_query_compile(izs_db_query_t query, izs_data_buffer *out_sql);
izs_status_t izs_db_query_execute(izs_db_query_t query, const izs_db_query_options *options, izs_access_cursor_t *out_cursor);
izs_status_t izs_db_cursor_next(izs_access_cursor_t cursor, uint8_t *out_has_row);
izs_status_t izs_db_cursor_get_value(izs_access_cursor_t cursor, size_t column, izs_access_value *out_value);
izs_status_t izs_db_cursor_close(izs_access_cursor_t cursor);

/* Transactions, indexes, relations and migrations (14). */
izs_status_t izs_db_transaction_begin(izs_db_connection_t connection, uint32_t isolation, izs_db_transaction_t *out_transaction);
izs_status_t izs_db_transaction_commit(izs_db_transaction_t transaction);
izs_status_t izs_db_transaction_rollback(izs_db_transaction_t transaction);
izs_status_t izs_db_transaction_savepoint(izs_db_transaction_t transaction, const char *name);
izs_status_t izs_db_transaction_rollback_to(izs_db_transaction_t transaction, const char *name);
izs_status_t izs_db_index_create(izs_db_table_t table, const char *name, const char *columns_sql, uint8_t unique);
izs_status_t izs_db_index_drop(izs_db_database_t database, const char *name);
izs_status_t izs_db_relation_create(izs_db_database_t database, const char *name, const char *source_table, const char *target_table, const char *source_key, const char *target_key);
izs_status_t izs_db_relation_drop(izs_db_database_t database, const char *name);
izs_status_t izs_db_relation_validate(izs_db_relation_t relation, uint8_t *out_valid);
izs_status_t izs_db_migration_create(izs_db_database_t database, uint32_t version, izs_db_migration_t *out_migration);
izs_status_t izs_db_migration_add_sql(izs_db_migration_t migration, const char *sql);
izs_status_t izs_db_migration_apply(izs_db_migration_t migration);
izs_status_t izs_db_migration_rollback(izs_db_migration_t migration);

/* Access-style forms, reports and application objects (15). */
izs_status_t izs_db_form_create(izs_db_database_t database, const char *name, izs_db_form_t *out_form);
izs_status_t izs_db_form_open(izs_db_database_t database, const char *name, izs_db_form_t *out_form);
izs_status_t izs_db_form_close(izs_db_form_t form);
izs_status_t izs_db_form_bind_table(izs_db_form_t form, const char *table_name);
izs_status_t izs_db_form_add_control(izs_db_form_t form, uint32_t control_kind, const char *field_name, uint64_t *out_control);
izs_status_t izs_db_form_set_validation(izs_db_form_t form, uint64_t control, const char *expression);
izs_status_t izs_db_form_set_event_handler(izs_db_form_t form, uint64_t control, uint32_t event_kind, const char *action_id);
izs_status_t izs_db_form_submit(izs_db_form_t form);
izs_status_t izs_db_form_revert(izs_db_form_t form);
izs_status_t izs_db_report_create(izs_db_database_t database, const char *name, izs_db_report_t *out_report);
izs_status_t izs_db_report_set_query(izs_db_report_t report, izs_db_query_t query);
izs_status_t izs_db_report_add_group(izs_db_report_t report, const char *field, uint32_t flags);
izs_status_t izs_db_report_add_summary(izs_db_report_t report, const char *expression, uint32_t aggregate);
izs_status_t izs_db_report_render_pdf(izs_db_report_t report, const char *path);
izs_status_t izs_db_report_render_preview(izs_db_report_t report, uint32_t dpi, izs_data_buffer *out_image);

/* Database security, roles, backup and diagnostics (15). */
izs_status_t izs_db_user_create(izs_db_database_t database, const char *name, izs_db_user_t *out_user);
izs_status_t izs_db_user_disable(izs_db_user_t user);
izs_status_t izs_db_role_create(izs_db_database_t database, const char *name, izs_db_role_t *out_role);
izs_status_t izs_db_role_grant(izs_db_role_t role, const char *object_name, uint32_t privileges);
izs_status_t izs_db_role_revoke(izs_db_role_t role, const char *object_name, uint32_t privileges);
izs_status_t izs_db_user_assign_role(izs_db_user_t user, izs_db_role_t role);
izs_status_t izs_db_connection_set_authorizer(izs_db_connection_t connection, const char *policy_id);
izs_status_t izs_db_connection_set_query_limit(izs_db_connection_t connection, uint64_t max_rows, uint64_t max_runtime_ms);
izs_status_t izs_db_backup_create(izs_db_database_t database, const char *path, uint32_t flags, izs_db_backup_t *out_backup);
izs_status_t izs_db_backup_verify(izs_db_backup_t backup, uint8_t *out_valid);
izs_status_t izs_db_backup_restore(izs_db_backup_t backup, const char *target_path, uint32_t flags);
izs_status_t izs_db_backup_close(izs_db_backup_t backup);
izs_status_t izs_db_database_get_stats(izs_db_database_t database, izs_data_buffer *out_stats);
izs_status_t izs_db_database_export_schema(izs_db_database_t database, izs_data_buffer *out_sql);
izs_status_t izs_db_database_analyze(izs_db_database_t database, uint32_t flags, izs_data_buffer *out_report);

#ifdef __cplusplus
}
#endif

#endif /* IZS64_ACCESS_H */
