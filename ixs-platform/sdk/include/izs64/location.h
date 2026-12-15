#ifndef IZS64_LOCATION_H
#define IZS64_LOCATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Location Framework. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_location_provider_enumerate(izs_data_buffer* out_providers);
izs_status_t izs_location_permission_request(uint64_t app, uint32_t precision, uint64_t* out_request);
izs_status_t izs_location_permission_revoke(uint64_t app);
izs_status_t izs_location_position_get_last(uint64_t provider, izs_data_buffer* out_position);
izs_status_t izs_location_position_subscribe(uint64_t provider, uint32_t interval_ms, uint64_t* out_subscription);
izs_status_t izs_location_position_unsubscribe(uint64_t subscription);
izs_status_t izs_location_geofence_create(const void* region, uint64_t size, uint64_t* out_fence);
izs_status_t izs_location_geofence_remove(uint64_t fence);
izs_status_t izs_location_geofence_event_subscribe(uint64_t fence, uint64_t* out_subscription);
izs_status_t izs_location_provider_accuracy_query(uint64_t provider, uint32_t* out_accuracy);
izs_status_t izs_location_privacy_indicator_state(uint32_t* out_active);
izs_status_t izs_location_location_history_clear(uint64_t app);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_LOCATION_H */
