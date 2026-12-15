#ifndef IZS64_CV_H
#define IZS64_CV_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Secure Clipboard & Sharing API: public ABI declarations only; services require separate implementations. */
#include <stddef.h>
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_cv_item_t;
typedef uint64_t izs_cv_snapshot_t;
typedef uint64_t izs_cv_offer_t;
typedef uint64_t izs_cv_grant_t;
typedef uint64_t izs_cv_subscription_t;
typedef uint64_t izs_cv_widget_payload_t;
typedef uint64_t izs_cv_policy_t;
typedef uint64_t izs_cv_audit_cursor_t;
typedef uint64_t izs_cv_secure_channel_t;
typedef uint64_t izs_cv_transfer_t;

typedef enum izs_cv_content_kind { IZS_CV_TEXT=1, IZS_CV_IMAGE=2, IZS_CV_VIDEO=3, IZS_CV_FILE=4, IZS_CV_WIDGET=5, IZS_CV_RICH_TEXT=6 } izs_cv_content_kind;
typedef enum izs_cv_sensitivity { IZS_CV_PUBLIC=0, IZS_CV_PRIVATE=1, IZS_CV_SENSITIVE=2, IZS_CV_SECRET=3 } izs_cv_sensitivity;
typedef enum izs_cv_permission { IZS_CV_PERM_READ=1, IZS_CV_PERM_WRITE=2, IZS_CV_PERM_SHARE=4, IZS_CV_PERM_PERSIST=8, IZS_CV_PERM_EXPORT=16 } izs_cv_permission;
typedef struct izs_cv_item_info { uint32_t struct_size, kind, sensitivity, flags; uint64_t created_ms, expires_ms, byte_size; uint8_t content_hash[32]; char mime_type[128]; char source_app[128]; } izs_cv_item_info;
typedef struct izs_cv_access_request { uint32_t struct_size, permissions, purpose, flags; uint64_t requested_ttl_ms, max_bytes; const char *requesting_app; const char *user_visible_reason; } izs_cv_access_request;
typedef struct izs_cv_policy_config { uint32_t struct_size, flags, max_items, max_item_bytes; uint64_t default_ttl_ms, max_ttl_ms, total_quota_bytes; uint32_t require_user_consent, block_background_reads, redact_sensitive_previews, reserved; } izs_cv_policy_config;
typedef struct izs_cv_audit_event { uint32_t struct_size, event_kind, result, permissions; uint64_t timestamp_ms, item_id_hash; char app_id[128]; char reason[192]; } izs_cv_audit_event;
typedef struct izs_cv_share_options { uint32_t struct_size, flags, permissions, sensitivity; uint64_t expires_after_ms, max_downloads; const char *recipient_app; const char *purpose; } izs_cv_share_options;
typedef struct izs_cv_widget_descriptor { uint32_t struct_size, version, flags, max_state_bytes; const char *widget_type; const char *origin_app; const char *schema_id; } izs_cv_widget_descriptor;

/* Clipboard lifecycle and item operations (18). */
izs_status_t izs_cv_initialize(uint32_t flags);
izs_status_t izs_cv_shutdown(void);
izs_status_t izs_cv_item_create(izs_cv_content_kind kind, const void *bytes, size_t size, izs_cv_item_t *out_item);
izs_status_t izs_cv_item_import_file(const char *path, uint32_t flags, izs_cv_item_t *out_item);
izs_status_t izs_cv_item_get_info(izs_cv_item_t item, izs_cv_item_info *out_info);
izs_status_t izs_cv_item_read(izs_cv_item_t item, izs_data_buffer *out_bytes);
izs_status_t izs_cv_item_write(izs_cv_item_t item, const void *bytes, size_t size);
izs_status_t izs_cv_item_delete(izs_cv_item_t item);
izs_status_t izs_cv_item_duplicate(izs_cv_item_t item, izs_cv_item_t *out_item);
izs_status_t izs_cv_item_clear_all(uint32_t flags);
izs_status_t izs_cv_item_count(size_t *out_count);
izs_status_t izs_cv_item_get_at(size_t index, izs_cv_item_t *out_item);
izs_status_t izs_cv_item_set_primary(izs_cv_item_t item);
izs_status_t izs_cv_item_get_primary(izs_cv_item_t *out_item);
izs_status_t izs_cv_item_get_preview(izs_cv_item_t item, uint32_t max_dimension, izs_data_buffer *out_preview);
izs_status_t izs_cv_item_set_expiry(izs_cv_item_t item, uint64_t expires_after_ms);
izs_status_t izs_cv_item_pin(izs_cv_item_t item, uint8_t pinned);
izs_status_t izs_cv_item_set_sensitivity(izs_cv_item_t item, izs_cv_sensitivity sensitivity);

