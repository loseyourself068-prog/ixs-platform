#ifndef IZS64_MEMORY_H
#define IZS64_MEMORY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Advanced memory and mapping. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_memory_map(uint64_t size, uint32_t protection, uint32_t flags, void** out_address);
izs_status_t izs_memory_unmap(void* address, uint64_t size);
izs_status_t izs_memory_protect(void* address, uint64_t size, uint32_t protection);
izs_status_t izs_memory_query(const void* address, izs_data_buffer* out_region_info);
izs_status_t izs_memory_lock(void* address, uint64_t size);
izs_status_t izs_memory_unlock(void* address, uint64_t size);
izs_status_t izs_memory_get_page_size(uint64_t* out_page_size);
izs_status_t izs_memory_get_usage(izs_process_handle_t process, izs_data_buffer* out_usage);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_MEMORY_H */
