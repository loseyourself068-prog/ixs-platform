#ifndef IZS64_PRINTING_H
#define IZS64_PRINTING_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Printing, print queues, scanners and document acquisition. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_printing_handle_t;

izs_status_t izs_printing_print_enumerate_devices(izs_data_buffer* out_devices);
izs_status_t izs_printing_print_get_device_info(uint32_t device_id, izs_data_buffer* out_info);
izs_status_t izs_printing_print_create_job(uint32_t device_id, const izs_data_buffer* options, uint64_t* out_job);
izs_status_t izs_printing_print_write_job_data(uint64_t job, const void* data, uint64_t size);
izs_status_t izs_printing_print_submit_job(uint64_t job);
izs_status_t izs_printing_print_cancel_job(uint64_t job);
izs_status_t izs_printing_print_get_job_status(uint64_t job, izs_data_buffer* out_status);
izs_status_t izs_printing_print_get_capabilities(uint32_t device_id, izs_data_buffer* out_caps);
izs_status_t izs_printing_scan_enumerate_devices(izs_data_buffer* out_devices);
izs_status_t izs_printing_scan_start_session(uint32_t device_id, const izs_data_buffer* options, uint64_t* out_session);
izs_status_t izs_printing_scan_read_page(uint64_t session, izs_data_buffer* out_page);
izs_status_t izs_printing_scan_end_session(uint64_t session);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_PRINTING_H */
