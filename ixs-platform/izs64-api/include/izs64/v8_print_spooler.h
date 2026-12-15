#ifndef IZS64_V8_PRINT_SPOOLER_H
#define IZS64_V8_PRINT_SPOOLER_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Print Spooler. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_print_spooler_v8_create_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_destroy_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_get_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_enumerate_queues(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_submit_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_cancel_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_pause_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_resume_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_get_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_enumerate_jobs(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_set_job_priority(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_get_job_status(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_hold_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_release_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_retry_job(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_purge_completed(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_get_queue_stats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_watch_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_unwatch_queue(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_print_spooler_v8_export_job(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_PRINT_SPOOLER_H */
