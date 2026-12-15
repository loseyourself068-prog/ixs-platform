#ifndef IZS64_LOCALIZATION_H
#define IZS64_LOCALIZATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Locale, language, calendars, collation and regional formats. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_localization_handle_t;

izs_status_t izs_localization_locale_get_current(izs_data_buffer* out_locale);
izs_status_t izs_localization_locale_set_current(const char* locale_tag);
izs_status_t izs_localization_locale_enumerate(izs_data_buffer* out_locales);
izs_status_t izs_localization_locale_format_number(double value, const char* locale_tag, izs_data_buffer* out_text);
izs_status_t izs_localization_locale_parse_number(const char* text, const char* locale_tag, double* out_value);
izs_status_t izs_localization_locale_format_datetime(int64_t timestamp, const char* locale_tag, const char* pattern, izs_data_buffer* out_text);
izs_status_t izs_localization_locale_get_calendar(const char* locale_tag, izs_data_buffer* out_calendar);
izs_status_t izs_localization_locale_convert_calendar(int64_t timestamp, uint32_t calendar_id, izs_data_buffer* out_fields);
izs_status_t izs_localization_locale_collate(const char* left, const char* right, const char* locale_tag, int32_t* out_order);
izs_status_t izs_localization_locale_normalize_text(const char* text, uint32_t normalization, izs_data_buffer* out_text);
izs_status_t izs_localization_locale_get_direction(const char* locale_tag, uint32_t* out_direction);
izs_status_t izs_localization_locale_get_time_zones(izs_data_buffer* out_time_zones);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_LOCALIZATION_H */
