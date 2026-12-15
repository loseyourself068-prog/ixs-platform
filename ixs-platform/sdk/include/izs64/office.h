#ifndef IZS64_OFFICE_H
#define IZS64_OFFICE_H

/*
 * IZS64 Office Suite API
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Public interface declarations for word processing, spreadsheets,
 * presentations, drawing, PDF, publishing, review, accessibility,
 * printing, import/export and office automation.
 *
 * DECLARATIONS ONLY: this header does not imply that these services are
 * implemented by the current IXS host toolkit or ISS kernel.
 */
#include <stddef.h>
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_office_document_t;
typedef uint64_t izs_office_session_t;
typedef uint64_t izs_office_transaction_t;
typedef uint64_t izs_office_node_t;
typedef uint64_t izs_office_range_t;
typedef uint64_t izs_office_paragraph_t;
typedef uint64_t izs_office_table_t;
typedef uint64_t izs_office_row_t;
typedef uint64_t izs_office_cell_t;
typedef uint64_t izs_office_sheet_t;
typedef uint64_t izs_office_workbook_t;
typedef uint64_t izs_office_formula_t;
typedef uint64_t izs_office_chart_t;
typedef uint64_t izs_office_slide_t;
typedef uint64_t izs_office_shape_t;
typedef uint64_t izs_office_media_t;
typedef uint64_t izs_office_style_t;
typedef uint64_t izs_office_template_t;
typedef uint64_t izs_office_comment_t;
typedef uint64_t izs_office_revision_t;
typedef uint64_t izs_office_bookmark_t;
typedef uint64_t izs_office_field_t;
typedef uint64_t izs_office_pdf_page_t;
typedef uint64_t izs_office_export_job_t;
typedef uint64_t izs_office_import_job_t;
typedef uint64_t izs_office_macro_t;
typedef uint64_t izs_office_style_collection_t;
typedef uint64_t izs_office_pivot_t;
typedef uint64_t izs_office_worksheet_view_t;
typedef uint64_t izs_office_accessibility_report_t;
typedef uint64_t izs_office_search_result_t;
typedef uint64_t izs_office_clipboard_t;
typedef uint64_t izs_office_font_t;
typedef uint64_t izs_office_print_job_t;

typedef enum izs_office_document_kind {
    IZS_OFFICE_DOCUMENT_TEXT = 1,
    IZS_OFFICE_DOCUMENT_SPREADSHEET = 2,
    IZS_OFFICE_DOCUMENT_PRESENTATION = 3,
    IZS_OFFICE_DOCUMENT_DRAWING = 4,
    IZS_OFFICE_DOCUMENT_PDF = 5,
    IZS_OFFICE_DOCUMENT_DATABASE = 6
} izs_office_document_kind;

typedef enum izs_office_value_kind {
    IZS_OFFICE_VALUE_EMPTY = 0,
    IZS_OFFICE_VALUE_TEXT = 1,
    IZS_OFFICE_VALUE_NUMBER = 2,
    IZS_OFFICE_VALUE_BOOLEAN = 3,
    IZS_OFFICE_VALUE_DATE = 4,
    IZS_OFFICE_VALUE_ERROR = 5,
    IZS_OFFICE_VALUE_FORMULA = 6,
    IZS_OFFICE_VALUE_BINARY = 7
} izs_office_value_kind;

typedef enum izs_office_alignment {
    IZS_OFFICE_ALIGN_START = 0,
    IZS_OFFICE_ALIGN_CENTER = 1,
    IZS_OFFICE_ALIGN_END = 2,
    IZS_OFFICE_ALIGN_JUSTIFY = 3
} izs_office_alignment;

typedef enum izs_office_export_format {
    IZS_OFFICE_FORMAT_NATIVE = 0,
    IZS_OFFICE_FORMAT_ODT = 1,
    IZS_OFFICE_FORMAT_DOCX = 2,
    IZS_OFFICE_FORMAT_RTF = 3,
    IZS_OFFICE_FORMAT_TXT = 4,
    IZS_OFFICE_FORMAT_HTML = 5,
    IZS_OFFICE_FORMAT_PDF = 6,
    IZS_OFFICE_FORMAT_ODS = 7,
    IZS_OFFICE_FORMAT_XLSX = 8,
    IZS_OFFICE_FORMAT_CSV = 9,
    IZS_OFFICE_FORMAT_PPTX = 10,
    IZS_OFFICE_FORMAT_SVG = 11,
    IZS_OFFICE_FORMAT_PNG = 12,
    IZS_OFFICE_FORMAT_JPEG = 13
} izs_office_export_format;

typedef struct izs_office_document_info {
    uint32_t struct_size;
    uint32_t kind;
    uint32_t flags;
    uint32_t reserved;
    uint64_t created_unix_ms;
    uint64_t modified_unix_ms;
    char title[256];
    char author[128];
    char language[32];
    char native_format_version[32];
} izs_office_document_info;

typedef struct izs_office_value {
    uint32_t struct_size;
    uint32_t kind;
    uint32_t flags;
    uint32_t reserved;
    double number_value;
    int64_t date_unix_ms;
    const char *text_value;
    size_t text_size;
    const void *binary_value;
    size_t binary_size;
} izs_office_value;

typedef struct izs_office_text_style {
    uint32_t struct_size;
    uint32_t flags;
    const char *font_family;
    double font_size_points;
    uint32_t foreground_rgba;
    uint32_t background_rgba;
    uint32_t weight;
    uint32_t underline;
    uint32_t strike;
} izs_office_text_style;

typedef struct izs_office_page_setup {
    uint32_t struct_size;
    uint32_t orientation;
    double width_points;
    double height_points;
    double margin_top_points;
    double margin_right_points;
    double margin_bottom_points;
    double margin_left_points;
} izs_office_page_setup;

typedef struct izs_office_cell_address {
    uint32_t sheet_index;
    uint32_t row_index;
    uint32_t column_index;
} izs_office_cell_address;

typedef struct izs_office_range_address {
    izs_office_cell_address first;
    izs_office_cell_address last;
} izs_office_range_address;

typedef struct izs_office_chart_options {
    uint32_t struct_size;
    uint32_t chart_type;
    uint32_t flags;
    uint32_t legend_position;
    const char *title;
    const char *x_axis_title;
    const char *y_axis_title;
} izs_office_chart_options;

typedef struct izs_office_slide_size {
    uint32_t struct_size;
    double width_points;
    double height_points;
} izs_office_slide_size;

typedef struct izs_office_search_options {
    uint32_t struct_size;
    uint32_t flags;
    uint32_t scope;
    uint32_t max_results;
    const char *query;
    const char *locale;
} izs_office_search_options;

