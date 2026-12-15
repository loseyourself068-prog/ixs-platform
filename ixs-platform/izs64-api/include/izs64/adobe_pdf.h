#ifndef IZS64_ADOBE_PDF_H
#define IZS64_ADOBE_PDF_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: PDF parsing, rendering, editing, page trees, forms, annotations, OCR handoff, accessibility and digital-signature workflows. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_pdf_document_t;
typedef uint64_t izs_adobe_pdf_page_t;
typedef uint64_t izs_adobe_pdf_object_t;
typedef uint64_t izs_adobe_pdf_annotation_t;
typedef uint64_t izs_adobe_pdf_form_field_t;
typedef uint64_t izs_adobe_pdf_signature_t;
typedef uint64_t izs_adobe_pdf_render_job_t;


izs_status_t izs_adobe_pdf_pdf_document_open(const char* path, uint32_t flags, izs_adobe_pdf_document_t* out_doc);
izs_status_t izs_adobe_pdf_pdf_document_create(izs_adobe_pdf_document_t* out_doc);
izs_status_t izs_adobe_pdf_pdf_document_save(izs_adobe_pdf_document_t doc, const char* path, uint32_t flags);
izs_status_t izs_adobe_pdf_pdf_document_close(izs_adobe_pdf_document_t doc);
izs_status_t izs_adobe_pdf_pdf_document_get_metadata(izs_adobe_pdf_document_t doc, izs_data_buffer* out_metadata);
izs_status_t izs_adobe_pdf_pdf_document_set_metadata(izs_adobe_pdf_document_t doc, const izs_data_buffer* metadata);
izs_status_t izs_adobe_pdf_pdf_document_validate(izs_adobe_pdf_document_t doc, uint32_t standard, izs_data_buffer* out_report);
izs_status_t izs_adobe_pdf_pdf_page_count(izs_adobe_pdf_document_t doc, uint32_t* out_count);
izs_status_t izs_adobe_pdf_pdf_page_insert(izs_adobe_pdf_document_t doc, uint32_t index, uint32_t width, uint32_t height, izs_adobe_pdf_page_t* out_page);
izs_status_t izs_adobe_pdf_pdf_page_delete(izs_adobe_pdf_page_t page);
izs_status_t izs_adobe_pdf_pdf_page_reorder(izs_adobe_pdf_page_t page, uint32_t new_index);
izs_status_t izs_adobe_pdf_pdf_page_rotate(izs_adobe_pdf_page_t page, int32_t degrees);
izs_status_t izs_adobe_pdf_pdf_page_render(izs_adobe_pdf_page_t page, double scale, uint32_t color_space, izs_data_buffer* out_pixels);
izs_status_t izs_adobe_pdf_pdf_page_extract_text(izs_adobe_pdf_page_t page, uint32_t flags, izs_data_buffer* out_text);
izs_status_t izs_adobe_pdf_pdf_page_add_watermark(izs_adobe_pdf_page_t page, const char* text, const izs_data_buffer* style);
izs_status_t izs_adobe_pdf_pdf_object_import(izs_adobe_pdf_document_t target, izs_adobe_pdf_document_t source, uint64_t object_id, uint64_t* out_new_id);
izs_status_t izs_adobe_pdf_pdf_annotation_create(izs_adobe_pdf_page_t page, uint32_t type, const double rect[4], izs_adobe_pdf_annotation_t* out_annotation);
izs_status_t izs_adobe_pdf_pdf_annotation_set_contents(izs_adobe_pdf_annotation_t annotation, const char* text);
izs_status_t izs_adobe_pdf_pdf_form_field_create(izs_adobe_pdf_document_t doc, uint32_t field_type, const char* name, izs_adobe_pdf_form_field_t* out_field);
izs_status_t izs_adobe_pdf_pdf_form_field_set_value(izs_adobe_pdf_form_field_t field, const izs_data_buffer* value);
izs_status_t izs_adobe_pdf_pdf_form_flatten(izs_adobe_pdf_document_t doc);
izs_status_t izs_adobe_pdf_pdf_signature_prepare(izs_adobe_pdf_document_t doc, const izs_data_buffer* signing_policy, izs_adobe_pdf_signature_t* out_signature);
izs_status_t izs_adobe_pdf_pdf_signature_verify(izs_adobe_pdf_document_t doc, izs_data_buffer* out_validation);
izs_status_t izs_adobe_pdf_pdf_ocr_submit(izs_adobe_pdf_page_t page, const char* language, izs_adobe_job_t* out_job);
izs_status_t izs_adobe_pdf_pdf_accessibility_check(izs_adobe_pdf_document_t doc, izs_data_buffer* out_report);
izs_status_t izs_adobe_pdf_pdf_accessibility_set_alt_text(uint64_t object_id, const char* alt_text);
izs_status_t izs_adobe_pdf_pdf_export_images(izs_adobe_pdf_page_t page, const char* directory, uint32_t format);
izs_status_t izs_adobe_pdf_pdf_redaction_apply(izs_adobe_pdf_document_t doc, const izs_data_buffer* redaction_regions);
izs_status_t izs_adobe_pdf_pdf_document_encrypt(izs_adobe_pdf_document_t doc, const izs_data_buffer* security_policy);
izs_status_t izs_adobe_pdf_pdf_document_decrypt_authorized(izs_adobe_pdf_document_t doc, const izs_data_buffer* authorization);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_PDF_H */
