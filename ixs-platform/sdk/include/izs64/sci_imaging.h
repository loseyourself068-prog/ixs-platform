#ifndef IZS64_SCI_IMAGING_H
#define IZS64_SCI_IMAGING_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Scientific imaging and measurement. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_sci_imaging_image_open(const char* path, uint32_t flags, izs_sci_image_t* out_image);
izs_status_t izs_sci_imaging_image_get_metadata(izs_sci_image_t image, izs_data_buffer* out_metadata);
izs_status_t izs_sci_imaging_calibration_apply(izs_sci_image_t image, const izs_sci_calibration* calibration);
izs_status_t izs_sci_imaging_denoise(izs_sci_image_t image, const izs_sci_denoise_config* config);
izs_status_t izs_sci_imaging_segment(izs_sci_image_t image, const izs_sci_segment_config* config, izs_data_buffer* out_regions);
izs_status_t izs_sci_imaging_measure(izs_sci_image_t image, const izs_sci_measurement* request, izs_data_buffer* out_result);
izs_status_t izs_sci_imaging_export(izs_sci_image_t image, const char* path, uint32_t format);
izs_status_t izs_sci_imaging_image_close(izs_sci_image_t image);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_SCI_IMAGING_H */