typedef struct izs_office_revision_info {
    uint32_t struct_size;
    uint32_t change_kind;
    uint64_t timestamp_unix_ms;
    char author[128];
    char summary[256];
} izs_office_revision_info;

typedef struct izs_office_accessibility_issue {
    uint32_t struct_size;
    uint32_t severity;
    uint32_t rule_id;
    uint32_t reserved;
    izs_office_node_t node;
    char message[256];
} izs_office_accessibility_issue;

typedef struct izs_office_print_options {
    uint32_t struct_size;
    uint32_t flags;
    uint32_t copies;
    uint32_t color_mode;
    uint32_t duplex_mode;
    const char *printer_name;
    const char *page_range;
} izs_office_print_options;

/* Core document lifecycle, metadata, transactions and persistence (18). */
izs_status_t izs_office_document_create(izs_office_document_kind kind, izs_office_document_t *out_document);
izs_status_t izs_office_document_open(const void *bytes, size_t size, izs_office_document_t *out_document);
izs_status_t izs_office_document_open_file(const char *path, uint32_t flags, izs_office_document_t *out_document);
izs_status_t izs_office_document_close(izs_office_document_t document);
izs_status_t izs_office_document_clone(izs_office_document_t document, izs_office_document_t *out_clone);
izs_status_t izs_office_document_get_info(izs_office_document_t document, izs_office_document_info *out_info);
izs_status_t izs_office_document_set_title(izs_office_document_t document, const char *title);
izs_status_t izs_office_document_set_author(izs_office_document_t document, const char *author);
izs_status_t izs_office_document_set_language(izs_office_document_t document, const char *language_tag);
izs_status_t izs_office_document_is_modified(izs_office_document_t document, uint8_t *out_modified);
izs_status_t izs_office_document_save(izs_office_document_t document, izs_data_buffer *out_bytes);
izs_status_t izs_office_document_save_file(izs_office_document_t document, const char *path, uint32_t flags);
izs_status_t izs_office_document_validate(izs_office_document_t document, izs_data_buffer *out_report);
izs_status_t izs_office_document_begin_transaction(izs_office_document_t document, izs_office_transaction_t *out_transaction);
izs_status_t izs_office_document_commit_transaction(izs_office_transaction_t transaction);
izs_status_t izs_office_document_rollback_transaction(izs_office_transaction_t transaction);
izs_status_t izs_office_document_get_root(izs_office_document_t document, izs_office_node_t *out_root);
izs_status_t izs_office_document_set_compatibility_mode(izs_office_document_t document, uint32_t mode);

/* Generic document tree and object navigation (14). */
izs_status_t izs_office_node_get_parent(izs_office_node_t node, izs_office_node_t *out_parent);
izs_status_t izs_office_node_get_child_count(izs_office_node_t node, size_t *out_count);
izs_status_t izs_office_node_get_child(izs_office_node_t node, size_t index, izs_office_node_t *out_child);
izs_status_t izs_office_node_insert_child(izs_office_node_t parent, size_t index, izs_office_node_t child);
izs_status_t izs_office_node_remove(izs_office_node_t node);
izs_status_t izs_office_node_clone(izs_office_node_t node, izs_office_node_t *out_clone);
izs_status_t izs_office_node_get_type(izs_office_node_t node, uint32_t *out_type);
izs_status_t izs_office_node_get_name(izs_office_node_t node, izs_data_buffer *out_utf8);
izs_status_t izs_office_node_set_name(izs_office_node_t node, const char *name);
izs_status_t izs_office_node_get_attribute(izs_office_node_t node, const char *key, izs_data_buffer *out_value);
izs_status_t izs_office_node_set_attribute(izs_office_node_t node, const char *key, const void *value, size_t value_size);
izs_status_t izs_office_node_remove_attribute(izs_office_node_t node, const char *key);
izs_status_t izs_office_node_get_text(izs_office_node_t node, izs_data_buffer *out_utf8);
izs_status_t izs_office_node_set_text(izs_office_node_t node, const char *utf8, size_t size);

/* Word processing: paragraphs, runs, ranges, lists, fields and bookmarks (30). */
izs_status_t izs_office_text_insert(izs_office_document_t document, izs_office_range_t range, const char *utf8, size_t size);
izs_status_t izs_office_text_delete(izs_office_document_t document, izs_office_range_t range);
izs_status_t izs_office_text_replace(izs_office_document_t document, izs_office_range_t range, const char *utf8, size_t size);
izs_status_t izs_office_text_get(izs_office_document_t document, izs_office_range_t range, izs_data_buffer *out_utf8);
izs_status_t izs_office_text_get_length(izs_office_document_t document, size_t *out_length);
izs_status_t izs_office_text_find(izs_office_document_t document, const char *needle, uint32_t flags, izs_office_range_t *out_range);
izs_status_t izs_office_text_find_next(izs_office_document_t document, izs_office_range_t from, const char *needle, uint32_t flags, izs_office_range_t *out_range);
izs_status_t izs_office_text_find_all(izs_office_document_t document, const char *needle, uint32_t flags, izs_data_buffer *out_ranges);
izs_status_t izs_office_text_get_selection(izs_office_session_t session, izs_office_range_t *out_range);
izs_status_t izs_office_text_set_selection(izs_office_session_t session, izs_office_range_t range);
izs_status_t izs_office_text_copy(izs_office_document_t document, izs_office_range_t range, izs_office_clipboard_t *out_clipboard);
izs_status_t izs_office_text_cut(izs_office_document_t document, izs_office_range_t range, izs_office_clipboard_t *out_clipboard);
izs_status_t izs_office_text_paste(izs_office_document_t document, izs_office_range_t range, izs_office_clipboard_t clipboard);
izs_status_t izs_office_paragraph_create(izs_office_document_t document, izs_office_paragraph_t *out_paragraph);
izs_status_t izs_office_paragraph_get_count(izs_office_document_t document, size_t *out_count);
izs_status_t izs_office_paragraph_get(izs_office_document_t document, size_t index, izs_office_paragraph_t *out_paragraph);
izs_status_t izs_office_paragraph_delete(izs_office_paragraph_t paragraph);
izs_status_t izs_office_paragraph_set_alignment(izs_office_paragraph_t paragraph, izs_office_alignment alignment);
izs_status_t izs_office_paragraph_set_indentation(izs_office_paragraph_t paragraph, double left_points, double right_points, double first_line_points);
izs_status_t izs_office_paragraph_set_spacing(izs_office_paragraph_t paragraph, double before_points, double after_points, double line_spacing);
izs_status_t izs_office_paragraph_set_keep_options(izs_office_paragraph_t paragraph, uint32_t flags);
izs_status_t izs_office_paragraph_set_outline_level(izs_office_paragraph_t paragraph, uint32_t level);
izs_status_t izs_office_paragraph_set_style(izs_office_paragraph_t paragraph, izs_office_style_t style);
izs_status_t izs_office_run_apply_text_style(izs_office_document_t document, izs_office_range_t range, const izs_office_text_style *style);
izs_status_t izs_office_run_get_text_style(izs_office_document_t document, izs_office_range_t range, izs_office_text_style *out_style);
izs_status_t izs_office_list_create(izs_office_document_t document, uint32_t list_kind, izs_office_node_t *out_list);
izs_status_t izs_office_list_set_level(izs_office_node_t list, uint32_t level);
izs_status_t izs_office_list_set_numbering(izs_office_node_t list, uint32_t numbering_kind, const char *format);
izs_status_t izs_office_field_insert(izs_office_document_t document, izs_office_range_t at, const char *field_code, izs_office_field_t *out_field);
izs_status_t izs_office_field_update(izs_office_field_t field);
izs_status_t izs_office_bookmark_create(izs_office_document_t document, const char *name, izs_office_range_t range, izs_office_bookmark_t *out_bookmark);
izs_status_t izs_office_bookmark_goto(izs_office_document_t document, const char *name, izs_office_range_t *out_range);

