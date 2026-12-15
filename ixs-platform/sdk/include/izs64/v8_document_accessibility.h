#ifndef IZS64_V8_DOCUMENT_ACCESSIBILITY_H
#define IZS64_V8_DOCUMENT_ACCESSIBILITY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Document Accessibility. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_document_accessibility_v8_inspect_structure(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_get_reading_order(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_set_reading_order(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_get_tag_tree(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_set_tag_tree(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_validate_tags(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_add_alternative_text(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_get_alternative_text(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_set_language(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_get_language(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_enumerate_annotations(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_create_annotation(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_update_annotation(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_remove_annotation(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_check_contrast(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_generate_accessibility_report(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_export_report(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_import_remediation(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_watch_document(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_document_accessibility_v8_unwatch_document(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_DOCUMENT_ACCESSIBILITY_H */
