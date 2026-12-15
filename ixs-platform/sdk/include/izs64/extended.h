#ifndef IZS64_EXTENDED_H
#define IZS64_EXTENDED_H

/* IZS64 Extended APIs: connectivity, database, crypto, notifications,
 * networking, application integration, text and system information.
 * SPDX-License-Identifier: GPL-2.0-or-later
 * Declarations only; implementations are supplied by the relevant IZS64 services.
 */
#include <stddef.h>
#include <stdint.h>
#include "data.h" /* shared izs_status_t and C linkage conventions */

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_bluetooth_device_t;
typedef uint64_t izs_usb_device_t;
typedef uint64_t izs_db_t;
typedef uint64_t izs_db_cursor_t;
typedef uint64_t izs_crypto_key_t;
typedef uint64_t izs_notification_t;
typedef uint64_t izs_http_request_t;
typedef uint64_t izs_websocket_t;
typedef uint64_t izs_transfer_t;
typedef uint64_t izs_font_t;
typedef uint64_t izs_text_layout_t;

typedef struct izs_bluetooth_device_info { uint32_t struct_size; uint32_t flags; char name[256]; uint8_t address[8]; int32_t rssi; uint32_t device_class; } izs_bluetooth_device_info;
typedef struct izs_usb_device_info { uint32_t struct_size; uint16_t vendor_id, product_id; uint8_t class_code, subclass_code, protocol; uint8_t reserved; char manufacturer[128]; char product[128]; } izs_usb_device_info;
typedef struct izs_db_value { uint32_t type; uint32_t flags; size_t size; const void *data; } izs_db_value;
typedef struct izs_http_request_options { uint32_t struct_size; uint32_t flags; uint32_t timeout_ms; const char *content_type; const char *user_agent; } izs_http_request_options;
typedef struct izs_http_response_info { uint32_t struct_size; uint32_t status_code; uint64_t content_length; const char *content_type; } izs_http_response_info;
typedef struct izs_transfer_info { uint32_t struct_size; uint32_t state; uint64_t total_bytes; uint64_t transferred_bytes; int32_t last_error; } izs_transfer_info;
typedef struct izs_font_metrics { uint32_t struct_size; float ascent, descent, line_gap; } izs_font_metrics;
typedef struct izs_system_build_info { uint32_t struct_size; uint32_t abi_version; uint64_t build_number; char version[64]; char architecture[32]; char build_id[64]; } izs_system_build_info;

/* Bluetooth and USB (10) */
izs_status_t izs_bluetooth_initialize(void);
izs_status_t izs_bluetooth_scan(uint32_t timeout_ms);
izs_status_t izs_bluetooth_get_devices(izs_bluetooth_device_t *items, size_t capacity, size_t *out_count);
izs_status_t izs_bluetooth_connect(izs_bluetooth_device_t device);
izs_status_t izs_bluetooth_disconnect(izs_bluetooth_device_t device);
izs_status_t izs_bluetooth_get_info(izs_bluetooth_device_t device, izs_bluetooth_device_info *out_info);
izs_status_t izs_usb_get_device_count(size_t *out_count);
izs_status_t izs_usb_get_device_info(size_t index, izs_usb_device_info *out_info);
izs_status_t izs_usb_open_device(size_t index, izs_usb_device_t *out_device);
izs_status_t izs_usb_close_device(izs_usb_device_t device);

/* Database (10) */
izs_status_t izs_db_open(const char *path, uint32_t flags, izs_db_t *out_db);
izs_status_t izs_db_close(izs_db_t db);
izs_status_t izs_db_create(izs_db_t db, const char *schema);
izs_status_t izs_db_delete(izs_db_t db, const char *object_name);
izs_status_t izs_db_execute(izs_db_t db, const char *statement);
izs_status_t izs_db_query(izs_db_t db, const char *statement, izs_db_cursor_t *out_cursor);
izs_status_t izs_db_fetch(izs_db_cursor_t cursor, izs_db_value *values, size_t capacity, size_t *out_count);
izs_status_t izs_db_begin_transaction(izs_db_t db);
izs_status_t izs_db_commit(izs_db_t db);
izs_status_t izs_db_rollback(izs_db_t db);

