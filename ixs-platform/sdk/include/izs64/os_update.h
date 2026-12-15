#ifndef IZS64_OS_UPDATE_H
#define IZS64_OS_UPDATE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Operating System Update. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_update_check(uint32_t channel, uint64_t* out_job);
izs_status_t izs_update_get_manifest(uint64_t job, izs_data_buffer* out_manifest);
izs_status_t izs_update_download(uint64_t job);
izs_status_t izs_update_verify(uint64_t job, uint32_t* out_result);
izs_status_t izs_update_stage(uint64_t job);
izs_status_t izs_update_commit(uint64_t job);
izs_status_t izs_update_rollback(uint64_t transaction);
izs_status_t izs_update_get_progress(uint64_t job, uint32_t* out_percent);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_OS_UPDATE_H */
