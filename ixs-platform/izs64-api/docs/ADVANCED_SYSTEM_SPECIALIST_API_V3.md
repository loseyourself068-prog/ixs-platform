# IZS64 Advanced System and Specialist API v3

This extension adds 25 modules and 200 declaration-only functions (8 per module). It extends the existing v2 package; it does not claim that these functions are implemented.

## Modules
### `process.h` - Process and lifecycle management

- `izs_process_create(const izs_process_create_info* info, izs_process_handle_t* out_process)`
- `izs_process_exit(izs_process_handle_t process, int32_t exit_code)`
- `izs_process_wait(izs_process_handle_t process, uint64_t timeout_ns, int32_t* out_exit_code)`
- `izs_process_terminate(izs_process_handle_t process, uint32_t reason)`
- `izs_process_suspend(izs_process_handle_t process)`
- `izs_process_resume(izs_process_handle_t process)`
- `izs_process_get_state(izs_process_handle_t process, uint32_t* out_state)`
- `izs_process_enumerate(izs_data_buffer* out_processes)`

### `threading.h` - Thread and synchronization management

- `izs_threading_create(izs_process_handle_t process, const izs_thread_create_info* info, izs_thread_handle_t* out_thread)`
- `izs_threading_exit(int32_t exit_code)`
- `izs_threading_join(izs_thread_handle_t thread, uint64_t timeout_ns, int32_t* out_exit_code)`
- `izs_threading_set_priority(izs_thread_handle_t thread, int32_t priority)`
- `izs_threading_get_priority(izs_thread_handle_t thread, int32_t* out_priority)`
- `izs_threading_yield(void)`
- `izs_threading_sleep(uint64_t duration_ns)`
- `izs_threading_get_current(izs_thread_handle_t* out_thread)`

### `ipc.h` - Inter-process communication

- `izs_ipc_channel_create(uint32_t flags, izs_ipc_channel_t* out_channel)`
- `izs_ipc_channel_connect(const char* endpoint, uint32_t flags, izs_ipc_channel_t* out_channel)`
- `izs_ipc_channel_send(izs_ipc_channel_t channel, const void* data, uint64_t size, uint64_t timeout_ns)`
- `izs_ipc_channel_receive(izs_ipc_channel_t channel, izs_data_buffer* out_message, uint64_t timeout_ns)`
- `izs_ipc_channel_close(izs_ipc_channel_t channel)`
- `izs_ipc_shared_memory_create(uint64_t size, uint32_t permissions, izs_shared_memory_t* out_memory)`
- `izs_ipc_shared_memory_map(izs_shared_memory_t memory, uint32_t access, void** out_address)`
- `izs_ipc_shared_memory_unmap(izs_shared_memory_t memory, void* address)`

### `memory.h` - Advanced memory and mapping

- `izs_memory_map(uint64_t size, uint32_t protection, uint32_t flags, void** out_address)`
- `izs_memory_unmap(void* address, uint64_t size)`
- `izs_memory_protect(void* address, uint64_t size, uint32_t protection)`
- `izs_memory_query(const void* address, izs_data_buffer* out_region_info)`
- `izs_memory_lock(void* address, uint64_t size)`
- `izs_memory_unlock(void* address, uint64_t size)`
- `izs_memory_get_page_size(uint64_t* out_page_size)`
- `izs_memory_get_usage(izs_process_handle_t process, izs_data_buffer* out_usage)`

### `filesystem.h` - Advanced filesystem operations

- `izs_filesystem_watch_create(const char* path, uint32_t events, izs_fs_watch_t* out_watch)`
- `izs_filesystem_watch_next(izs_fs_watch_t watch, uint64_t timeout_ns, izs_data_buffer* out_event)`
- `izs_filesystem_watch_close(izs_fs_watch_t watch)`
- `izs_filesystem_snapshot_create(const char* volume, const char* name, izs_fs_snapshot_t* out_snapshot)`
- `izs_filesystem_snapshot_restore(izs_fs_snapshot_t snapshot, uint32_t flags)`
- `izs_filesystem_snapshot_delete(izs_fs_snapshot_t snapshot)`
- `izs_filesystem_get_volume_info(const char* volume, izs_data_buffer* out_info)`
- `izs_filesystem_sync(const char* path, uint32_t flags)`

### `identity.h` - User, group and identity management

