#ifndef IZS64_APP_LIFECYCLE_H
#define IZS64_APP_LIFECYCLE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Application Lifecycle. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_app_install(const char* package_path, uint64_t* out_app);
izs_status_t izs_app_uninstall(uint64_t app, uint32_t flags);
izs_status_t izs_app_launch(uint64_t app, const void* launch_info, uint64_t* out_process);
izs_status_t izs_app_stop(uint64_t app);
izs_status_t izs_app_get_state(uint64_t app, uint32_t* out_state);
izs_status_t izs_app_list(izs_data_buffer* out_apps);
izs_status_t izs_app_repair(uint64_t app);
izs_status_t izs_app_set_default_handler(const char* content_type, uint64_t app);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_APP_LIFECYCLE_H */
