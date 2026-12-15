#ifndef IZS64_V8_IMAGE_PIPELINE_H
#define IZS64_V8_IMAGE_PIPELINE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Image Pipeline. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_image_pipeline_v8_create_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_destroy_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_add_node(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_remove_node(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_connect_nodes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_disconnect_nodes(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_get_node_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_set_node_parameter(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_get_node_parameter(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_validate_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_compile_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_execute_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_cancel_execution(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_get_execution_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_get_execution_result(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_set_tile_size(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_get_memory_estimate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_export_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_import_graph(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_image_pipeline_v8_watch_execution(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_IMAGE_PIPELINE_H */
