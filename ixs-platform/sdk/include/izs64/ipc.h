#ifndef IZS64_IPC_H
#define IZS64_IPC_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Inter-process communication. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_ipc_channel_create(uint32_t flags, izs_ipc_channel_t* out_channel);
izs_status_t izs_ipc_channel_connect(const char* endpoint, uint32_t flags, izs_ipc_channel_t* out_channel);
izs_status_t izs_ipc_channel_send(izs_ipc_channel_t channel, const void* data, uint64_t size, uint64_t timeout_ns);
izs_status_t izs_ipc_channel_receive(izs_ipc_channel_t channel, izs_data_buffer* out_message, uint64_t timeout_ns);
izs_status_t izs_ipc_channel_close(izs_ipc_channel_t channel);
izs_status_t izs_ipc_shared_memory_create(uint64_t size, uint32_t permissions, izs_shared_memory_t* out_memory);
izs_status_t izs_ipc_shared_memory_map(izs_shared_memory_t memory, uint32_t access, void** out_address);
izs_status_t izs_ipc_shared_memory_unmap(izs_shared_memory_t memory, void* address);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_IPC_H */
