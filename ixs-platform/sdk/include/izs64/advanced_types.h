#ifndef IZS64_ADVANCED_TYPES_H
#define IZS64_ADVANCED_TYPES_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <stdint.h>
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Opaque IZS64 handles and versioned configuration records. */
/* Forward declarations for v4 infrastructure ABI records. */
typedef struct izs_boot_info izs_boot_info;
typedef struct izs_firmware_info izs_firmware_info;
typedef struct izs_sandbox_config izs_sandbox_config;
typedef struct izs_resource_limits izs_resource_limits;
typedef struct izs_gpu_info izs_gpu_info;
typedef struct izs_gpu_resource_desc izs_gpu_resource_desc;
typedef struct izs_firewall_rule izs_firewall_rule;
typedef struct izs_network_qos izs_network_qos;
typedef struct izs_storage_info izs_storage_info;
typedef struct izs_storage_pool_desc izs_storage_pool_desc;
typedef struct izs_storage_health izs_storage_health;
typedef struct izs_driver_info izs_driver_info;
typedef struct izs_user_info izs_user_info;
typedef struct izs_resource_usage izs_resource_usage;
typedef struct izs_async_operation izs_async_operation;
typedef struct izs_async_result izs_async_result;
typedef struct izs_abi_requirements izs_abi_requirements;
typedef struct izs_abi_result izs_abi_result;
typedef struct izs_deprecation_info izs_deprecation_info;
typedef struct izs_error_info izs_error_info;
typedef struct izs_metrics_filter izs_metrics_filter;


