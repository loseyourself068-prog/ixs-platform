#ifndef IZS64_DISTRIBUTED_STORAGE_H
#define IZS64_DISTRIBUTED_STORAGE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Distributed Storage: Replica placement, consistency policy, quorum operations, shard metadata and repair orchestration. */
/* ABI declarations only. Implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_distributed_storage_cluster_open(const char* cluster_uri, uint64_t* out_cluster);
izs_status_t izs_distributed_storage_cluster_close(uint64_t cluster);
izs_status_t izs_distributed_storage_volume_create(uint64_t cluster, const izs_data_buffer* spec, uint64_t* out_volume);
izs_status_t izs_distributed_storage_volume_delete(uint64_t volume);
izs_status_t izs_distributed_storage_replica_set_policy(uint64_t volume, const izs_data_buffer* policy);
izs_status_t izs_distributed_storage_replica_get_status(uint64_t volume, izs_data_buffer* out_status);
izs_status_t izs_distributed_storage_object_put(uint64_t volume, const char* object_key, const izs_data_buffer* value);
izs_status_t izs_distributed_storage_object_get(uint64_t volume, const char* object_key, izs_data_buffer* out_value);
izs_status_t izs_distributed_storage_object_delete(uint64_t volume, const char* object_key);
izs_status_t izs_distributed_storage_consistency_set(uint64_t volume, uint32_t consistency_mode);
izs_status_t izs_distributed_storage_repair_start(uint64_t volume, const izs_data_buffer* repair_options, uint64_t* out_job);
izs_status_t izs_distributed_storage_repair_get_report(uint64_t job, izs_data_buffer* out_report);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_DISTRIBUTED_STORAGE_H */
