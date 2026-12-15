#ifndef IZS64_V8_NOTIFICATION_RULES_H
#define IZS64_V8_NOTIFICATION_RULES_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Notification Rules. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_notification_rules_v8_create_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_destroy_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_get_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_set_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_enumerate_rules(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_validate_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_enable_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_disable_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_set_priority(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_get_priority(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_set_quiet_hours(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_get_quiet_hours(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_set_channel_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_get_channel_policy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_simulate_rule(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_get_delivery_stats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_watch_rules(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_unwatch_rules(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_export_rules(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_notification_rules_v8_import_rules(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_NOTIFICATION_RULES_H */
