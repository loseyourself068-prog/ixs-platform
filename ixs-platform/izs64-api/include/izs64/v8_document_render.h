#ifndef IZS64_V8_DOCUMENT_RENDER_H
#define IZS64_V8_DOCUMENT_RENDER_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Document Render. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_document_render_v8_create_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_destroy_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_load_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_save_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_get_page_count(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_get_page_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_render_page(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_render_region(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_extract_text(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_extract_links(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_extract_images(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_get_outline(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_get_metadata(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_set_metadata(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_validate_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_optimize_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_compare_documents(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_export_page(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_watch_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_render_v8_unwatch_document(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_DOCUMENT_RENDER_H */
