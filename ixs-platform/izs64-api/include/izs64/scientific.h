#ifndef IZS64_SCIENTIFIC_H
#define IZS64_SCIENTIFIC_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Scientific and high-performance computing. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_scientific_compute_context_create(uint32_t backend, uint32_t flags, izs_compute_context_t* out_context);
izs_status_t izs_scientific_compute_context_destroy(izs_compute_context_t context);
izs_status_t izs_scientific_buffer_create(izs_compute_context_t context, uint64_t size, uint32_t flags, izs_compute_buffer_t* out_buffer);
izs_status_t izs_scientific_buffer_map(izs_compute_buffer_t buffer, uint32_t access, void** out_pointer);
izs_status_t izs_scientific_buffer_unmap(izs_compute_buffer_t buffer, void* pointer);
izs_status_t izs_scientific_kernel_load(izs_compute_context_t context, const void* code, uint64_t size, izs_compute_kernel_t* out_kernel);
izs_status_t izs_scientific_kernel_dispatch(izs_compute_kernel_t kernel, uint32_t x, uint32_t y, uint32_t z);
izs_status_t izs_scientific_queue_wait(izs_compute_context_t context, uint64_t timeout_ns);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_SCIENTIFIC_H */
