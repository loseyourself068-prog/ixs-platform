#ifndef IZS64_STORAGE_ADVANCED_H
#define IZS64_STORAGE_ADVANCED_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Advanced Storage Management. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_storage_device_enumerate(izs_data_buffer* out_devices);
izs_status_t izs_storage_device_get_info(uint64_t device, izs_storage_info* out_info);
izs_status_t izs_storage_pool_create(const izs_storage_pool_desc* desc, uint64_t* out_pool);
izs_status_t izs_storage_pool_destroy(uint64_t pool);
izs_status_t izs_storage_pool_get_status(uint64_t pool, uint32_t* out_state);
izs_status_t izs_storage_volume_snapshot(uint64_t volume, uint64_t* out_snapshot);
izs_status_t izs_storage_volume_trim(uint64_t volume);
izs_status_t izs_storage_health_query(uint64_t device, izs_storage_health* out_health);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_STORAGE_ADVANCED_H */
