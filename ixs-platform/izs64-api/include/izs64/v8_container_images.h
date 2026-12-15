#ifndef IZS64_V8_CONTAINER_IMAGES_H
#define IZS64_V8_CONTAINER_IMAGES_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Container Images. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_container_images_v8_create_image(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_destroy_image(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_inspect_image(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_verify_image(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_sign_image(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_get_manifest(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_set_manifest(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_add_layer(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_remove_layer(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_enumerate_layers(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_get_layer_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_export_image(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_import_image(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_squash_layers(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_diff_images(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_tag_image(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_remove_tag(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_get_usage(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_prune_images(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_container_images_v8_watch_images(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_CONTAINER_IMAGES_H */