- `izs_identity_user_get_current(izs_data_buffer* out_user)`
- `izs_identity_user_lookup(const char* name, izs_data_buffer* out_user)`
- `izs_identity_group_lookup(const char* name, izs_data_buffer* out_group)`
- `izs_identity_user_list_groups(uint64_t user_id, izs_data_buffer* out_groups)`
- `izs_identity_permission_check(uint64_t subject_id, const char* resource, uint64_t rights, uint32_t* out_allowed)`
- `izs_identity_role_assign(uint64_t subject_id, uint64_t role_id)`
- `izs_identity_role_revoke(uint64_t subject_id, uint64_t role_id)`
- `izs_identity_session_get_info(uint64_t session_id, izs_data_buffer* out_info)`

### `diagnostics.h` - System diagnostics, tracing and crash reporting

- `izs_diagnostics_log_write(uint32_t level, const char* component, const void* message, uint64_t size)`
- `izs_diagnostics_log_query(const izs_log_query* query, izs_data_buffer* out_records)`
- `izs_diagnostics_trace_start(const izs_trace_config* config, izs_trace_handle_t* out_trace)`
- `izs_diagnostics_trace_stop(izs_trace_handle_t trace, izs_data_buffer* out_trace_data)`
- `izs_diagnostics_crash_report_get(uint64_t report_id, izs_data_buffer* out_report)`
- `izs_diagnostics_crash_report_list(uint64_t since_timestamp, izs_data_buffer* out_reports)`
- `izs_diagnostics_health_get(izs_data_buffer* out_health)`
- `izs_diagnostics_event_subscribe(uint64_t event_mask, izs_event_subscription_t* out_subscription)`

### `kernel_diag.h` - Kernel diagnostics and module inspection

- `izs_kernel_diag_get_version(izs_data_buffer* out_version)`
- `izs_kernel_diag_get_runtime_stats(izs_data_buffer* out_stats)`
- `izs_kernel_diag_list_modules(izs_data_buffer* out_modules)`
- `izs_kernel_diag_module_get_info(uint64_t module_id, izs_data_buffer* out_info)`
- `izs_kernel_diag_get_boot_log(izs_data_buffer* out_log)`
- `izs_kernel_diag_get_fault_counters(izs_data_buffer* out_counters)`
- `izs_kernel_diag_request_debug_snapshot(uint32_t flags, izs_data_buffer* out_snapshot)`
- `izs_kernel_diag_subscribe_events(uint64_t event_mask, izs_event_subscription_t* out_subscription)`

### `audio.h` - Audio device and signal processing

- `izs_audio_device_enumerate(izs_data_buffer* out_devices)`
- `izs_audio_stream_open(const izs_audio_stream_config* config, izs_audio_stream_t* out_stream)`
- `izs_audio_stream_start(izs_audio_stream_t stream)`
- `izs_audio_stream_stop(izs_audio_stream_t stream)`
- `izs_audio_stream_write(izs_audio_stream_t stream, const void* samples, uint64_t bytes, uint64_t timeout_ns)`
- `izs_audio_stream_read(izs_audio_stream_t stream, izs_data_buffer* out_samples, uint64_t timeout_ns)`
- `izs_audio_route_set(izs_audio_stream_t stream, uint64_t device_id)`
- `izs_audio_spatial_configure(izs_audio_stream_t stream, const izs_audio_spatial_config* config)`

### `camera.h` - Camera capture and image pipeline

- `izs_camera_enumerate(izs_data_buffer* out_cameras)`
- `izs_camera_open(uint64_t camera_id, uint32_t access_flags, izs_camera_t* out_camera)`
- `izs_camera_get_capabilities(izs_camera_t camera, izs_data_buffer* out_caps)`
- `izs_camera_set_controls(izs_camera_t camera, const izs_camera_controls* controls)`
- `izs_camera_capture_start(izs_camera_t camera, const izs_camera_capture_config* config)`
- `izs_camera_capture_next(izs_camera_t camera, uint64_t timeout_ns, izs_data_buffer* out_frame)`
- `izs_camera_capture_stop(izs_camera_t camera)`
- `izs_camera_close(izs_camera_t camera)`

### `game.h` - Game input, frame pacing and haptics

- `izs_game_controller_enumerate(izs_data_buffer* out_controllers)`
- `izs_game_controller_open(uint64_t controller_id, izs_game_controller_t* out_controller)`
- `izs_game_controller_read(izs_game_controller_t controller, izs_data_buffer* out_state)`
- `izs_game_input_map_create(const izs_game_input_map* map, izs_game_input_map_t* out_map)`
- `izs_game_input_map_apply(izs_game_controller_t controller, izs_game_input_map_t map)`
- `izs_game_frame_pacing_configure(uint64_t target_period_ns, uint32_t flags)`
- `izs_game_haptic_play(izs_game_controller_t controller, const izs_haptic_effect* effect)`
- `izs_game_controller_close(izs_game_controller_t controller)`

