#ifndef IZS64_INTERNATIONAL_TEXT_H
#define IZS64_INTERNATIONAL_TEXT_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* International Text and Typography. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_itext_unicode_normalize(const char* input, uint64_t size, uint32_t form, izs_data_buffer* out_text);
izs_status_t izs_itext_grapheme_iter_create(const char* text, uint64_t size, uint64_t* out_iter);
izs_status_t izs_itext_grapheme_iter_next(uint64_t iter, uint64_t* out_start, uint64_t* out_length);
izs_status_t izs_itext_bidi_resolve(const char* text, uint64_t size, uint32_t base_direction, izs_data_buffer* out_levels);
izs_status_t izs_itext_text_shape(const char* text, uint64_t size, const char* font, izs_data_buffer* out_glyphs);
izs_status_t izs_itext_font_fallback_resolve(const char* locale, const char* script, izs_data_buffer* out_fonts);
izs_status_t izs_itext_line_break_analyze(const char* text, uint64_t size, izs_data_buffer* out_breaks);
izs_status_t izs_itext_word_boundary_analyze(const char* text, uint64_t size, izs_data_buffer* out_boundaries);
izs_status_t izs_itext_collation_compare(const char* locale, const char* a, const char* b, int32_t* out_order);
izs_status_t izs_itext_transliterate(const char* locale, const char* input, uint64_t size, izs_data_buffer* out_text);
izs_status_t izs_itext_input_method_list(const char* locale, izs_data_buffer* out_methods);
izs_status_t izs_itext_input_method_activate(const char* method_id);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_INTERNATIONAL_TEXT_H */
