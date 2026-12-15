#ifndef IZS64_DRIVER_FRAMEWORK_H
#define IZS64_DRIVER_FRAMEWORK_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Driver Framework. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_driver_enumerate(izs_data_buffer* out_drivers);
izs_status_t izs_driver_get_info(uint64_t driver, izs_driver_info* out_info);
izs_status_t izs_driver_load(const char* package_id, uint64_t* out_driver);
izs_status_t izs_driver_unload(uint64_t driver);
izs_status_t izs_driver_restart(uint64_t driver);
izs_status_t izs_driver_get_state(uint64_t driver, uint32_t* out_state);
izs_status_t izs_driver_set_power_state(uint64_t driver, uint32_t state);
izs_status_t izs_driver_isolation_set(uint64_t driver, uint32_t enabled);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_DRIVER_FRAMEWORK_H */
