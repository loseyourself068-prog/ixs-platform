#ifndef IZS64_LANGUAGE_H
#define IZS64_LANGUAGE_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Translation and Language Services. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_language_detect_language(const char* text, uint64_t size, izs_data_buffer* out_result);
izs_status_t izs_language_language_list(izs_data_buffer* out_languages);
izs_status_t izs_language_translation_engine_list(izs_data_buffer* out_engines);
izs_status_t izs_language_translation_job_create(const char* source, const char* target, uint64_t* out_job);
izs_status_t izs_language_translation_job_submit(uint64_t job, const char* text, uint64_t size);
izs_status_t izs_language_translation_job_result(uint64_t job, izs_data_buffer* out_text);
izs_status_t izs_language_translation_job_cancel(uint64_t job);
izs_status_t izs_language_glossary_create(const char* name, uint64_t* out_glossary);
izs_status_t izs_language_glossary_add_term(uint64_t glossary, const char* source, const char* target);
izs_status_t izs_language_glossary_remove_term(uint64_t glossary, const char* source);
izs_status_t izs_language_locale_quality_query(const char* locale, uint32_t* out_level);
izs_status_t izs_language_offline_model_status(const char* model_id, uint32_t* out_status);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_LANGUAGE_H */