/* Cryptography (8) */
izs_status_t izs_crypto_aes_encrypt(izs_crypto_key_t key, const void *nonce, size_t nonce_size, const void *input, size_t input_size, izs_data_buffer *out);
izs_status_t izs_crypto_aes_decrypt(izs_crypto_key_t key, const void *nonce, size_t nonce_size, const void *input, size_t input_size, izs_data_buffer *out);
izs_status_t izs_crypto_hmac(uint32_t algorithm, izs_crypto_key_t key, const void *data, size_t size, izs_data_buffer *out);
izs_status_t izs_crypto_pbkdf2(uint32_t algorithm, const void *password, size_t password_size, const void *salt, size_t salt_size, uint32_t iterations, izs_data_buffer *out);
izs_status_t izs_crypto_argon2(const void *password, size_t password_size, const void *salt, size_t salt_size, uint32_t memory_kib, uint32_t iterations, uint32_t lanes, izs_data_buffer *out);
izs_status_t izs_crypto_x25519(izs_crypto_key_t private_key, const uint8_t peer_public_key[32], uint8_t out_shared_secret[32]);
izs_status_t izs_crypto_generate_keypair(uint32_t algorithm, izs_crypto_key_t *out_private_key, izs_data_buffer *out_public_key);
izs_status_t izs_crypto_certificate_verify(const void *certificate, size_t certificate_size, const void *trust_store, size_t trust_store_size);

/* Notifications (6) */
izs_status_t izs_notification_create(const char *title, const char *body, izs_notification_t *out_notification);
izs_status_t izs_notification_update(izs_notification_t notification, const char *title, const char *body);
izs_status_t izs_notification_remove(izs_notification_t notification);
izs_status_t izs_notification_get_info(izs_notification_t notification, void *out_info, size_t info_size);
izs_status_t izs_notification_set_action(izs_notification_t notification, uint32_t action_id, const char *label);
izs_status_t izs_notification_get_permission(uint32_t *out_permission_state);

/* HTTP, WebSocket and transfers (10) */
izs_status_t izs_http_request(const char *method, const char *url, const izs_http_request_options *options, izs_http_request_t *out_request);
izs_status_t izs_http_response_read(izs_http_request_t request, void *buffer, size_t capacity, size_t *out_read);
izs_status_t izs_http_response_get_status(izs_http_request_t request, izs_http_response_info *out_info);
izs_status_t izs_websocket_connect(const char *url, const char *protocol, izs_websocket_t *out_socket);
izs_status_t izs_websocket_send(izs_websocket_t socket, const void *data, size_t size, uint32_t flags);
izs_status_t izs_websocket_receive(izs_websocket_t socket, void *buffer, size_t capacity, size_t *out_read, uint32_t *out_flags);
izs_status_t izs_transfer_start(const char *url, const char *destination, izs_transfer_t *out_transfer);
izs_status_t izs_transfer_pause(izs_transfer_t transfer);
izs_status_t izs_transfer_resume(izs_transfer_t transfer);
izs_status_t izs_transfer_cancel(izs_transfer_t transfer);

/* Application integration (8) */
izs_status_t izs_app_get_metadata(const char *app_id, void *out_metadata, size_t metadata_size);
izs_status_t izs_app_get_permissions(const char *app_id, uint64_t *out_permissions, size_t capacity, size_t *out_count);
izs_status_t izs_app_register_protocol(const char *app_id, const char *scheme);
izs_status_t izs_app_register_file_handler(const char *app_id, const char *mime_type, const char *extension);
izs_status_t izs_app_open_uri(const char *uri);
izs_status_t izs_app_get_launch_arguments(char *buffer, size_t capacity, size_t *out_required);
izs_status_t izs_app_request_background_execution(uint32_t requested_duration_ms);
izs_status_t izs_app_get_resource_usage(const char *app_id, void *out_usage, size_t usage_size);

/* Fonts and text layout (7) */
izs_status_t izs_font_load(const char *path, uint32_t face_index, izs_font_t *out_font);
izs_status_t izs_font_unload(izs_font_t font);
izs_status_t izs_font_get_metrics(izs_font_t font, float pixel_size, izs_font_metrics *out_metrics);
izs_status_t izs_text_shape(const char *utf8, size_t size, const char *locale, uint32_t direction, izs_text_layout_t *out_layout);
izs_status_t izs_text_measure(izs_text_layout_t layout, float *out_width, float *out_height);
izs_status_t izs_text_render(izs_text_layout_t layout, void *surface, size_t surface_size, int32_t x, int32_t y);
izs_status_t izs_text_get_direction(const char *utf8, size_t size, uint32_t *out_direction);

/* System information and preferences (7) */
izs_status_t izs_system_get_version(char *buffer, size_t capacity, size_t *out_required);
izs_status_t izs_system_get_build_info(izs_system_build_info *out_info);
izs_status_t izs_system_get_locale(char *buffer, size_t capacity, size_t *out_required);
izs_status_t izs_system_get_theme(uint32_t *out_theme);
izs_status_t izs_system_set_theme(uint32_t theme);
izs_status_t izs_system_get_uptime(uint64_t *out_nanoseconds);
izs_status_t izs_system_get_resource_limits(void *out_limits, size_t limits_size);

/* All izs_data_buffer outputs are released with izs_data_buffer_release().
 * Service-backed operations are not necessarily kernel syscalls. */
#ifdef __cplusplus
}
#endif
#endif /* IZS64_EXTENDED_H */
