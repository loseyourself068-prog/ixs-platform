#ifndef IZS64_CONTAINERS_H
#define IZS64_CONTAINERS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* System Containers: Isolated container lifecycle, namespaces, resource limits, image metadata and health reporting. */
/* ABI declarations only. Implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_containers_container_create(const izs_data_buffer* specification, uint64_t* out_container);
izs_status_t izs_containers_container_destroy(uint64_t container);
izs_status_t izs_containers_container_start(uint64_t container);
izs_status_t izs_containers_container_stop(uint64_t container, uint64_t timeout_ms);
izs_status_t izs_containers_container_pause(uint64_t container);
izs_status_t izs_containers_container_resume(uint64_t container);
izs_status_t izs_containers_container_set_resource_limits(uint64_t container, const izs_data_buffer* limits);
izs_status_t izs_containers_container_set_namespace_policy(uint64_t container, const izs_data_buffer* policy);
izs_status_t izs_containers_container_get_state(uint64_t container, izs_data_buffer* out_state);
izs_status_t izs_containers_container_get_metrics(uint64_t container, izs_data_buffer* out_metrics);
izs_status_t izs_containers_container_image_inspect(const char* image_reference, izs_data_buffer* out_metadata);
izs_status_t izs_containers_container_image_verify(const char* image_reference, izs_data_buffer* out_verification);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_CONTAINERS_H */