typedef uint64_t izs_audio_stream_t;
typedef uint64_t izs_broadcast_session_t;
typedef uint64_t izs_cad_document_t;
typedef uint64_t izs_camera_t;
typedef uint64_t izs_cloud_sync_t;
typedef uint64_t izs_cluster_node_t;
typedef uint64_t izs_color_profile_t;
typedef uint64_t izs_compute_context_t;
typedef uint64_t izs_enrollment_t;
typedef uint64_t izs_fs_watch_t;
typedef uint64_t izs_game_controller_t;
typedef uint64_t izs_gis_dataset_t;
typedef uint64_t izs_identity_t;
typedef uint64_t izs_ipc_channel_t;
typedef uint64_t izs_kernel_diag_t;
typedef uint64_t izs_memory_region_t;
typedef uint64_t izs_migration_t;
typedef uint64_t izs_plugin_runtime_t;
typedef uint64_t izs_process_t;
typedef uint64_t izs_robot_device_t;
typedef uint64_t izs_sci_image_t;
typedef uint64_t izs_thread_t;
typedef uint64_t izs_trace_t;
typedef uint64_t izs_web_context_t;
typedef uint64_t izs_workspace_t;
typedef struct { uint32_t size; uint32_t flags; const char* name; } izs_process_create_info;
typedef struct { uint32_t size; uint32_t flags; uint64_t stack_size; } izs_thread_create_info;
typedef struct { uint32_t size; uint32_t flags; uint64_t sample_rate; uint32_t channels; uint32_t format; } izs_audio_stream_config;
typedef struct { uint32_t size; uint32_t flags; float position[3]; float orientation[4]; } izs_audio_spatial_config;
typedef struct { uint32_t size; uint32_t flags; uint32_t width; uint32_t height; uint32_t pixel_format; } izs_camera_capture_config;
typedef struct { uint32_t size; uint32_t flags; int32_t exposure; int32_t focus_mode; int32_t zoom; } izs_camera_controls;
typedef struct { uint32_t size; uint32_t flags; uint64_t display_id; } izs_surface_config;
typedef struct { float m[6]; } izs_transform2d;
typedef struct { uint32_t size; uint32_t flags; uint64_t memory_limit; uint64_t time_limit_ns; } izs_compute_context_config;
typedef struct { uint32_t size; uint32_t flags; uint32_t source_crs; uint32_t target_crs; } izs_gis_query;
typedef struct { uint32_t size; uint32_t flags; uint64_t start_x,start_y,width,height; } izs_gis_raster_window;
typedef struct { uint32_t size; uint32_t flags; uint64_t point_count; const double* xyz; } izs_robot_trajectory;
typedef struct { uint32_t size; uint32_t flags; uint32_t type; double value; } izs_cad_constraint;
typedef struct { uint32_t size; uint32_t flags; double tolerance; uint32_t max_iterations; } izs_cad_mesh_config;
typedef struct { uint32_t size; uint32_t flags; uint32_t solver; double duration; } izs_cad_simulation_config;
typedef struct { uint32_t size; uint32_t flags; uint32_t intent; uint32_t rendering_flags; } izs_color_proof_config;
typedef struct { uint32_t size; uint32_t flags; uint32_t width,height; uint32_t video_codec,audio_codec; } izs_broadcast_config;
typedef struct { uint32_t size; uint32_t flags; const char* uri; uint32_t kind; } izs_broadcast_input;
typedef struct { uint32_t size; uint32_t flags; const char* uri; uint32_t protocol; } izs_broadcast_output;
typedef struct { uint32_t size; uint32_t flags; double calibration[16]; } izs_sci_calibration;
typedef struct { uint32_t size; uint32_t flags; double strength; uint32_t method; } izs_sci_denoise_config;
typedef struct { uint32_t size; uint32_t flags; uint32_t method; double threshold; } izs_sci_segment_config;
typedef struct { uint32_t size; uint32_t flags; uint32_t measurement_kind; } izs_sci_measurement;
typedef struct { uint32_t size; uint32_t flags; uint32_t max_nodes; } izs_cluster_query;
typedef struct { uint32_t size; uint32_t flags; uint64_t memory_limit; uint64_t cpu_time_limit_ns; } izs_distributed_job;
typedef struct { uint32_t size; uint32_t flags; uint64_t memory_limit; uint64_t fuel_limit; } izs_plugin_runtime_config;
typedef struct { uint32_t size; uint32_t flags; const char* origin; uint64_t capability_mask; } izs_web_context_config;
typedef struct { uint32_t size; uint32_t flags; uint64_t allowed_origins; uint64_t blocked_resource_types; } izs_web_resource_policy;
typedef struct { uint32_t size; uint32_t flags; uint32_t level; uint64_t since_ns; } izs_log_query;
typedef struct { uint32_t size; uint32_t flags; uint64_t category_mask; uint64_t buffer_limit; } izs_trace_config;
typedef struct { uint32_t size; uint32_t flags; uint64_t subject_id; uint64_t policy_id; } izs_device_enrollment_info;
typedef struct { uint32_t size; uint32_t flags; uint64_t since_ns; uint64_t category_mask; } izs_audit_query;
typedef struct { uint32_t size; uint32_t flags; uint64_t app_id; uint64_t restrictions; } izs_app_restriction;
typedef struct { uint32_t size; uint32_t flags; const char* source; const char* destination; uint64_t selection_mask; } izs_migration_plan;
typedef struct { uint32_t size; uint32_t flags; uint32_t backend; uint64_t memory_limit; } izs_compute_context_info;
typedef struct { uint32_t size; uint32_t flags; uint32_t format; uint32_t usage; } izs_game_input_map;
typedef struct { uint32_t size; uint32_t flags; uint32_t waveform; float amplitude; uint64_t duration_ns; } izs_haptic_effect;
typedef uint64_t izs_fs_snapshot_t;
typedef uint64_t izs_shared_memory_t;
typedef uint64_t izs_event_subscription_t;
typedef uint64_t izs_game_input_map_t;
typedef uint64_t izs_surface_t;
typedef uint64_t izs_compute_buffer_t;
typedef uint64_t izs_compute_kernel_t;
typedef uint64_t izs_cad_entity_t;
typedef uint64_t izs_cad_mesh_t;
typedef uint64_t izs_cad_job_t;
typedef uint64_t izs_color_transform_t;
typedef uint64_t izs_broadcast_session_t;
typedef uint64_t izs_cluster_node_t;
typedef uint64_t izs_plugin_runtime_t;
typedef uint64_t izs_plugin_t;
typedef uint64_t izs_web_context_t;
typedef uint64_t izs_window_handle_t;
typedef uint64_t izs_process_handle_t;
typedef uint64_t izs_thread_handle_t;
typedef uint64_t izs_trace_handle_t;
typedef uint64_t izs_game_controller_t;
typedef uint64_t izs_migration_t;
typedef uint64_t izs_enrollment_t;
typedef struct { uint32_t size; uint32_t flags; uint32_t format; uint32_t coordinate_system; } izs_gis_dataset_config;
#ifdef __cplusplus
}
#endif
#endif