/* Page layout, sections, headers, footers and pagination (16). */
izs_status_t izs_office_page_set_setup(izs_office_document_t document, const izs_office_page_setup *setup);
izs_status_t izs_office_page_get_setup(izs_office_document_t document, izs_office_page_setup *out_setup);
izs_status_t izs_office_page_insert_break(izs_office_document_t document, izs_office_range_t at, uint32_t break_kind);
izs_status_t izs_office_page_get_count(izs_office_document_t document, size_t *out_count);
izs_status_t izs_office_page_get_text_range(izs_office_document_t document, size_t page_index, izs_office_range_t *out_range);
izs_status_t izs_office_section_create(izs_office_document_t document, size_t at_page, izs_office_node_t *out_section);
izs_status_t izs_office_section_set_columns(izs_office_node_t section, uint32_t column_count, double gap_points);
izs_status_t izs_office_section_set_page_setup(izs_office_node_t section, const izs_office_page_setup *setup);
izs_status_t izs_office_header_get(izs_office_document_t document, uint32_t section_index, izs_office_node_t *out_header);
izs_status_t izs_office_footer_get(izs_office_document_t document, uint32_t section_index, izs_office_node_t *out_footer);
izs_status_t izs_office_header_set_different_first_page(izs_office_document_t document, uint8_t enabled);
izs_status_t izs_office_footer_set_page_number(izs_office_document_t document, uint32_t section_index, uint32_t numbering_style);
izs_status_t izs_office_page_set_background(izs_office_document_t document, uint32_t rgba);
izs_status_t izs_office_page_set_watermark(izs_office_document_t document, const char *text, double opacity);
izs_status_t izs_office_layout_recalculate(izs_office_document_t document);
izs_status_t izs_office_layout_get_page_metrics(izs_office_document_t document, size_t page_index, izs_data_buffer *out_metrics);

/* Tables and table formatting (22). */
izs_status_t izs_office_table_create(izs_office_document_t document, uint32_t rows, uint32_t columns, izs_office_table_t *out_table);
izs_status_t izs_office_table_delete(izs_office_table_t table);
izs_status_t izs_office_table_get_dimensions(izs_office_table_t table, uint32_t *out_rows, uint32_t *out_columns);
izs_status_t izs_office_table_insert_row(izs_office_table_t table, uint32_t index, izs_office_row_t *out_row);
izs_status_t izs_office_table_delete_row(izs_office_table_t table, uint32_t index);
izs_status_t izs_office_table_insert_column(izs_office_table_t table, uint32_t index);
izs_status_t izs_office_table_delete_column(izs_office_table_t table, uint32_t index);
izs_status_t izs_office_table_get_cell(izs_office_table_t table, uint32_t row, uint32_t column, izs_office_cell_t *out_cell);
izs_status_t izs_office_table_merge_cells(izs_office_table_t table, const izs_office_range_address *range);
izs_status_t izs_office_table_split_cell(izs_office_cell_t cell, uint32_t rows, uint32_t columns);
izs_status_t izs_office_table_set_width(izs_office_table_t table, double width_points);
izs_status_t izs_office_table_set_border(izs_office_table_t table, uint32_t edge_mask, double width_points, uint32_t rgba);
izs_status_t izs_office_table_set_cell_padding(izs_office_table_t table, double top, double right, double bottom, double left);
izs_status_t izs_office_table_set_repeat_header(izs_office_table_t table, uint8_t enabled);
izs_status_t izs_office_cell_get_value(izs_office_cell_t cell, izs_office_value *out_value);
izs_status_t izs_office_cell_set_value(izs_office_cell_t cell, const izs_office_value *value);
izs_status_t izs_office_cell_set_background(izs_office_cell_t cell, uint32_t rgba);
izs_status_t izs_office_cell_set_vertical_alignment(izs_office_cell_t cell, uint32_t alignment);
izs_status_t izs_office_cell_set_text_style(izs_office_cell_t cell, const izs_office_text_style *style);
izs_status_t izs_office_cell_set_formula(izs_office_cell_t cell, const char *formula);
izs_status_t izs_office_cell_get_formula(izs_office_cell_t cell, izs_data_buffer *out_formula);

/* Styles, themes, templates and reusable formatting (16). */
izs_status_t izs_office_style_create(izs_office_document_t document, const char *name, izs_office_style_t *out_style);
izs_status_t izs_office_style_delete(izs_office_style_t style);
izs_status_t izs_office_style_set_parent(izs_office_style_t style, izs_office_style_t parent);
izs_status_t izs_office_style_set_text(izs_office_style_t style, const izs_office_text_style *text_style);
izs_status_t izs_office_style_set_paragraph(izs_office_style_t style, const void *paragraph_style, size_t style_size);
izs_status_t izs_office_style_get(izs_office_style_t style, izs_data_buffer *out_style);
izs_status_t izs_office_style_list(izs_office_document_t document, izs_data_buffer *out_styles);
izs_status_t izs_office_theme_apply(izs_office_document_t document, const char *theme_id);
izs_status_t izs_office_theme_get_colors(izs_office_document_t document, uint32_t *rgba, size_t capacity, size_t *out_count);
izs_status_t izs_office_template_create(izs_office_document_t document, const char *name, izs_office_template_t *out_template);
izs_status_t izs_office_template_apply(izs_office_document_t document, izs_office_template_t template_id);
izs_status_t izs_office_template_save_file(izs_office_template_t template_id, const char *path);
izs_status_t izs_office_template_load_file(const char *path, izs_office_template_t *out_template);
izs_status_t izs_office_style_collection_create(izs_office_document_t document, izs_office_style_collection_t *out_collection);
izs_status_t izs_office_style_collection_add(izs_office_style_collection_t collection, izs_office_style_t style);
izs_status_t izs_office_style_collection_apply(izs_office_style_collection_t collection, izs_office_document_t target);

