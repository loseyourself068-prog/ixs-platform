#ifndef IZS64_V8_VIRTUAL_MACHINE_H
#define IZS64_V8_VIRTUAL_MACHINE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Virtual Machine. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_virtual_machine_v8_create_machine(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_destroy_machine(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_start_machine(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_stop_machine(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_pause_machine(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_resume_machine(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_reset_machine(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_get_machine_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_get_machine_config(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_set_machine_config(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_enumerate_machines(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_get_console(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_send_console_input(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_get_device_list(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_attach_device(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_detach_device(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_create_checkpoint(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_restore_checkpoint(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_get_resource_usage(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_virtual_machine_v8_watch_machine(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_VIRTUAL_MACHINE_H */
