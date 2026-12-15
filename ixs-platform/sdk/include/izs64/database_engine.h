#ifndef IZS64_DATABASE_ENGINE_H
#define IZS64_DATABASE_ENGINE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Database Engine: Transactional database sessions, schema migration, query plans, snapshots and integrity checks. */
/* ABI declarations only. Implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_database_engine_engine_open(const izs_data_buffer* configuration, uint64_t* out_engine);
izs_status_t izs_database_engine_engine_close(uint64_t engine);
izs_status_t izs_database_engine_session_begin(uint64_t engine, uint32_t isolation_level, uint64_t* out_session);
izs_status_t izs_database_engine_session_commit(uint64_t session);
izs_status_t izs_database_engine_session_rollback(uint64_t session);
izs_status_t izs_database_engine_schema_apply_migration(uint64_t engine, const izs_data_buffer* migration, uint64_t* out_version);
izs_status_t izs_database_engine_query_prepare(uint64_t session, const char* query_text, uint64_t* out_statement);
izs_status_t izs_database_engine_query_bind_value(uint64_t statement, uint32_t parameter_index, const izs_data_buffer* value);
izs_status_t izs_database_engine_query_execute(uint64_t statement, uint64_t* out_cursor);
izs_status_t izs_database_engine_cursor_fetch(uint64_t cursor, uint32_t max_rows, izs_data_buffer* out_rows);
izs_status_t izs_database_engine_snapshot_create(uint64_t engine, uint64_t* out_snapshot);
izs_status_t izs_database_engine_integrity_check(uint64_t engine, izs_data_buffer* out_report);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_DATABASE_ENGINE_H */