/* Images, audio, video and embedded objects (16). */
izs_status_t izs_office_media_insert(izs_office_document_t document, izs_office_range_t at, const void *bytes, size_t size, const char *mime_type, izs_office_media_t *out_media);
izs_status_t izs_office_media_insert_file(izs_office_document_t document, izs_office_range_t at, const char *path, izs_office_media_t *out_media);
izs_status_t izs_office_media_remove(izs_office_media_t media);
izs_status_t izs_office_media_get_info(izs_office_media_t media, izs_data_buffer *out_info);
izs_status_t izs_office_media_get_bytes(izs_office_media_t media, izs_data_buffer *out_bytes);
izs_status_t izs_office_media_set_alt_text(izs_office_media_t media, const char *alt_text);
izs_status_t izs_office_media_set_crop(izs_office_media_t media, double left, double top, double right, double bottom);
izs_status_t izs_office_media_set_size(izs_office_media_t media, double width_points, double height_points, uint8_t keep_aspect);
izs_status_t izs_office_media_set_wrap(izs_office_media_t media, uint32_t wrap_mode);
izs_status_t izs_office_media_set_position(izs_office_media_t media, double x_points, double y_points);
izs_status_t izs_office_media_compress_image(izs_office_media_t media, uint32_t quality, uint32_t max_dimension);
izs_status_t izs_office_media_extract_all(izs_office_document_t document, izs_data_buffer *out_media_manifest);
izs_status_t izs_office_object_embed(izs_office_document_t document, izs_office_range_t at, const void *bytes, size_t size, const char *media_type, izs_office_node_t *out_object);
izs_status_t izs_office_object_link(izs_office_document_t document, izs_office_range_t at, const char *uri, const char *display_name, izs_office_node_t *out_object);
izs_status_t izs_office_object_update_link(izs_office_node_t object);
izs_status_t izs_office_object_get_preview(izs_office_node_t object, izs_data_buffer *out_preview);

/* Spreadsheet workbooks, sheets, cells, ranges and views (34). */
izs_status_t izs_office_workbook_create(izs_office_workbook_t *out_workbook);
izs_status_t izs_office_workbook_open(const void *bytes, size_t size, izs_office_workbook_t *out_workbook);
izs_status_t izs_office_workbook_close(izs_office_workbook_t workbook);
izs_status_t izs_office_workbook_add_sheet(izs_office_workbook_t workbook, const char *name, izs_office_sheet_t *out_sheet);
izs_status_t izs_office_workbook_remove_sheet(izs_office_workbook_t workbook, izs_office_sheet_t sheet);
izs_status_t izs_office_workbook_get_sheet_count(izs_office_workbook_t workbook, size_t *out_count);
izs_status_t izs_office_workbook_get_sheet(izs_office_workbook_t workbook, size_t index, izs_office_sheet_t *out_sheet);
izs_status_t izs_office_workbook_get_sheet_by_name(izs_office_workbook_t workbook, const char *name, izs_office_sheet_t *out_sheet);
izs_status_t izs_office_workbook_recalculate(izs_office_workbook_t workbook, uint32_t flags);
izs_status_t izs_office_workbook_save(izs_office_workbook_t workbook, izs_data_buffer *out_bytes);
izs_status_t izs_office_workbook_save_file(izs_office_workbook_t workbook, const char *path);
izs_status_t izs_office_sheet_set_name(izs_office_sheet_t sheet, const char *name);
izs_status_t izs_office_sheet_set_visibility(izs_office_sheet_t sheet, uint32_t visibility);
izs_status_t izs_office_sheet_set_tab_color(izs_office_sheet_t sheet, uint32_t rgba);
izs_status_t izs_office_sheet_get_cell(izs_office_sheet_t sheet, uint32_t row, uint32_t column, izs_office_cell_t *out_cell);
izs_status_t izs_office_sheet_get_range(izs_office_sheet_t sheet, const izs_office_range_address *address, izs_office_range_t *out_range);
izs_status_t izs_office_sheet_insert_rows(izs_office_sheet_t sheet, uint32_t before_row, uint32_t count);
izs_status_t izs_office_sheet_delete_rows(izs_office_sheet_t sheet, uint32_t first_row, uint32_t count);
izs_status_t izs_office_sheet_insert_columns(izs_office_sheet_t sheet, uint32_t before_column, uint32_t count);
izs_status_t izs_office_sheet_delete_columns(izs_office_sheet_t sheet, uint32_t first_column, uint32_t count);
izs_status_t izs_office_sheet_set_column_width(izs_office_sheet_t sheet, uint32_t column, double width);
izs_status_t izs_office_sheet_set_row_height(izs_office_sheet_t sheet, uint32_t row, double height);
izs_status_t izs_office_sheet_freeze_panes(izs_office_sheet_t sheet, uint32_t rows, uint32_t columns);
izs_status_t izs_office_sheet_set_auto_filter(izs_office_sheet_t sheet, const izs_office_range_address *range, uint8_t enabled);
izs_status_t izs_office_sheet_sort(izs_office_sheet_t sheet, const izs_office_range_address *range, uint32_t key_column, uint8_t descending);
izs_status_t izs_office_range_get_value(izs_office_range_t range, uint32_t row_offset, uint32_t column_offset, izs_office_value *out_value);
izs_status_t izs_office_range_set_value(izs_office_range_t range, uint32_t row_offset, uint32_t column_offset, const izs_office_value *value);
izs_status_t izs_office_range_set_values(izs_office_range_t range, const izs_office_value *values, size_t count);
izs_status_t izs_office_range_clear(izs_office_range_t range, uint32_t clear_flags);
izs_status_t izs_office_range_copy(izs_office_range_t source, izs_office_range_t destination, uint32_t flags);
izs_status_t izs_office_range_fill_series(izs_office_range_t range, double start, double step, uint32_t series_kind);
izs_status_t izs_office_range_set_number_format(izs_office_range_t range, const char *format_code);
izs_status_t izs_office_range_set_text_style(izs_office_range_t range, const izs_office_text_style *style);
izs_status_t izs_office_range_merge(izs_office_range_t range, uint8_t merge);
izs_status_t izs_office_range_get_address(izs_office_range_t range, izs_office_range_address *out_address);

