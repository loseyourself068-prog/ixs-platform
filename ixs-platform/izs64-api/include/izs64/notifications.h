#ifndef IZS64_NOTIFICATIONS_H
#define IZS64_NOTIFICATIONS_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 System notifications, channels, actions and delivery policy. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_notifications_handle_t;

izs_status_t izs_notifications_notification_channel_create(const char* app_id, const izs_data_buffer* config, uint64_t* out_channel);
izs_status_t izs_notifications_notification_channel_update(uint64_t channel, const izs_data_buffer* config);
izs_status_t izs_notifications_notification_channel_delete(uint64_t channel);
izs_status_t izs_notifications_notification_post(uint64_t channel, const izs_data_buffer* payload, uint64_t* out_notification);
izs_status_t izs_notifications_notification_update(uint64_t notification, const izs_data_buffer* payload);
izs_status_t izs_notifications_notification_dismiss(uint64_t notification);
izs_status_t izs_notifications_notification_dismiss_all(const char* app_id);
izs_status_t izs_notifications_notification_schedule(uint64_t channel, int64_t timestamp, const izs_data_buffer* payload, uint64_t* out_schedule);
izs_status_t izs_notifications_notification_cancel_schedule(uint64_t schedule);
izs_status_t izs_notifications_notification_set_quiet_hours(const izs_data_buffer* policy);
izs_status_t izs_notifications_notification_get_permission(const char* app_id, uint32_t* out_permission);
izs_status_t izs_notifications_notification_request_permission(const char* app_id, uint64_t* out_request);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_NOTIFICATIONS_H */
