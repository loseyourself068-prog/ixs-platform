#ifndef IZS64_V7_DISTRIBUTED_COMMUNICATION_H
#define IZS64_V7_DISTRIBUTED_COMMUNICATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v7: Distributed Communication. Draft declarations; payload schemas are versioned per operation. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_distributed_communication_ext_create(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_destroy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_open(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_close(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_get_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_query(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_configure(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_validate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_enumerate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_subscribe(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_unsubscribe(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_export_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_distributed_communication_ext_import_state(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V7_DISTRIBUTED_COMMUNICATION_H */
