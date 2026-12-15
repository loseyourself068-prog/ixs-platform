#ifndef IZS64_ADOBE_LAYOUT_H
#define IZS64_ADOBE_LAYOUT_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Page layout, editorial publishing, typography, stories, text frames, tables, master pages, books and preflight. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_layout_document_t;
typedef uint64_t izs_adobe_layout_page_t;
typedef uint64_t izs_adobe_layout_spread_t;
typedef uint64_t izs_adobe_layout_frame_t;
typedef uint64_t izs_adobe_layout_story_t;
typedef uint64_t izs_adobe_layout_style_t;
typedef uint64_t izs_adobe_layout_book_t;
typedef uint64_t izs_adobe_layout_preflight_t;

izs_status_t izs_adobe_layout_layout_document_create(uint32_t page_width, uint32_t page_height, uint32_t units, izs_adobe_layout_document_t* out_doc);
izs_status_t izs_adobe_layout_layout_document_open(const char* path, izs_adobe_layout_document_t* out_doc);
izs_status_t izs_adobe_layout_layout_document_save(izs_adobe_layout_document_t doc, const char* path);
izs_status_t izs_adobe_layout_layout_document_close(izs_adobe_layout_document_t doc);
izs_status_t izs_adobe_layout_layout_page_create(izs_adobe_layout_document_t doc, uint32_t after_index, izs_adobe_layout_page_t* out_page);
izs_status_t izs_adobe_layout_layout_page_duplicate(izs_adobe_layout_page_t page, izs_adobe_layout_page_t* out_page);
izs_status_t izs_adobe_layout_layout_page_delete(izs_adobe_layout_page_t page);
izs_status_t izs_adobe_layout_layout_page_set_margins(izs_adobe_layout_page_t page, const double margins[4]);
izs_status_t izs_adobe_layout_layout_spread_create(izs_adobe_layout_document_t doc, izs_adobe_layout_spread_t* out_spread);
izs_status_t izs_adobe_layout_layout_master_create(izs_adobe_layout_document_t doc, const char* name, uint64_t* out_master);
izs_status_t izs_adobe_layout_layout_master_apply(izs_adobe_layout_page_t page, uint64_t master);
izs_status_t izs_adobe_layout_layout_frame_create(izs_adobe_layout_page_t page, uint32_t frame_type, const double bounds[4], izs_adobe_layout_frame_t* out_frame);
izs_status_t izs_adobe_layout_layout_frame_link(izs_adobe_layout_frame_t source, izs_adobe_layout_frame_t destination);
izs_status_t izs_adobe_layout_layout_frame_set_inset(izs_adobe_layout_frame_t frame, const double inset[4]);
izs_status_t izs_adobe_layout_layout_story_create(izs_adobe_layout_document_t doc, izs_adobe_layout_story_t* out_story);
izs_status_t izs_adobe_layout_layout_story_set_text(izs_adobe_layout_story_t story, const char* utf8, size_t length);
izs_status_t izs_adobe_layout_layout_story_get_text(izs_adobe_layout_story_t story, izs_data_buffer* out_utf8);
izs_status_t izs_adobe_layout_layout_story_apply_style(izs_adobe_layout_story_t story, izs_adobe_layout_style_t style);
izs_status_t izs_adobe_layout_layout_style_create(izs_adobe_layout_document_t doc, uint32_t style_type, const char* name, izs_adobe_layout_style_t* out_style);
izs_status_t izs_adobe_layout_layout_style_set_property(izs_adobe_layout_style_t style, const char* property, const izs_data_buffer* value);
izs_status_t izs_adobe_layout_layout_table_create(izs_adobe_layout_frame_t frame, uint32_t rows, uint32_t columns, uint64_t* out_table);
izs_status_t izs_adobe_layout_layout_table_merge_cells(uint64_t table, uint32_t row, uint32_t column, uint32_t row_span, uint32_t column_span);
izs_status_t izs_adobe_layout_layout_book_create(izs_adobe_layout_book_t* out_book);
izs_status_t izs_adobe_layout_layout_book_add_document(izs_adobe_layout_book_t book, izs_adobe_layout_document_t doc);
izs_status_t izs_adobe_layout_layout_preflight_run(izs_adobe_layout_document_t doc, const izs_data_buffer* profile, izs_adobe_layout_preflight_t* out_report);
izs_status_t izs_adobe_layout_layout_preflight_get_report(izs_adobe_layout_preflight_t report, izs_data_buffer* out_results);
izs_status_t izs_adobe_layout_layout_export_pdf(izs_adobe_layout_document_t doc, const char* path, const izs_data_buffer* pdf_options);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_LAYOUT_H */