/* Typed text, image, video, file and widget payloads (18). */
izs_status_t izs_cv_text_set(izs_cv_item_t item, const char *utf8, size_t length);
izs_status_t izs_cv_text_get(izs_cv_item_t item, izs_data_buffer *out_utf8);
izs_status_t izs_cv_text_set_rich(izs_cv_item_t item, const void *data, size_t size, const char *format);
izs_status_t izs_cv_text_get_plain(izs_cv_item_t item, izs_data_buffer *out_utf8);
izs_status_t izs_cv_image_set(izs_cv_item_t item, const void *encoded, size_t size, const char *mime);
izs_status_t izs_cv_image_get_original(izs_cv_item_t item, izs_data_buffer *out_encoded);
izs_status_t izs_cv_image_get_metadata(izs_cv_item_t item, izs_data_buffer *out_sanitized_metadata);
izs_status_t izs_cv_image_strip_metadata(izs_cv_item_t item, uint32_t flags);
izs_status_t izs_cv_video_set(izs_cv_item_t item, const void *encoded, size_t size, const char *mime);
izs_status_t izs_cv_video_get(izs_cv_item_t item, izs_data_buffer *out_encoded);
izs_status_t izs_cv_video_get_thumbnail(izs_cv_item_t item, uint32_t timestamp_ms, izs_data_buffer *out_image);
izs_status_t izs_cv_file_set(izs_cv_item_t item, const char *display_name, const char *mime, const void *data, size_t size);
izs_status_t izs_cv_file_get(izs_cv_item_t item, izs_data_buffer *out_data);
izs_status_t izs_cv_file_get_name(izs_cv_item_t item, izs_data_buffer *out_name);
izs_status_t izs_cv_widget_set(izs_cv_item_t item, const izs_cv_widget_descriptor *descriptor, const void *payload, size_t size);
izs_status_t izs_cv_widget_get(izs_cv_item_t item, izs_cv_widget_descriptor *out_descriptor, izs_data_buffer *out_payload);
izs_status_t izs_cv_widget_validate(izs_cv_item_t item, izs_data_buffer *out_report);
izs_status_t izs_cv_widget_sanitize(izs_cv_item_t item, uint32_t flags);

/* Permission, consent, isolation and policy controls (20). */
izs_status_t izs_cv_request_access(const izs_cv_access_request *request, izs_cv_grant_t *out_grant);
izs_status_t izs_cv_grant_revoke(izs_cv_grant_t grant);
izs_status_t izs_cv_grant_get_permissions(izs_cv_grant_t grant, uint32_t *out_permissions);
izs_status_t izs_cv_grant_is_valid(izs_cv_grant_t grant, uint8_t *out_valid);
izs_status_t izs_cv_grant_set_expiry(izs_cv_grant_t grant, uint64_t ttl_ms);
izs_status_t izs_cv_grant_bind_item(izs_cv_grant_t grant, izs_cv_item_t item);
izs_status_t izs_cv_grant_bind_session(izs_cv_grant_t grant, izs_cv_snapshot_t session);
izs_status_t izs_cv_policy_get(izs_cv_policy_config *out_policy);
izs_status_t izs_cv_policy_set(const izs_cv_policy_config *policy);
izs_status_t izs_cv_policy_reset(uint32_t flags);
izs_status_t izs_cv_policy_set_app_rule(const char *app_id, uint32_t permissions, uint32_t flags);
izs_status_t izs_cv_policy_remove_app_rule(const char *app_id);
izs_status_t izs_cv_policy_check(const char *app_id, izs_cv_item_t item, uint32_t permission, uint8_t *out_allowed);
izs_status_t izs_cv_consent_request(const char *app_id, uint32_t permissions, const char *purpose, izs_cv_grant_t *out_grant);
izs_status_t izs_cv_consent_revoke_app(const char *app_id);
izs_status_t izs_cv_session_lock(uint32_t flags);
izs_status_t izs_cv_session_unlock(uint32_t flags);
izs_status_t izs_cv_secure_desktop_state(uint8_t *out_locked);
izs_status_t izs_cv_set_foreground_app(const char *app_id);
izs_status_t izs_cv_notify_user(const char *app_id, uint32_t event_kind);