### `compositor.h` - Window compositor and workspace management

- `izs_compositor_workspace_create(const char* name, izs_workspace_t* out_workspace)`
- `izs_compositor_workspace_switch(izs_workspace_t workspace)`
- `izs_compositor_window_set_z_order(izs_window_handle_t window, int32_t order)`
- `izs_compositor_window_set_opacity(izs_window_handle_t window, float opacity)`
- `izs_compositor_window_set_transform(izs_window_handle_t window, const izs_transform2d* transform)`
- `izs_compositor_surface_create(const izs_surface_config* config, izs_surface_t* out_surface)`
- `izs_compositor_surface_present(izs_surface_t surface, uint64_t frame_id)`
- `izs_compositor_compositor_get_caps(izs_data_buffer* out_caps)`

### `cloud.h` - Cloud synchronization and remote storage

- `izs_cloud_account_list(izs_data_buffer* out_accounts)`
- `izs_cloud_sync_create(uint64_t account_id, const char* local_path, const char* remote_path, izs_cloud_sync_t* out_sync)`
- `izs_cloud_sync_start(izs_cloud_sync_t sync)`
- `izs_cloud_sync_pause(izs_cloud_sync_t sync)`
- `izs_cloud_sync_get_status(izs_cloud_sync_t sync, izs_data_buffer* out_status)`
- `izs_cloud_object_upload(uint64_t account_id, const char* remote_key, const void* data, uint64_t size)`
- `izs_cloud_object_download(uint64_t account_id, const char* remote_key, izs_data_buffer* out_data)`
- `izs_cloud_sync_destroy(izs_cloud_sync_t sync)`

### `enterprise.h` - Enterprise policy and managed-device controls

- `izs_enterprise_policy_get(const char* policy_key, izs_data_buffer* out_value)`
- `izs_enterprise_policy_set_local(const char* policy_key, const void* value, uint64_t size)`
- `izs_enterprise_device_get_compliance(izs_data_buffer* out_report)`
- `izs_enterprise_device_enroll(const izs_device_enrollment_info* info, izs_enrollment_t* out_enrollment)`
- `izs_enterprise_device_unenroll(izs_enrollment_t enrollment, uint32_t flags)`
- `izs_enterprise_audit_query(const izs_audit_query* query, izs_data_buffer* out_records)`
- `izs_enterprise_app_restriction_set(uint64_t app_id, const izs_app_restriction* restriction)`
- `izs_enterprise_managed_config_get(uint64_t app_id, izs_data_buffer* out_config)`

### `migration.h` - Backup migration and settings transfer

- `izs_migration_plan_create(const izs_migration_plan* plan, izs_migration_t* out_migration)`
- `izs_migration_scan_source(izs_migration_t migration, izs_data_buffer* out_inventory)`
- `izs_migration_estimate(izs_migration_t migration, uint64_t* out_bytes)`
- `izs_migration_export_start(izs_migration_t migration, const char* destination)`
- `izs_migration_export_status(izs_migration_t migration, izs_data_buffer* out_status)`
- `izs_migration_import_validate(const char* package_path, izs_data_buffer* out_validation)`
- `izs_migration_import_start(const char* package_path, uint32_t flags, izs_migration_t* out_migration)`
- `izs_migration_cancel(izs_migration_t migration)`

### `scientific.h` - Scientific and high-performance computing

- `izs_scientific_compute_context_create(uint32_t backend, uint32_t flags, izs_compute_context_t* out_context)`
- `izs_scientific_compute_context_destroy(izs_compute_context_t context)`
- `izs_scientific_buffer_create(izs_compute_context_t context, uint64_t size, uint32_t flags, izs_compute_buffer_t* out_buffer)`
- `izs_scientific_buffer_map(izs_compute_buffer_t buffer, uint32_t access, void** out_pointer)`
- `izs_scientific_buffer_unmap(izs_compute_buffer_t buffer, void* pointer)`
- `izs_scientific_kernel_load(izs_compute_context_t context, const void* code, uint64_t size, izs_compute_kernel_t* out_kernel)`
- `izs_scientific_kernel_dispatch(izs_compute_kernel_t kernel, uint32_t x, uint32_t y, uint32_t z)`
- `izs_scientific_queue_wait(izs_compute_context_t context, uint64_t timeout_ns)`

### `gis.h` - Geospatial and GIS services

