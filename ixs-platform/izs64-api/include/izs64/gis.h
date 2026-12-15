#ifndef IZS64_GIS_H
#define IZS64_GIS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Geospatial and GIS services. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_gis_dataset_open(const char* uri, uint32_t flags, izs_gis_dataset_t* out_dataset);
izs_status_t izs_gis_dataset_get_metadata(izs_gis_dataset_t dataset, izs_data_buffer* out_metadata);
izs_status_t izs_gis_layer_list(izs_gis_dataset_t dataset, izs_data_buffer* out_layers);
izs_status_t izs_gis_feature_query(izs_gis_dataset_t dataset, const izs_gis_query* query, izs_data_buffer* out_features);
izs_status_t izs_gis_coordinate_transform(uint32_t source_crs, uint32_t target_crs, const double* input_xy, uint64_t count, double* output_xy);
izs_status_t izs_gis_raster_read(izs_gis_dataset_t dataset, const izs_gis_raster_window* window, izs_data_buffer* out_pixels);
izs_status_t izs_gis_dataset_create(const izs_gis_dataset_config* config, izs_gis_dataset_t* out_dataset);
izs_status_t izs_gis_dataset_close(izs_gis_dataset_t dataset);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_GIS_H */
