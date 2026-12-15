#ifndef IZS64_ADVANCED_SECURITY_H
#define IZS64_ADVANCED_SECURITY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Advanced Security and Isolation. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_sandbox_create(const izs_sandbox_config* config, uint64_t* out_sandbox);
izs_status_t izs_sandbox_destroy(uint64_t sandbox);
izs_status_t izs_sandbox_set_limits(uint64_t sandbox, const izs_resource_limits* limits);
izs_status_t izs_sandbox_get_status(uint64_t sandbox, uint32_t* out_state);
izs_status_t izs_capability_create(uint64_t object_id, uint64_t rights, uint64_t* out_capability);
izs_status_t izs_capability_revoke(uint64_t capability);
izs_status_t izs_keystore_open(uint32_t scope, uint64_t* out_store);
izs_status_t izs_keystore_close(uint64_t store);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_ADVANCED_SECURITY_H */