- `izs_gis_dataset_open(const char* uri, uint32_t flags, izs_gis_dataset_t* out_dataset)`
- `izs_gis_dataset_get_metadata(izs_gis_dataset_t dataset, izs_data_buffer* out_metadata)`
- `izs_gis_layer_list(izs_gis_dataset_t dataset, izs_data_buffer* out_layers)`
- `izs_gis_feature_query(izs_gis_dataset_t dataset, const izs_gis_query* query, izs_data_buffer* out_features)`
- `izs_gis_coordinate_transform(uint32_t source_crs, uint32_t target_crs, const double* input_xy, uint64_t count, double* output_xy)`
- `izs_gis_raster_read(izs_gis_dataset_t dataset, const izs_gis_raster_window* window, izs_data_buffer* out_pixels)`
- `izs_gis_dataset_create(const izs_gis_dataset_config* config, izs_gis_dataset_t* out_dataset)`
- `izs_gis_dataset_close(izs_gis_dataset_t dataset)`

### `robotics.h` - Robotics device and motion interfaces

- `izs_robotics_device_discover(izs_data_buffer* out_devices)`
- `izs_robotics_device_connect(uint64_t device_id, uint32_t permissions, izs_robot_device_t* out_device)`
- `izs_robotics_sensor_read(izs_robot_device_t device, uint32_t sensor_id, izs_data_buffer* out_sample)`
- `izs_robotics_actuator_command(izs_robot_device_t device, uint32_t actuator_id, const void* command, uint64_t size)`
- `izs_robotics_trajectory_submit(izs_robot_device_t device, const izs_robot_trajectory* trajectory, uint64_t* out_job)`
- `izs_robotics_job_get_status(uint64_t job_id, izs_data_buffer* out_status)`
- `izs_robotics_emergency_stop(izs_robot_device_t device, uint32_t stop_scope)`
- `izs_robotics_device_disconnect(izs_robot_device_t device)`

### `cad.h` - CAD CAE geometry and simulation

- `izs_cad_document_create(uint32_t units, izs_cad_document_t* out_document)`
- `izs_cad_document_open(const char* path, uint32_t flags, izs_cad_document_t* out_document)`
- `izs_cad_entity_create(izs_cad_document_t document, uint32_t entity_type, izs_cad_entity_t* out_entity)`
- `izs_cad_entity_get_geometry(izs_cad_entity_t entity, izs_data_buffer* out_geometry)`
- `izs_cad_constraint_add(izs_cad_document_t document, const izs_cad_constraint* constraint)`
- `izs_cad_mesh_generate(izs_cad_document_t document, const izs_cad_mesh_config* config, izs_cad_mesh_t* out_mesh)`
- `izs_cad_simulation_run(izs_cad_document_t document, const izs_cad_simulation_config* config, izs_cad_job_t* out_job)`
- `izs_cad_document_save(izs_cad_document_t document, const char* path, uint32_t flags)`

### `color.h` - Professional color management

- `izs_color_profile_enumerate(izs_data_buffer* out_profiles)`
- `izs_color_profile_open(const char* path, izs_color_profile_t* out_profile)`
- `izs_color_transform_create(izs_color_profile_t source, izs_color_profile_t destination, uint32_t intent, izs_color_transform_t* out_transform)`
- `izs_color_transform_apply(izs_color_transform_t transform, const void* input, void* output, uint64_t pixel_count, uint32_t format)`
- `izs_color_display_get_profile(uint64_t display_id, izs_color_profile_t* out_profile)`
- `izs_color_proof_configure(izs_color_transform_t transform, const izs_color_proof_config* config)`
- `izs_color_profile_validate(izs_color_profile_t profile, izs_data_buffer* out_report)`
- `izs_color_transform_destroy(izs_color_transform_t transform)`

### `broadcast.h` - Broadcasting and live media transport

- `izs_broadcast_session_create(const izs_broadcast_config* config, izs_broadcast_session_t* out_session)`
- `izs_broadcast_input_add(izs_broadcast_session_t session, const izs_broadcast_input* input)`
- `izs_broadcast_output_add(izs_broadcast_session_t session, const izs_broadcast_output* output)`
- `izs_broadcast_scene_set_active(izs_broadcast_session_t session, uint64_t scene_id)`
- `izs_broadcast_stream_start(izs_broadcast_session_t session)`
- `izs_broadcast_stream_stop(izs_broadcast_session_t session)`
- `izs_broadcast_session_get_stats(izs_broadcast_session_t session, izs_data_buffer* out_stats)`
- `izs_broadcast_session_destroy(izs_broadcast_session_t session)`

### `sci_imaging.h` - Scientific imaging and measurement

