#ifndef IZS64_V8_PERFORMANCE_COUNTERS_H
#define IZS64_V8_PERFORMANCE_COUNTERS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Performance Counters. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_performance_counters_v8_enumerate_counters(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_get_counter_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_open_counter_set(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_close_counter_set(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_read_counter(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_read_counter_batch(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_configure_sampling(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_get_sampling_config(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_start_sampling(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_stop_sampling(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_get_sample_buffer(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_clear_sample_buffer(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_get_aggregate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_reset_aggregate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_export_samples(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_get_overflow_count(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_set_privacy_filter(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_get_privacy_filter(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_watch_counters(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_performance_counters_v8_unwatch_counters(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_PERFORMANCE_COUNTERS_H */
