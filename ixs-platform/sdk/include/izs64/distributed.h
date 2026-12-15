#ifndef IZS64_DISTRIBUTED_H
#define IZS64_DISTRIBUTED_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Distributed computing and cluster coordination. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_distributed_cluster_discover(const izs_cluster_query* query, izs_data_buffer* out_nodes);
izs_status_t izs_distributed_cluster_connect(const char* endpoint, izs_cluster_node_t* out_node);
izs_status_t izs_distributed_job_submit(izs_cluster_node_t node, const izs_distributed_job* job, uint64_t* out_job_id);
izs_status_t izs_distributed_job_cancel(izs_cluster_node_t node, uint64_t job_id);
izs_status_t izs_distributed_job_status(izs_cluster_node_t node, uint64_t job_id, izs_data_buffer* out_status);
izs_status_t izs_distributed_object_put(izs_cluster_node_t node, const char* key, const void* data, uint64_t size);
izs_status_t izs_distributed_object_get(izs_cluster_node_t node, const char* key, izs_data_buffer* out_data);
izs_status_t izs_distributed_cluster_disconnect(izs_cluster_node_t node);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_DISTRIBUTED_H */
