#ifndef IZS64_V8_INPUT_METHOD_H
#define IZS64_V8_INPUT_METHOD_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v8 module: Input Method. Draft API contracts; implementation is platform-service dependent. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_input_method_v8_register_method(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_unregister_method(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_activate_method(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_deactivate_method(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_get_active_method(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_enumerate_methods(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_get_method_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_set_composition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_get_composition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_commit_composition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_cancel_composition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_set_candidates(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_get_candidates(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_select_candidate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_set_conversion_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_get_conversion_mode(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_set_dictionary(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_get_dictionary_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_watch_composition(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_input_method_v8_unwatch_composition(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V8_INPUT_METHOD_H */
