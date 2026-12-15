#ifndef IZS64_V8_SCANNER_PIPELINE_H
#define IZS64_V8_SCANNER_PIPELINE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Scanner Pipeline. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_scanner_pipeline_v8_enumerate_scanners(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_get_scanner_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_open_scanner(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_close_scanner(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_get_capabilities(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_set_parameters(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_get_parameters(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_begin_scan(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_read_scan_data(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_end_scan(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_cancel_scan(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_get_scan_status(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_set_area(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_get_area(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_set_resolution(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_get_resolution(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_set_color_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_get_color_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_watch_scan(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_scanner_pipeline_v8_unwatch_scan(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_SCANNER_PIPELINE_H */