/* Formula engine, names, calculation and spreadsheet functions (22). */
izs_status_t izs_office_formula_parse(const char *expression, izs_office_formula_t *out_formula);
izs_status_t izs_office_formula_compile(izs_office_formula_t formula, izs_data_buffer *out_bytecode);
izs_status_t izs_office_formula_evaluate(izs_office_workbook_t workbook, izs_office_formula_t formula, izs_office_value *out_value);
izs_status_t izs_office_formula_get_error(izs_office_formula_t formula, izs_data_buffer *out_error);
izs_status_t izs_office_formula_set_locale(izs_office_workbook_t workbook, const char *locale);
izs_status_t izs_office_formula_register_function(izs_office_workbook_t workbook, const char *name, uint32_t min_args, uint32_t max_args, uint32_t flags);
izs_status_t izs_office_formula_unregister_function(izs_office_workbook_t workbook, const char *name);
izs_status_t izs_office_formula_get_function_catalog(izs_data_buffer *out_catalog);
izs_status_t izs_office_formula_set_iteration(izs_office_workbook_t workbook, uint8_t enabled, uint32_t max_iterations, double tolerance);
izs_status_t izs_office_formula_set_precision(izs_office_workbook_t workbook, uint32_t precision);
izs_status_t izs_office_named_range_create(izs_office_workbook_t workbook, const char *name, izs_office_range_t range);
izs_status_t izs_office_named_range_remove(izs_office_workbook_t workbook, const char *name);
izs_status_t izs_office_named_range_resolve(izs_office_workbook_t workbook, const char *name, izs_office_range_t *out_range);
izs_status_t izs_office_goal_seek(izs_office_workbook_t workbook, izs_office_cell_t target, double desired_value, izs_office_cell_t variable, double *out_solution);
izs_status_t izs_office_solver_run(izs_office_workbook_t workbook, const void *solver_options, size_t options_size, izs_data_buffer *out_result);
izs_status_t izs_office_data_validation_set(izs_office_range_t range, uint32_t rule_kind, const char *rule_expression);
izs_status_t izs_office_data_validation_get(izs_office_range_t range, izs_data_buffer *out_rule);
izs_status_t izs_office_conditional_format_add(izs_office_range_t range, const char *condition, const void *format, size_t format_size);
izs_status_t izs_office_conditional_format_remove(izs_office_range_t range, uint32_t rule_index);
izs_status_t izs_office_scenario_create(izs_office_workbook_t workbook, const char *name, izs_office_range_t changing_cells, izs_office_node_t *out_scenario);
izs_status_t izs_office_scenario_apply(izs_office_node_t scenario);
izs_status_t izs_office_sparkline_add(izs_office_range_t target, izs_office_range_t data, uint32_t kind);

/* Charts, pivot tables and data analysis views (18). */
izs_status_t izs_office_chart_create(izs_office_document_t document, const izs_office_chart_options *options, izs_office_chart_t *out_chart);
izs_status_t izs_office_chart_set_data(izs_office_chart_t chart, izs_office_range_t data_range);
izs_status_t izs_office_chart_set_title(izs_office_chart_t chart, const char *title);
izs_status_t izs_office_chart_set_type(izs_office_chart_t chart, uint32_t chart_type);
izs_status_t izs_office_chart_set_legend(izs_office_chart_t chart, uint8_t visible, uint32_t position);
izs_status_t izs_office_chart_set_axis_title(izs_office_chart_t chart, uint32_t axis, const char *title);
izs_status_t izs_office_chart_set_axis_scale(izs_office_chart_t chart, uint32_t axis, double minimum, double maximum, double major_unit);
izs_status_t izs_office_chart_set_series_style(izs_office_chart_t chart, uint32_t series, uint32_t rgba, double line_width);
izs_status_t izs_office_chart_export_image(izs_office_chart_t chart, uint32_t format, uint32_t width, uint32_t height, izs_data_buffer *out_image);
izs_status_t izs_office_chart_delete(izs_office_chart_t chart);
izs_status_t izs_office_pivot_create(izs_office_workbook_t workbook, izs_office_range_t source, izs_office_pivot_t *out_pivot);
izs_status_t izs_office_pivot_add_row_field(izs_office_pivot_t pivot, uint32_t source_column);
izs_status_t izs_office_pivot_add_column_field(izs_office_pivot_t pivot, uint32_t source_column);
izs_status_t izs_office_pivot_add_value_field(izs_office_pivot_t pivot, uint32_t source_column, uint32_t aggregation);
izs_status_t izs_office_pivot_set_filter(izs_office_pivot_t pivot, uint32_t source_column, const char *expression);
izs_status_t izs_office_pivot_refresh(izs_office_pivot_t pivot);
izs_status_t izs_office_pivot_get_output_range(izs_office_pivot_t pivot, izs_office_range_t *out_range);
izs_status_t izs_office_pivot_delete(izs_office_pivot_t pivot);

/* Presentations: decks, slides, masters, transitions, notes and timing (22). */
izs_status_t izs_office_presentation_create(izs_office_document_t *out_presentation);
izs_status_t izs_office_presentation_set_size(izs_office_document_t presentation, const izs_office_slide_size *size);
izs_status_t izs_office_presentation_get_slide_count(izs_office_document_t presentation, size_t *out_count);
izs_status_t izs_office_slide_create(izs_office_document_t presentation, size_t index, izs_office_slide_t *out_slide);
izs_status_t izs_office_slide_delete(izs_office_slide_t slide);
izs_status_t izs_office_slide_duplicate(izs_office_slide_t slide, izs_office_slide_t *out_copy);
izs_status_t izs_office_slide_reorder(izs_office_document_t presentation, size_t from_index, size_t to_index);
izs_status_t izs_office_slide_set_layout(izs_office_slide_t slide, const char *layout_id);
izs_status_t izs_office_slide_set_background(izs_office_slide_t slide, uint32_t rgba);
izs_status_t izs_office_slide_set_hidden(izs_office_slide_t slide, uint8_t hidden);
izs_status_t izs_office_slide_set_notes(izs_office_slide_t slide, const char *notes, size_t size);
izs_status_t izs_office_slide_get_notes(izs_office_slide_t slide, izs_data_buffer *out_notes);
izs_status_t izs_office_slide_set_transition(izs_office_slide_t slide, uint32_t transition, uint32_t duration_ms);
izs_status_t izs_office_slide_set_advance_time(izs_office_slide_t slide, uint32_t milliseconds, uint8_t enabled);
izs_status_t izs_office_slide_add_master(izs_office_document_t presentation, const char *name, izs_office_node_t *out_master);
izs_status_t izs_office_slide_apply_master(izs_office_slide_t slide, izs_office_node_t master);
izs_status_t izs_office_presentation_start_show(izs_office_document_t presentation, size_t first_slide, uint32_t flags, izs_office_session_t *out_session);
izs_status_t izs_office_presentation_end_show(izs_office_session_t session);
izs_status_t izs_office_presentation_next_slide(izs_office_session_t session);
izs_status_t izs_office_presentation_previous_slide(izs_office_session_t session);
izs_status_t izs_office_presentation_go_to_slide(izs_office_session_t session, size_t slide_index);
izs_status_t izs_office_presentation_export_frames(izs_office_document_t presentation, uint32_t width, uint32_t height, izs_data_buffer *out_frame_manifest);

