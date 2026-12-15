#ifndef IZS64_V8_ARCHIVE_FORMATS_H
#define IZS64_V8_ARCHIVE_FORMATS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Archive Formats. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_archive_formats_v8_enumerate_formats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_get_format_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_probe_archive(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_open_archive(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_close_archive(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_list_entries(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_get_entry_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_read_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_write_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_add_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_remove_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_rename_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_set_entry_metadata(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_get_entry_metadata(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_verify_archive(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_repair_archive_index(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_extract_entry_stream(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_create_archive(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_finalize_archive(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_archive_formats_v8_get_archive_stats(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_ARCHIVE_FORMATS_H */
