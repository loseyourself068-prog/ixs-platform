#ifndef IZS64_VIRTUALIZATION_H
#define IZS64_VIRTUALIZATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Virtual machines, isolated containers and virtual devices. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_virtualization_handle_t;

izs_status_t izs_virtualization_vm_enumerate(izs_data_buffer* out_vms);
izs_status_t izs_virtualization_vm_create(const izs_data_buffer* config, uint64_t* out_vm);
izs_status_t izs_virtualization_vm_destroy(uint64_t vm);
izs_status_t izs_virtualization_vm_start(uint64_t vm);
izs_status_t izs_virtualization_vm_pause(uint64_t vm);
izs_status_t izs_virtualization_vm_resume(uint64_t vm);
izs_status_t izs_virtualization_vm_get_state(uint64_t vm, izs_data_buffer* out_state);
izs_status_t izs_virtualization_vm_set_resource_limits(uint64_t vm, const izs_data_buffer* limits);
izs_status_t izs_virtualization_vm_snapshot_create(uint64_t vm, const char* name, uint64_t* out_snapshot);
izs_status_t izs_virtualization_vm_snapshot_restore(uint64_t vm, uint64_t snapshot);
izs_status_t izs_virtualization_vm_attach_device(uint64_t vm, uint32_t device_id);
izs_status_t izs_virtualization_vm_detach_device(uint64_t vm, uint32_t device_id);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_VIRTUALIZATION_H */