/* Shapes, drawing, diagrams, equations and vector graphics (18). */
izs_status_t izs_office_shape_create(izs_office_document_t document, uint32_t shape_kind, izs_office_shape_t *out_shape);
izs_status_t izs_office_shape_delete(izs_office_shape_t shape);
izs_status_t izs_office_shape_set_bounds(izs_office_shape_t shape, double x, double y, double width, double height);
izs_status_t izs_office_shape_get_bounds(izs_office_shape_t shape, double *out_x, double *out_y, double *out_width, double *out_height);
izs_status_t izs_office_shape_set_fill(izs_office_shape_t shape, uint32_t rgba, uint32_t fill_kind);
izs_status_t izs_office_shape_set_stroke(izs_office_shape_t shape, uint32_t rgba, double width_points, uint32_t dash_style);
izs_status_t izs_office_shape_set_rotation(izs_office_shape_t shape, double degrees);
izs_status_t izs_office_shape_set_text(izs_office_shape_t shape, const char *utf8, size_t size);
izs_status_t izs_office_shape_set_z_order(izs_office_shape_t shape, int32_t order);
izs_status_t izs_office_shape_group(const izs_office_shape_t *shapes, size_t count, izs_office_shape_t *out_group);
izs_status_t izs_office_shape_ungroup(izs_office_shape_t group, izs_data_buffer *out_shapes);
izs_status_t izs_office_shape_align(const izs_office_shape_t *shapes, size_t count, uint32_t alignment);
izs_status_t izs_office_shape_distribute(const izs_office_shape_t *shapes, size_t count, uint32_t axis);
izs_status_t izs_office_diagram_create(izs_office_document_t document, uint32_t diagram_kind, izs_office_node_t *out_diagram);
izs_status_t izs_office_diagram_set_data(izs_office_node_t diagram, const void *data, size_t size);
izs_status_t izs_office_equation_insert(izs_office_document_t document, izs_office_range_t at, const char *math_markup, izs_office_node_t *out_equation);
izs_status_t izs_office_vector_import(izs_office_document_t document, izs_office_range_t at, const void *svg, size_t size, izs_office_media_t *out_media);
izs_status_t izs_office_vector_export(izs_office_node_t object, izs_data_buffer *out_svg);

/* PDF viewing, navigation, annotations, forms, signatures and export (24). */
izs_status_t izs_office_pdf_open(const void *bytes, size_t size, izs_office_document_t *out_pdf);
izs_status_t izs_office_pdf_open_file(const char *path, izs_office_document_t *out_pdf);
izs_status_t izs_office_pdf_get_page_count(izs_office_document_t pdf, size_t *out_count);
izs_status_t izs_office_pdf_get_page(izs_office_document_t pdf, size_t index, izs_office_pdf_page_t *out_page);
izs_status_t izs_office_pdf_render_page(izs_office_pdf_page_t page, uint32_t scale_milli, uint32_t image_format, izs_data_buffer *out_image);
izs_status_t izs_office_pdf_get_page_text(izs_office_pdf_page_t page, izs_data_buffer *out_utf8);
izs_status_t izs_office_pdf_search(izs_office_document_t pdf, const char *query, uint32_t flags, izs_data_buffer *out_matches);
izs_status_t izs_office_pdf_get_metadata(izs_office_document_t pdf, izs_data_buffer *out_metadata);
izs_status_t izs_office_pdf_set_metadata(izs_office_document_t pdf, const void *metadata, size_t size);
izs_status_t izs_office_pdf_rotate_page(izs_office_pdf_page_t page, uint32_t degrees);
izs_status_t izs_office_pdf_insert_page(izs_office_document_t pdf, size_t index, izs_office_pdf_page_t source_page);
izs_status_t izs_office_pdf_delete_page(izs_office_document_t pdf, size_t index);
izs_status_t izs_office_pdf_reorder_pages(izs_office_document_t pdf, const uint32_t *indices, size_t count);
izs_status_t izs_office_pdf_merge(const izs_office_document_t *documents, size_t count, izs_data_buffer *out_pdf);
izs_status_t izs_office_pdf_split(izs_office_document_t pdf, const char *page_ranges, izs_data_buffer *out_files);
izs_status_t izs_office_pdf_add_annotation(izs_office_pdf_page_t page, uint32_t annotation_kind, const void *annotation, size_t size, izs_office_node_t *out_annotation);
izs_status_t izs_office_pdf_remove_annotation(izs_office_node_t annotation);
izs_status_t izs_office_pdf_add_link(izs_office_pdf_page_t page, const char *uri, double x, double y, double width, double height);
izs_status_t izs_office_pdf_fill_form_field(izs_office_document_t pdf, const char *field_name, const izs_office_value *value);
izs_status_t izs_office_pdf_get_form_fields(izs_office_document_t pdf, izs_data_buffer *out_fields);
izs_status_t izs_office_pdf_flatten(izs_office_document_t pdf, uint32_t flags, izs_data_buffer *out_pdf);
izs_status_t izs_office_pdf_set_password_protection(izs_office_document_t pdf, const void *password, size_t password_size, uint32_t permissions);
izs_status_t izs_office_pdf_verify_signature(izs_office_document_t pdf, uint32_t signature_index, izs_data_buffer *out_report);
izs_status_t izs_office_pdf_export(izs_office_document_t document, uint32_t flags, izs_data_buffer *out_pdf);

