#ifndef IZS64_V8_CRASH_REPORTING_H
#define IZS64_V8_CRASH_REPORTING_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Crash Reporting. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_crash_reporting_v8_create_report(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_get_report(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_enumerate_reports(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_delete_report(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_redact_report(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_set_collection_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_get_collection_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_capture_context(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_attach_dump(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_detach_dump(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_symbolicate_report(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_classify_failure(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_get_failure_signature(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_group_similar_reports(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_export_report(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_import_report(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_set_expiry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_get_expiry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_watch_reports(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_crash_reporting_v8_unwatch_reports(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_CRASH_REPORTING_H */
