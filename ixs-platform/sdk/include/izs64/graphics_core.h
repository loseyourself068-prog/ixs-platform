#ifndef IZS64_GRAPHICS_CORE_H
#define IZS64_GRAPHICS_CORE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Graphics Core and GPU Resource Management. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_gpu_enumerate(izs_data_buffer* out_devices);
izs_status_t izs_gpu_get_info(uint64_t device_id, izs_gpu_info* out_info);
izs_status_t izs_gpu_queue_create(uint64_t device_id, uint32_t queue_type, uint64_t* out_queue);
izs_status_t izs_gpu_queue_submit(uint64_t queue, const void* commands, uint64_t command_size);
izs_status_t izs_gpu_resource_create(uint64_t device_id, const izs_gpu_resource_desc* desc, uint64_t* out_resource);
izs_status_t izs_gpu_resource_release(uint64_t resource);
izs_status_t izs_shader_module_create(uint64_t device_id, const void* code, uint64_t code_size, uint64_t* out_shader);
izs_status_t izs_gpu_fence_wait(uint64_t fence, uint64_t timeout_ns);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_GRAPHICS_CORE_H */
