#ifndef IZS64_DISPLAY_H
#define IZS64_DISPLAY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Display topology, modes, color and HDR management. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_display_handle_t;

izs_status_t izs_display_display_enumerate(izs_data_buffer* out_displays);
izs_status_t izs_display_display_get_info(uint32_t display_id, izs_data_buffer* out_info);
izs_status_t izs_display_display_get_modes(uint32_t display_id, izs_data_buffer* out_modes);
izs_status_t izs_display_display_set_mode(uint32_t display_id, uint32_t mode_id);
izs_status_t izs_display_display_get_refresh_rate(uint32_t display_id, uint32_t* out_millihertz);
izs_status_t izs_display_display_set_refresh_rate(uint32_t display_id, uint32_t millihertz);
izs_status_t izs_display_display_get_hdr_state(uint32_t display_id, uint32_t* out_state);
izs_status_t izs_display_display_set_hdr_state(uint32_t display_id, uint32_t state);
izs_status_t izs_display_display_get_color_profile(uint32_t display_id, izs_data_buffer* out_profile);
izs_status_t izs_display_display_set_color_profile(uint32_t display_id, const char* profile_id);
izs_status_t izs_display_display_set_brightness(uint32_t display_id, uint32_t level);
izs_status_t izs_display_display_get_topology(izs_data_buffer* out_topology);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_DISPLAY_H */
