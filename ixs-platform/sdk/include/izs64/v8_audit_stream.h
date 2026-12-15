#ifndef IZS64_V8_AUDIT_STREAM_H
#define IZS64_V8_AUDIT_STREAM_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Audit Stream. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_audit_stream_v8_create_stream(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_destroy_stream(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_open_stream(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_close_stream(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_append_record(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_read_records(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_query_records(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_set_filter(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_get_filter(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_set_retention(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_get_retention(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_rotate_stream(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_verify_chain(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_export_stream(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_import_stream(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_get_stream_stats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_subscribe_stream(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_unsubscribe_stream(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_seal_stream(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_audit_stream_v8_verify_seal(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_AUDIT_STREAM_H */
