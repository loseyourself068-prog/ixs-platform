#ifndef IZS64_BOOT_FIRMWARE_H
#define IZS64_BOOT_FIRMWARE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Boot and Firmware Management. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_boot_get_info(izs_boot_info* out_info);
izs_status_t izs_boot_get_entries(izs_data_buffer* out_entries);
izs_status_t izs_boot_select_entry(uint64_t entry_id);
izs_status_t izs_boot_get_mode(uint32_t* out_mode);
izs_status_t izs_firmware_enumerate(izs_data_buffer* out_items);
izs_status_t izs_firmware_get_info(uint64_t firmware_id, izs_firmware_info* out_info);
izs_status_t izs_firmware_stage_update(const void* image, uint64_t image_size, uint64_t* out_update);
izs_status_t izs_firmware_get_update_state(uint64_t update, uint32_t* out_state);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_BOOT_FIRMWARE_H */
