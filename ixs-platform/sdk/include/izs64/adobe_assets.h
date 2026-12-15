#ifndef IZS64_ADOBE_ASSETS_H
#define IZS64_ADOBE_ASSETS_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Creative asset management, metadata, search, fonts, stock licensing references, libraries, presets and batch processing. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_assets_library_t;
typedef uint64_t izs_adobe_assets_asset_t;
typedef uint64_t izs_adobe_assets_collection_t;
typedef uint64_t izs_adobe_assets_font_t;
typedef uint64_t izs_adobe_assets_preset_t;
typedef uint64_t izs_adobe_assets_search_query_t;
typedef uint64_t izs_adobe_asset_library_t;
typedef uint64_t izs_adobe_asset_t;
typedef uint64_t izs_adobe_asset_collection_t;
typedef uint64_t izs_adobe_asset_preset_t;

izs_status_t izs_adobe_assets_asset_library_open(const char* library_id, izs_adobe_asset_library_t* out_library);
izs_status_t izs_adobe_assets_asset_library_create(const char* name, izs_adobe_asset_library_t* out_library);
izs_status_t izs_adobe_assets_asset_library_close(izs_adobe_asset_library_t library);
izs_status_t izs_adobe_assets_asset_import(izs_adobe_asset_library_t library, const char* path, izs_adobe_asset_t* out_asset);
izs_status_t izs_adobe_assets_asset_export(izs_adobe_asset_t asset, const char* path, uint32_t format);
izs_status_t izs_adobe_assets_asset_get_metadata(izs_adobe_asset_t asset, izs_data_buffer* out_metadata);
izs_status_t izs_adobe_assets_asset_set_metadata(izs_adobe_asset_t asset, const izs_data_buffer* metadata);
izs_status_t izs_adobe_assets_asset_generate_thumbnail(izs_adobe_asset_t asset, uint32_t max_width, uint32_t max_height, izs_data_buffer* out_image);
izs_status_t izs_adobe_assets_asset_search(izs_adobe_asset_library_t library, const izs_data_buffer* query, izs_data_buffer* out_results);
izs_status_t izs_adobe_assets_asset_collection_create(izs_adobe_asset_library_t library, const char* name, izs_adobe_asset_collection_t* out_collection);
izs_status_t izs_adobe_assets_asset_collection_add(izs_adobe_asset_collection_t collection, izs_adobe_asset_t asset);
izs_status_t izs_adobe_assets_asset_collection_remove(izs_adobe_asset_collection_t collection, izs_adobe_asset_t asset);
izs_status_t izs_adobe_assets_asset_version_create(izs_adobe_asset_t asset, const char* note, uint64_t* out_version);
izs_status_t izs_adobe_assets_asset_version_restore(izs_adobe_asset_t asset, uint64_t version);
izs_status_t izs_adobe_assets_font_catalog_search(const char* query, izs_data_buffer* out_fonts);
izs_status_t izs_adobe_assets_font_get_info(const char* font_id, izs_data_buffer* out_info);
izs_status_t izs_adobe_assets_font_activate(const char* font_id, uint32_t scope);
izs_status_t izs_adobe_assets_font_deactivate(const char* font_id, uint32_t scope);
izs_status_t izs_adobe_assets_font_shape_text(const char* font_id, const char* utf8, size_t length, const izs_data_buffer* options, izs_data_buffer* out_glyph_run);
izs_status_t izs_adobe_assets_preset_catalog_list(uint32_t category, izs_data_buffer* out_presets);
izs_status_t izs_adobe_assets_preset_apply(uint64_t target_handle, izs_adobe_asset_preset_t preset, const izs_data_buffer* overrides);
izs_status_t izs_adobe_assets_stock_license_record(const char* stock_asset_id, const izs_data_buffer* license_receipt);
izs_status_t izs_adobe_assets_asset_batch_convert(izs_adobe_asset_library_t library, const izs_data_buffer* selection, uint32_t format, izs_adobe_job_t* out_job);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_ASSETS_H */