/* Import, export, conversion and interoperability (18). */
izs_status_t izs_office_import_start(const void *bytes, size_t size, uint32_t format, izs_office_import_job_t *out_job);
izs_status_t izs_office_import_start_file(const char *path, uint32_t format_hint, izs_office_import_job_t *out_job);
izs_status_t izs_office_import_get_progress(izs_office_import_job_t job, uint32_t *out_percent);
izs_status_t izs_office_import_finish(izs_office_import_job_t job, izs_office_document_t *out_document);
izs_status_t izs_office_import_cancel(izs_office_import_job_t job);
izs_status_t izs_office_export_start(izs_office_document_t document, uint32_t format, uint32_t flags, izs_office_export_job_t *out_job);
izs_status_t izs_office_export_get_progress(izs_office_export_job_t job, uint32_t *out_percent);
izs_status_t izs_office_export_finish(izs_office_export_job_t job, izs_data_buffer *out_bytes);
izs_status_t izs_office_export_finish_file(izs_office_export_job_t job, const char *path);
izs_status_t izs_office_export_cancel(izs_office_export_job_t job);
izs_status_t izs_office_convert_file(const char *input_path, uint32_t input_format, const char *output_path, uint32_t output_format, uint32_t flags);
izs_status_t izs_office_detect_format(const void *bytes, size_t size, uint32_t *out_format);
izs_status_t izs_office_get_format_capabilities(uint32_t format, izs_data_buffer *out_capabilities);
izs_status_t izs_office_get_import_warnings(izs_office_import_job_t job, izs_data_buffer *out_warnings);
izs_status_t izs_office_get_export_warnings(izs_office_export_job_t job, izs_data_buffer *out_warnings);
izs_status_t izs_office_package_resources(izs_office_document_t document, izs_data_buffer *out_package);
izs_status_t izs_office_extract_resources(izs_office_document_t document, const char *directory, uint32_t flags);
izs_status_t izs_office_verify_external_relationships(izs_office_document_t document, izs_data_buffer *out_report);

/* Comments, review, tracked changes, revisions and collaboration (22). */
izs_status_t izs_office_comment_add(izs_office_document_t document, izs_office_range_t range, const char *text, izs_office_comment_t *out_comment);
izs_status_t izs_office_comment_reply(izs_office_comment_t comment, const char *text, izs_office_comment_t *out_reply);
izs_status_t izs_office_comment_resolve(izs_office_comment_t comment, uint8_t resolved);
izs_status_t izs_office_comment_delete(izs_office_comment_t comment);
izs_status_t izs_office_comment_get_text(izs_office_comment_t comment, izs_data_buffer *out_text);
izs_status_t izs_office_review_enable_tracking(izs_office_document_t document, uint8_t enabled);
izs_status_t izs_office_review_accept_change(izs_office_document_t document, izs_office_revision_t revision);
izs_status_t izs_office_review_reject_change(izs_office_document_t document, izs_office_revision_t revision);
izs_status_t izs_office_review_get_changes(izs_office_document_t document, izs_data_buffer *out_revisions);
izs_status_t izs_office_revision_get_info(izs_office_revision_t revision, izs_office_revision_info *out_info);
izs_status_t izs_office_revision_get_range(izs_office_revision_t revision, izs_office_range_t *out_range);
izs_status_t izs_office_revision_set_author(izs_office_document_t document, const char *author);
izs_status_t izs_office_revision_create_snapshot(izs_office_document_t document, const char *label, izs_office_revision_t *out_revision);
izs_status_t izs_office_revision_restore_snapshot(izs_office_document_t document, izs_office_revision_t revision);
izs_status_t izs_office_collab_create_session(izs_office_document_t document, izs_office_session_t *out_session);
izs_status_t izs_office_collab_join_session(izs_office_session_t session, const char *user_id);
izs_status_t izs_office_collab_leave_session(izs_office_session_t session);
izs_status_t izs_office_collab_get_participants(izs_office_session_t session, izs_data_buffer *out_participants);
izs_status_t izs_office_collab_apply_remote_operation(izs_office_session_t session, const void *operation, size_t operation_size);
izs_status_t izs_office_collab_export_pending_operations(izs_office_session_t session, izs_data_buffer *out_operations);
izs_status_t izs_office_collab_set_presence(izs_office_session_t session, uint32_t presence_state);

/* Accessibility, language, proofing and localization (16). */
izs_status_t izs_office_accessibility_check(izs_office_document_t document, izs_office_accessibility_report_t *out_report);
izs_status_t izs_office_accessibility_get_issue_count(izs_office_accessibility_report_t report, size_t *out_count);
izs_status_t izs_office_accessibility_get_issue(izs_office_accessibility_report_t report, size_t index, izs_office_accessibility_issue *out_issue);
izs_status_t izs_office_accessibility_fix_issue(izs_office_document_t document, uint32_t rule_id, izs_office_node_t node);
izs_status_t izs_office_accessibility_set_reading_order(izs_office_document_t document, const izs_office_node_t *nodes, size_t count);
izs_status_t izs_office_accessibility_set_language(izs_office_node_t node, const char *language_tag);
izs_status_t izs_office_accessibility_set_role(izs_office_node_t node, const char *role);
izs_status_t izs_office_accessibility_set_description(izs_office_node_t node, const char *description);
izs_status_t izs_office_spellcheck(izs_office_document_t document, const char *language_tag, izs_data_buffer *out_issues);
izs_status_t izs_office_grammar_check(izs_office_document_t document, const char *language_tag, izs_data_buffer *out_issues);
izs_status_t izs_office_dictionary_add_word(const char *language_tag, const char *word);
izs_status_t izs_office_dictionary_remove_word(const char *language_tag, const char *word);
izs_status_t izs_office_thesaurus_lookup(const char *language_tag, const char *word, izs_data_buffer *out_synonyms);
izs_status_t izs_office_translate_text(const char *source_language, const char *target_language, const char *text, size_t text_size, izs_data_buffer *out_translation);
izs_status_t izs_office_localization_set_locale(izs_office_document_t document, const char *locale);
izs_status_t izs_office_localization_get_locale(izs_office_document_t document, izs_data_buffer *out_locale);

/* Search, navigation, metadata, outline and document statistics (14). */
izs_status_t izs_office_search_start(izs_office_document_t document, const izs_office_search_options *options, izs_office_search_result_t *out_result);
izs_status_t izs_office_search_get_count(izs_office_search_result_t result, size_t *out_count);
izs_status_t izs_office_search_get_match(izs_office_search_result_t result, size_t index, izs_office_range_t *out_range);
izs_status_t izs_office_search_replace_all(izs_office_document_t document, const char *needle, const char *replacement, uint32_t flags, size_t *out_replaced);
izs_status_t izs_office_outline_get(izs_office_document_t document, izs_data_buffer *out_outline);
izs_status_t izs_office_outline_set_level(izs_office_paragraph_t paragraph, uint32_t level);
izs_status_t izs_office_metadata_set(izs_office_document_t document, const char *key, const char *value);
izs_status_t izs_office_metadata_get(izs_office_document_t document, const char *key, izs_data_buffer *out_value);
izs_status_t izs_office_metadata_remove(izs_office_document_t document, const char *key);
izs_status_t izs_office_statistics_get(izs_office_document_t document, izs_data_buffer *out_statistics);
izs_status_t izs_office_word_count(izs_office_document_t document, uint64_t *out_words, uint64_t *out_characters, uint64_t *out_pages);
izs_status_t izs_office_document_compare(izs_office_document_t left, izs_office_document_t right, izs_data_buffer *out_diff);
izs_status_t izs_office_document_merge_changes(izs_office_document_t base, izs_office_document_t edited, izs_office_document_t *out_merged);

