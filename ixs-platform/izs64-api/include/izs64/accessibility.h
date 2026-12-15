#ifndef IZS64_ACCESSIBILITY_H
#define IZS64_ACCESSIBILITY_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Assistive technologies, semantic UI and accessible interaction. */
/* ABI declarations only; implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_accessibility_handle_t;

izs_status_t izs_accessibility_a11y_get_system_settings(izs_data_buffer* out_settings);
izs_status_t izs_accessibility_a11y_set_system_setting(uint32_t setting_id, const izs_data_buffer* value);
izs_status_t izs_accessibility_a11y_register_tree(uint64_t window, uint64_t* out_tree);
izs_status_t izs_accessibility_a11y_unregister_tree(uint64_t tree);
izs_status_t izs_accessibility_a11y_update_node(uint64_t tree, uint64_t node, const izs_data_buffer* properties);
izs_status_t izs_accessibility_a11y_get_node(uint64_t tree, uint64_t node, izs_data_buffer* out_node);
izs_status_t izs_accessibility_a11y_set_focus(uint64_t tree, uint64_t node);
izs_status_t izs_accessibility_a11y_announce(uint64_t window, const char* text, uint32_t priority);
izs_status_t izs_accessibility_a11y_speech_start(const izs_data_buffer* options, uint64_t* out_session);
izs_status_t izs_accessibility_a11y_speech_stop(uint64_t session);
izs_status_t izs_accessibility_a11y_braille_write(uint64_t device, const izs_data_buffer* cells);
izs_status_t izs_accessibility_a11y_get_contrast_preferences(izs_data_buffer* out_preferences);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_ACCESSIBILITY_H */
