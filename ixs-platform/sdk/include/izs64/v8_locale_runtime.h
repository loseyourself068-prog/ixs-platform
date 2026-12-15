#ifndef IZS64_V8_LOCALE_RUNTIME_H
#define IZS64_V8_LOCALE_RUNTIME_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Locale Runtime. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_locale_runtime_v8_create_context(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_destroy_context(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_set_locale(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_get_locale(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_list_locales(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_resolve_fallback(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_format_number(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_format_currency(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_format_datetime(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_format_duration(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_format_relative_time(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_format_list(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_format_message(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_parse_number(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_parse_datetime(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_get_calendar(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_get_week_rules(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_get_measurement_system(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_watch_locale(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_locale_runtime_v8_unwatch_locale(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_LOCALE_RUNTIME_H */
