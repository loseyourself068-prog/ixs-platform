#ifndef IZS64_COMPOSITOR_H
#define IZS64_COMPOSITOR_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Window compositor and workspace management. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_compositor_workspace_create(const char* name, izs_workspace_t* out_workspace);
izs_status_t izs_compositor_workspace_switch(izs_workspace_t workspace);
izs_status_t izs_compositor_window_set_z_order(izs_window_handle_t window, int32_t order);
izs_status_t izs_compositor_window_set_opacity(izs_window_handle_t window, float opacity);
izs_status_t izs_compositor_window_set_transform(izs_window_handle_t window, const izs_transform2d* transform);
izs_status_t izs_compositor_surface_create(const izs_surface_config* config, izs_surface_t* out_surface);
izs_status_t izs_compositor_surface_present(izs_surface_t surface, uint64_t frame_id);
izs_status_t izs_compositor_compositor_get_caps(izs_data_buffer* out_caps);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_COMPOSITOR_H */
