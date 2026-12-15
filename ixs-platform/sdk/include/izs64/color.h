#ifndef IZS64_COLOR_H
#define IZS64_COLOR_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Professional color management. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_color_profile_enumerate(izs_data_buffer* out_profiles);
izs_status_t izs_color_profile_open(const char* path, izs_color_profile_t* out_profile);
izs_status_t izs_color_transform_create(izs_color_profile_t source, izs_color_profile_t destination, uint32_t intent, izs_color_transform_t* out_transform);
izs_status_t izs_color_transform_apply(izs_color_transform_t transform, const void* input, void* output, uint64_t pixel_count, uint32_t format);
izs_status_t izs_color_display_get_profile(uint64_t display_id, izs_color_profile_t* out_profile);
izs_status_t izs_color_proof_configure(izs_color_transform_t transform, const izs_color_proof_config* config);
izs_status_t izs_color_profile_validate(izs_color_profile_t profile, izs_data_buffer* out_report);
izs_status_t izs_color_transform_destroy(izs_color_transform_t transform);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_COLOR_H */
