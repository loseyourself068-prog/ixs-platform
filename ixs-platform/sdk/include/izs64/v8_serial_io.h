#ifndef IZS64_V8_SERIAL_IO_H
#define IZS64_V8_SERIAL_IO_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Serial Io. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_serial_io_v8_enumerate_ports(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_open_port(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_close_port(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_get_port_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_get_line_settings(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_set_line_settings(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_get_modem_lines(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_set_modem_lines(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_read_async(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_write_async(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_cancel_io(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_flush_io(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_set_flow_control(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_get_flow_control(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_set_break_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_get_break_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_get_queue_sizes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_watch_port(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_unwatch_port(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_serial_io_v8_recover_port(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_SERIAL_IO_H */