- `izs_sci_imaging_image_open(const char* path, uint32_t flags, izs_sci_image_t* out_image)`
- `izs_sci_imaging_image_get_metadata(izs_sci_image_t image, izs_data_buffer* out_metadata)`
- `izs_sci_imaging_calibration_apply(izs_sci_image_t image, const izs_sci_calibration* calibration)`
- `izs_sci_imaging_denoise(izs_sci_image_t image, const izs_sci_denoise_config* config)`
- `izs_sci_imaging_segment(izs_sci_image_t image, const izs_sci_segment_config* config, izs_data_buffer* out_regions)`
- `izs_sci_imaging_measure(izs_sci_image_t image, const izs_sci_measurement* request, izs_data_buffer* out_result)`
- `izs_sci_imaging_export(izs_sci_image_t image, const char* path, uint32_t format)`
- `izs_sci_imaging_image_close(izs_sci_image_t image)`

### `distributed.h` - Distributed computing and cluster coordination

- `izs_distributed_cluster_discover(const izs_cluster_query* query, izs_data_buffer* out_nodes)`
- `izs_distributed_cluster_connect(const char* endpoint, izs_cluster_node_t* out_node)`
- `izs_distributed_job_submit(izs_cluster_node_t node, const izs_distributed_job* job, uint64_t* out_job_id)`
- `izs_distributed_job_cancel(izs_cluster_node_t node, uint64_t job_id)`
- `izs_distributed_job_status(izs_cluster_node_t node, uint64_t job_id, izs_data_buffer* out_status)`
- `izs_distributed_object_put(izs_cluster_node_t node, const char* key, const void* data, uint64_t size)`
- `izs_distributed_object_get(izs_cluster_node_t node, const char* key, izs_data_buffer* out_data)`
- `izs_distributed_cluster_disconnect(izs_cluster_node_t node)`

### `plugin_runtime.h` - Sandboxed plugin runtime and lifecycle

- `izs_plugin_runtime_runtime_create(const izs_plugin_runtime_config* config, izs_plugin_runtime_t* out_runtime)`
- `izs_plugin_runtime_plugin_inspect(const char* package_path, izs_data_buffer* out_manifest)`
- `izs_plugin_runtime_plugin_load(izs_plugin_runtime_t runtime, const char* package_path, izs_plugin_t* out_plugin)`
- `izs_plugin_runtime_plugin_start(izs_plugin_t plugin)`
- `izs_plugin_runtime_plugin_stop(izs_plugin_t plugin)`
- `izs_plugin_runtime_plugin_call(izs_plugin_t plugin, uint32_t method, const void* input, uint64_t input_size, izs_data_buffer* out_result)`
- `izs_plugin_runtime_plugin_unload(izs_plugin_t plugin)`
- `izs_plugin_runtime_runtime_destroy(izs_plugin_runtime_t runtime)`

### `web_runtime.h` - Web application runtime and browser integration

- `izs_web_runtime_context_create(const izs_web_context_config* config, izs_web_context_t* out_context)`
- `izs_web_runtime_navigate(izs_web_context_t context, const char* uri)`
- `izs_web_runtime_evaluate_script(izs_web_context_t context, const char* script, uint32_t flags, izs_data_buffer* out_result)`
- `izs_web_runtime_resource_policy_set(izs_web_context_t context, const izs_web_resource_policy* policy)`
- `izs_web_runtime_message_post(izs_web_context_t context, const char* channel, const void* data, uint64_t size)`
- `izs_web_runtime_storage_get(izs_web_context_t context, const char* key, izs_data_buffer* out_value)`
- `izs_web_runtime_storage_set(izs_web_context_t context, const char* key, const void* value, uint64_t size)`
- `izs_web_runtime_context_destroy(izs_web_context_t context)`

## ABI and safety requirements

- All public structs begin with `size` and `flags` where applicable; freeze exact field widths, alignment, endianness and version negotiation before ABI release.
- Handle ownership, lifetime, close semantics, thread safety, cancellation, timeout behavior and async completion must be specified per module.
- Process termination, memory mapping, identity, enterprise policy, robotics actuators, camera/microphone capture and cloud access require explicit capability checks and auditable permissions.
- Plugin and web runtimes must be sandboxed, resource-limited, origin-restricted and deny capabilities by default.
- Distributed and cloud APIs must authenticate peers, encrypt transport, validate remote data and support replay protection.
- Kernel diagnostics must expose only authorized, redacted information; privileged debugging must require explicit elevated capability.
- Scientific/CAD/GIS data APIs must define coordinate systems, units, numeric precision, overflow behavior and format validation.
- These declarations are API contracts only. Implementations, service processes, drivers, codecs and kernel integration remain separate work.

## Build integration

All module headers are mirrored in `sdk/include/izs64/` and included by the `izs64.h` umbrella header.