/* Printing, preview, export rasterization and page rendering (10). */
izs_status_t izs_office_print_get_printers(izs_data_buffer *out_printers);
izs_status_t izs_office_print_get_default_printer(izs_data_buffer *out_name);
izs_status_t izs_office_print_preview(izs_office_document_t document, const izs_office_print_options *options, izs_data_buffer *out_preview);
izs_status_t izs_office_print_start(izs_office_document_t document, const izs_office_print_options *options, izs_office_print_job_t *out_job);
izs_status_t izs_office_print_get_status(izs_office_print_job_t job, uint32_t *out_state, uint32_t *out_progress);
izs_status_t izs_office_print_cancel(izs_office_print_job_t job);
izs_status_t izs_office_render_page(izs_office_document_t document, uint32_t page_index, uint32_t dpi, uint32_t format, izs_data_buffer *out_image);
izs_status_t izs_office_render_thumbnail(izs_office_document_t document, uint32_t page_index, uint32_t max_width, uint32_t max_height, izs_data_buffer *out_image);
izs_status_t izs_office_render_document_preview(izs_office_document_t document, uint32_t max_pages, izs_data_buffer *out_contact_sheet);
izs_status_t izs_office_print_set_default_printer(const char *printer_name);

/* Safe automation and macro lifecycle: sandboxed, permissioned, no implicit OS access (12). */
izs_status_t izs_office_macro_create(izs_office_document_t document, const char *name, const char *language, izs_office_macro_t *out_macro);
izs_status_t izs_office_macro_set_source(izs_office_macro_t macro, const char *source, size_t source_size);
izs_status_t izs_office_macro_get_source(izs_office_macro_t macro, izs_data_buffer *out_source);
izs_status_t izs_office_macro_compile(izs_office_macro_t macro, izs_data_buffer *out_diagnostics);
izs_status_t izs_office_macro_run(izs_office_macro_t macro, const void *input, size_t input_size, izs_data_buffer *out_result);
izs_status_t izs_office_macro_cancel(izs_office_macro_t macro);
izs_status_t izs_office_macro_set_permissions(izs_office_macro_t macro, uint64_t permission_mask);
izs_status_t izs_office_macro_get_permissions(izs_office_macro_t macro, uint64_t *out_permission_mask);
izs_status_t izs_office_macro_sign(izs_office_macro_t macro, izs_office_document_t document, izs_data_buffer *out_signature);
izs_status_t izs_office_macro_verify_signature(izs_office_macro_t macro, const void *signature, size_t signature_size);
izs_status_t izs_office_macro_set_execution_limits(izs_office_macro_t macro, uint64_t fuel_limit, uint32_t memory_limit_kib);
izs_status_t izs_office_macro_get_execution_log(izs_office_macro_t macro, izs_data_buffer *out_log);

/* Document protection, redaction, privacy and trust boundaries (12). */
izs_status_t izs_office_protection_set_open_password(izs_office_document_t document, const void *password, size_t password_size);
izs_status_t izs_office_protection_set_edit_password(izs_office_document_t document, const void *password, size_t password_size);
izs_status_t izs_office_protection_set_permissions(izs_office_document_t document, uint64_t permission_mask);
izs_status_t izs_office_protection_get_permissions(izs_office_document_t document, uint64_t *out_permission_mask);
izs_status_t izs_office_protection_lock_range(izs_office_document_t document, izs_office_range_t range, uint32_t lock_flags);
izs_status_t izs_office_protection_unlock_range(izs_office_document_t document, izs_office_range_t range, const void *credential, size_t credential_size);
izs_status_t izs_office_redaction_add(izs_office_document_t document, izs_office_range_t range);
izs_status_t izs_office_redaction_apply(izs_office_document_t document, uint32_t flags, izs_data_buffer *out_report);
izs_status_t izs_office_privacy_remove_personal_metadata(izs_office_document_t document, uint32_t flags);
izs_status_t izs_office_external_content_set_policy(izs_office_document_t document, uint32_t policy);
izs_status_t izs_office_external_content_list(izs_office_document_t document, izs_data_buffer *out_relationships);
izs_status_t izs_office_document_sanitize(izs_office_document_t document, uint32_t flags, izs_data_buffer *out_report);

/* Font discovery, text shaping and layout support (10). */
izs_status_t izs_office_font_list(const char *language_tag, izs_data_buffer *out_fonts);
izs_status_t izs_office_font_open(const char *family, uint32_t weight, uint32_t style, izs_office_font_t *out_font);
izs_status_t izs_office_font_close(izs_office_font_t font);
izs_status_t izs_office_font_get_metrics(izs_office_font_t font, izs_data_buffer *out_metrics);
izs_status_t izs_office_font_has_glyph(izs_office_font_t font, uint32_t unicode_scalar, uint8_t *out_has_glyph);
izs_status_t izs_office_text_measure(izs_office_font_t font, const char *utf8, size_t size, double font_size, double *out_width, double *out_height);
izs_status_t izs_office_text_shape(izs_office_font_t font, const char *utf8, size_t size, const char *language, uint32_t direction, izs_data_buffer *out_glyph_run);
izs_status_t izs_office_text_wrap(izs_office_font_t font, const char *utf8, size_t size, double max_width, double font_size, izs_data_buffer *out_lines);
izs_status_t izs_office_font_embed(izs_office_document_t document, izs_office_font_t font, uint32_t embedding_policy);
izs_status_t izs_office_font_get_fallbacks(const char *family, const char *language, izs_data_buffer *out_fallbacks);

/* Async jobs, cancellation, progress and diagnostics (8). */
izs_status_t izs_office_job_cancel(uint64_t job_handle);
izs_status_t izs_office_job_get_state(uint64_t job_handle, uint32_t *out_state);
izs_status_t izs_office_job_get_progress(uint64_t job_handle, uint64_t *out_completed, uint64_t *out_total);
izs_status_t izs_office_job_get_error(uint64_t job_handle, izs_data_buffer *out_error);
izs_status_t izs_office_session_create(izs_office_document_t document, uint32_t flags, izs_office_session_t *out_session);
izs_status_t izs_office_session_close(izs_office_session_t session);
izs_status_t izs_office_session_set_view_mode(izs_office_session_t session, uint32_t view_mode);
izs_status_t izs_office_session_get_active_document(izs_office_session_t session, izs_office_document_t *out_document);

/* All buffers returned by IZS64 office functions use izs_data_buffer_release(). */
#ifdef __cplusplus
}
#endif
#endif /* IZS64_OFFICE_H */
