#ifndef IZS64_V8_CLIPBOARD_HISTORY_H
#define IZS64_V8_CLIPBOARD_HISTORY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Clipboard History. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_clipboard_history_v8_create_history(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_destroy_history(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_get_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_enumerate_entries(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_append_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_update_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_remove_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_clear_history(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_pin_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_unpin_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_get_entry_metadata(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_set_entry_expiry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_get_entry_expiry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_search_entries(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_export_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_import_entry(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_set_retention_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_get_retention_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_watch_history(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_clipboard_history_v8_unwatch_history(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_CLIPBOARD_HISTORY_H */
