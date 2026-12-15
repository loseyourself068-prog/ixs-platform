#ifndef IZS64_GPU_COMPUTE_H
#define IZS64_GPU_COMPUTE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* GPU Compute: Device discovery, compute queues, memory objects, command submission and synchronization. */
/* ABI declarations only. Implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_gpu_compute_device_enumerate(izs_data_buffer* out_devices);
izs_status_t izs_gpu_compute_device_open(uint64_t device_id, uint64_t* out_device);
izs_status_t izs_gpu_compute_device_close(uint64_t device);
izs_status_t izs_gpu_compute_queue_create(uint64_t device, const izs_data_buffer* queue_info, uint64_t* out_queue);
izs_status_t izs_gpu_compute_queue_destroy(uint64_t queue);
izs_status_t izs_gpu_compute_buffer_create(uint64_t device, uint64_t size_bytes, uint32_t usage, uint64_t* out_buffer);
izs_status_t izs_gpu_compute_buffer_destroy(uint64_t buffer);
izs_status_t izs_gpu_compute_buffer_map(uint64_t buffer, uint64_t offset, uint64_t length, void** out_address);
izs_status_t izs_gpu_compute_buffer_unmap(uint64_t buffer);
izs_status_t izs_gpu_compute_command_submit(uint64_t queue, const izs_data_buffer* command_list, uint64_t* out_fence);
izs_status_t izs_gpu_compute_fence_wait(uint64_t fence, uint64_t timeout_ns);
izs_status_t izs_gpu_compute_device_get_properties(uint64_t device, izs_data_buffer* out_properties);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_GPU_COMPUTE_H */
