#ifndef IZS64_V8_WINDOW_INPUT_ROUTING_H
#define IZS64_V8_WINDOW_INPUT_ROUTING_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Window Input Routing. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_window_input_routing_v8_register_target(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_unregister_target(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_set_focus_target(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_get_focus_target(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_set_capture_target(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_release_capture(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_route_pointer(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_route_keyboard(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_route_touch(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_set_hit_test_region(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_get_hit_test_region(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_set_input_priority(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_get_input_priority(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_set_modal_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_get_modal_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_cancel_pointer_sequence(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_get_routing_stats(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_watch_focus(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_unwatch_focus(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_window_input_routing_v8_reset_routing(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_WINDOW_INPUT_ROUTING_H */