/* Secure sharing and controlled transfer (16). */
izs_status_t izs_cv_share_create(izs_cv_item_t item, const izs_cv_share_options *options, izs_cv_offer_t *out_offer);
izs_status_t izs_cv_share_accept(izs_cv_offer_t offer, izs_cv_grant_t *out_grant);
izs_status_t izs_cv_share_reject(izs_cv_offer_t offer);
izs_status_t izs_cv_share_revoke(izs_cv_offer_t offer);
izs_status_t izs_cv_share_get_link_token(izs_cv_offer_t offer, izs_data_buffer *out_token);
izs_status_t izs_cv_share_import_token(const void *token, size_t token_size, izs_cv_offer_t *out_offer);
izs_status_t izs_cv_transfer_begin(izs_cv_offer_t offer, izs_cv_transfer_t *out_transfer);
izs_status_t izs_cv_transfer_read(izs_cv_transfer_t transfer, void *buffer, size_t capacity, size_t *out_read);
izs_status_t izs_cv_transfer_write(izs_cv_transfer_t transfer, const void *buffer, size_t size, size_t *out_written);
izs_status_t izs_cv_transfer_pause(izs_cv_transfer_t transfer);
izs_status_t izs_cv_transfer_resume(izs_cv_transfer_t transfer);
izs_status_t izs_cv_transfer_cancel(izs_cv_transfer_t transfer);
izs_status_t izs_cv_transfer_get_progress(izs_cv_transfer_t transfer, uint64_t *out_done, uint64_t *out_total);
izs_status_t izs_cv_transfer_verify(izs_cv_transfer_t transfer, uint8_t *out_valid);
izs_status_t izs_cv_transfer_commit(izs_cv_transfer_t transfer, izs_cv_item_t *out_item);
izs_status_t izs_cv_transfer_set_rate_limit(izs_cv_transfer_t transfer, uint64_t bytes_per_second);

/* Snapshots, history, cleanup and audit (18). */
izs_status_t izs_cv_snapshot_create(uint32_t flags, izs_cv_snapshot_t *out_snapshot);
izs_status_t izs_cv_snapshot_restore(izs_cv_snapshot_t snapshot, uint32_t flags);
izs_status_t izs_cv_snapshot_close(izs_cv_snapshot_t snapshot);
izs_status_t izs_cv_history_enable(uint32_t flags);
izs_status_t izs_cv_history_disable(void);
izs_status_t izs_cv_history_clear(uint64_t before_timestamp_ms);
izs_status_t izs_cv_history_search(const char *query, uint32_t limit, izs_data_buffer *out_results);
izs_status_t izs_cv_history_export(uint32_t flags, izs_data_buffer *out_data);
izs_status_t izs_cv_history_import(const void *data, size_t size, uint32_t flags);
izs_status_t izs_cv_audit_open(uint64_t since_ms, izs_cv_audit_cursor_t *out_cursor);
izs_status_t izs_cv_audit_next(izs_cv_audit_cursor_t cursor, izs_cv_audit_event *out_event);
izs_status_t izs_cv_audit_close(izs_cv_audit_cursor_t cursor);
izs_status_t izs_cv_audit_export(uint64_t from_ms, uint64_t to_ms, izs_data_buffer *out_report);
izs_status_t izs_cv_secure_wipe_item(izs_cv_item_t item, uint32_t wipe_flags);
izs_status_t izs_cv_secure_wipe_history(uint32_t wipe_flags);
izs_status_t izs_cv_storage_get_usage(uint64_t *out_used, uint64_t *out_limit);
izs_status_t izs_cv_storage_compact(uint32_t flags);
izs_status_t izs_cv_integrity_verify(izs_cv_item_t item, uint8_t *out_valid);

#ifdef __cplusplus
}
#endif

#endif /* IZS64_CV_H */
