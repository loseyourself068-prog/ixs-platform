#ifndef IZS64_ACCESSIBILITY_ADVANCED_H
#define IZS64_ACCESSIBILITY_ADVANCED_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Advanced Accessibility. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_a11y_screen_reader_enable(uint32_t enabled);
izs_status_t izs_a11y_screen_reader_set_voice(const char* voice_id);
izs_status_t izs_a11y_screen_reader_announce(const char* text, uint32_t priority);
izs_status_t izs_a11y_braille_device_enumerate(izs_data_buffer* out_devices);
izs_status_t izs_a11y_braille_display_write(uint64_t device, const void* cells, uint64_t count);
izs_status_t izs_a11y_magnifier_configure(const void* config, uint64_t size);
izs_status_t izs_a11y_high_contrast_set(uint32_t theme_id);
izs_status_t izs_a11y_reduced_motion_set(uint32_t enabled);
izs_status_t izs_a11y_switch_device_enumerate(izs_data_buffer* out_devices);
izs_status_t izs_a11y_switch_event_subscribe(uint64_t device, uint64_t* out_subscription);
izs_status_t izs_a11y_captions_configure(const void* config, uint64_t size);
izs_status_t izs_a11y_accessibility_profile_apply(uint64_t profile);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_ACCESSIBILITY_ADVANCED_H */
