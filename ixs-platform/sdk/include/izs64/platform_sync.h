#ifndef IZS64_PLATFORM_SYNC_H
#define IZS64_PLATFORM_SYNC_H
/* IZS64 Platform Detection, Adaptation and Developer Target Policy API.
 * Declaration-only contract. Privileged actions are brokered services. */
#include <stddef.h>
#include <stdint.h>
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_platform_context_t;
typedef uint64_t izs_platform_subscription_t;

/* Host-runtime status values for this implemented subset. */
#define IZS_PLATFORM_OK 0
#define IZS_PLATFORM_INVALID_ARGUMENT (-1)
#define IZS_PLATFORM_NOT_FOUND (-2)
#define IZS_PLATFORM_UNSUPPORTED (-3)
#define IZS_PLATFORM_INCOMPATIBLE (-4)

typedef enum izs_platform_form_factor {
 IZS_PLATFORM_DESKTOP=1, IZS_PLATFORM_MOBILE, IZS_PLATFORM_TABLET,
 IZS_PLATFORM_FOLDABLE, IZS_PLATFORM_FLIP, IZS_PLATFORM_TV,
 IZS_PLATFORM_WEARABLE, IZS_PLATFORM_EMBEDDED
} izs_platform_form_factor;
typedef struct izs_platform_info {
 uint32_t struct_size; uint32_t version; uint32_t form_factor; uint32_t flags;
 uint32_t os_family; uint32_t architecture; uint32_t display_count;
 uint32_t reserved; uint64_t capability_bits; char platform_id[128]; uint32_t runtime_abi; uint32_t reserved2;
} izs_platform_info;
typedef struct izs_display_info {
 uint32_t struct_size; uint32_t display_index; uint32_t width_px; uint32_t height_px;
 uint32_t refresh_millihz; uint32_t scale_milli; uint32_t rotation; uint32_t flags;
} izs_display_info;
typedef struct izs_platform_target_policy {
 uint32_t struct_size; uint32_t version; uint64_t allowed_form_factors;
 uint64_t denied_capabilities; uint32_t minimum_abi; uint32_t maximum_abi;
 uint32_t flags; uint32_t reserved;
} izs_platform_target_policy;
typedef struct izs_platform_adaptation {
 uint32_t struct_size; uint32_t form_factor; uint32_t layout_class; uint32_t density_class;
 uint32_t window_mode; uint32_t input_profile; uint32_t accessibility_flags; uint32_t reserved;
} izs_platform_adaptation;

/* Context lifecycle and device/platform discovery. */
izs_status_t izs_platform_context_create(izs_platform_context_t *out_context);
izs_status_t izs_platform_context_destroy(izs_platform_context_t context);
/* Provider bridge: OS-specific discovery code publishes a validated snapshot.
 * This function does not probe hardware or grant privileges. */
izs_status_t izs_platform_context_update_snapshot(izs_platform_context_t context,
                                                   const izs_platform_info *info,
                                                   const izs_display_info *displays,
                                                   uint32_t display_count);
izs_status_t izs_platform_detect(izs_platform_context_t context, izs_platform_info *out_info);
izs_status_t izs_platform_get_form_factor(izs_platform_context_t context, uint32_t *out_form_factor);
izs_status_t izs_platform_get_capabilities(izs_platform_context_t context, uint64_t *out_capabilities);
izs_status_t izs_platform_get_display_count(izs_platform_context_t context, uint32_t *out_count);
izs_status_t izs_platform_get_display_info(izs_platform_context_t context, uint32_t index, izs_display_info *out_info);
izs_status_t izs_platform_get_input_profile(izs_platform_context_t context, uint32_t *out_profile);
izs_status_t izs_platform_get_runtime_abi(izs_platform_context_t context, uint32_t *out_abi);

/* Adaptation recommendations and notifications. */
izs_status_t izs_platform_get_adaptation(izs_platform_context_t context, izs_platform_adaptation *out_adaptation);
izs_status_t izs_platform_adapt_interface(izs_platform_context_t context, uint32_t application_profile, izs_platform_adaptation *out_adaptation);
izs_status_t izs_platform_subscribe(izs_platform_context_t context, uint64_t event_mask, izs_platform_subscription_t *out_subscription);
izs_status_t izs_platform_unsubscribe(izs_platform_subscription_t subscription);
izs_status_t izs_platform_get_change_event(izs_platform_subscription_t subscription, void *out_event, size_t event_size, uint32_t timeout_ms);

/* Developer-authored target restrictions. Policy cannot grant privileges. */
izs_status_t izs_platform_set_target_policy(izs_platform_context_t context, const izs_platform_target_policy *policy);
izs_status_t izs_platform_get_target_policy(izs_platform_context_t context, izs_platform_target_policy *out_policy);
izs_status_t izs_platform_validate_target(izs_platform_context_t context, const izs_platform_target_policy *policy, uint8_t *out_compatible);
izs_status_t izs_platform_get_compatibility_report(izs_platform_context_t context, const izs_platform_target_policy *policy, izs_data_buffer *out_report);

/* Convenience entry point for applications. */
izs_status_t izs_platform_sync(izs_platform_context_t context, izs_platform_adaptation *out_adaptation);
#ifdef __cplusplus
}
#endif
#endif
