#ifndef IZS64_V8_DATABASE_REPLICATION_H
#define IZS64_V8_DATABASE_REPLICATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Database Replication. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_database_replication_v8_create_channel(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_destroy_channel(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_configure_channel(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_get_channel_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_start_replication(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_stop_replication(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_pause_replication(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_resume_replication(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_get_lag(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_get_peer_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_add_peer(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_remove_peer(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_promote_replica(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_demote_replica(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_resolve_conflict(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_get_conflicts(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_set_consistency_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_get_consistency_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_watch_replication(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_database_replication_v8_unwatch_replication(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_DATABASE_REPLICATION_H */
