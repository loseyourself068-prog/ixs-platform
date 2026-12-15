#ifndef IZS64_V8_SEARCH_INDEX_H
#define IZS64_V8_SEARCH_INDEX_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Search Index. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_search_index_v8_create_index(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_destroy_index(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_open_index(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_close_index(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_add_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_update_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_remove_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_commit_index(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_optimize_index(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_query_index(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_suggest_terms(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_get_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_get_term_stats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_get_index_stats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_set_analyzer(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_get_analyzer(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_begin_snapshot(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_end_snapshot(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_watch_index(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_search_index_v8_unwatch_index(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_SEARCH_INDEX_H */
