# IZS64 Specialist API v6 additions

This release adds 120 declaration-only functions across ten specialist modules. These complement existing scheduling, fault management, distributed systems, database, network, GPU/graphics, media, power, verification and virtualization surfaces; they do not imply those services are implemented.

## Real-Time Systems (`realtime.h`)
Deadline-aware scheduling, periodic jobs, bounded-latency execution and timing telemetry.

- `izs_realtime_clock_get_monotonic_ns()`
- `izs_realtime_clock_get_realtime_ns()`
- `izs_realtime_domain_create()`
- `izs_realtime_domain_destroy()`
- `izs_realtime_task_register()`
- `izs_realtime_task_set_deadline()`
- `izs_realtime_task_set_period()`
- `izs_realtime_task_set_budget()`
- `izs_realtime_task_set_priority()`
- `izs_realtime_task_wait_release()`
- `izs_realtime_task_report_completion()`
- `izs_realtime_domain_get_timing_report()`

## Fault-Tolerant Systems (`fault_tolerance.h`)
Service redundancy, health monitoring, failover coordination and recovery checkpoints.

- `izs_fault_tolerance_group_create()`
- `izs_fault_tolerance_group_destroy()`
- `izs_fault_tolerance_member_register()`
- `izs_fault_tolerance_member_unregister()`
- `izs_fault_tolerance_health_report()`
- `izs_fault_tolerance_heartbeat_configure()`
- `izs_fault_tolerance_failover_policy_set()`
- `izs_fault_tolerance_failover_request()`
- `izs_fault_tolerance_failover_get_state()`
- `izs_fault_tolerance_checkpoint_create()`
- `izs_fault_tolerance_checkpoint_restore()`
- `izs_fault_tolerance_group_get_health()`

## Distributed Storage (`distributed_storage.h`)
Replica placement, consistency policy, quorum operations, shard metadata and repair orchestration.

- `izs_distributed_storage_cluster_open()`
- `izs_distributed_storage_cluster_close()`
- `izs_distributed_storage_volume_create()`
- `izs_distributed_storage_volume_delete()`
- `izs_distributed_storage_replica_set_policy()`
- `izs_distributed_storage_replica_get_status()`
- `izs_distributed_storage_object_put()`
- `izs_distributed_storage_object_get()`
- `izs_distributed_storage_object_delete()`
- `izs_distributed_storage_consistency_set()`
- `izs_distributed_storage_repair_start()`
- `izs_distributed_storage_repair_get_report()`

## Database Engine (`database_engine.h`)
Transactional database sessions, schema migration, query plans, snapshots and integrity checks.

- `izs_database_engine_engine_open()`
- `izs_database_engine_engine_close()`
- `izs_database_engine_session_begin()`
- `izs_database_engine_session_commit()`
- `izs_database_engine_session_rollback()`
- `izs_database_engine_schema_apply_migration()`
- `izs_database_engine_query_prepare()`
- `izs_database_engine_query_bind_value()`
- `izs_database_engine_query_execute()`
- `izs_database_engine_cursor_fetch()`
- `izs_database_engine_snapshot_create()`
- `izs_database_engine_integrity_check()`

## Networking Quality of Service (`network_qos.h`)
Traffic classification, bandwidth reservations, latency targets and flow statistics.

- `izs_network_qos_qos_policy_create()`
- `izs_network_qos_qos_policy_update()`
- `izs_network_qos_qos_policy_destroy()`
- `izs_network_qos_flow_classify()`
- `izs_network_qos_flow_attach_policy()`
- `izs_network_qos_bandwidth_reserve()`
- `izs_network_qos_bandwidth_release()`
- `izs_network_qos_latency_target_set()`
- `izs_network_qos_queue_configure()`
- `izs_network_qos_traffic_mark_set()`
- `izs_network_qos_flow_get_statistics()`
- `izs_network_qos_qos_get_capabilities()`

## GPU Compute (`gpu_compute.h`)
Device discovery, compute queues, memory objects, command submission and synchronization.

- `izs_gpu_compute_device_enumerate()`
- `izs_gpu_compute_device_open()`
- `izs_gpu_compute_device_close()`
- `izs_gpu_compute_queue_create()`
- `izs_gpu_compute_queue_destroy()`
- `izs_gpu_compute_buffer_create()`
- `izs_gpu_compute_buffer_destroy()`
- `izs_gpu_compute_buffer_map()`
- `izs_gpu_compute_buffer_unmap()`
- `izs_gpu_compute_command_submit()`
- `izs_gpu_compute_fence_wait()`
- `izs_gpu_compute_device_get_properties()`

## Media Codec Framework (`media_codec.h`)
Codec capability discovery, format negotiation, bounded decode/encode sessions and frame queues.

- `izs_media_codec_codec_enumerate()`
- `izs_media_codec_codec_open()`
- `izs_media_codec_codec_close()`
- `izs_media_codec_codec_set_input_format()`
- `izs_media_codec_codec_set_output_format()`
- `izs_media_codec_codec_submit_packet()`
- `izs_media_codec_codec_receive_frame()`
- `izs_media_codec_codec_submit_frame()`
- `izs_media_codec_codec_receive_packet()`
- `izs_media_codec_codec_drain()`
- `izs_media_codec_codec_flush()`
- `izs_media_codec_codec_get_statistics()`

## Power and Battery Health (`battery_health.h`)
Battery telemetry, charge limits, cycle history and policy-based longevity controls.

- `izs_battery_health_battery_enumerate()`
- `izs_battery_health_battery_get_telemetry()`
- `izs_battery_health_battery_get_health()`
- `izs_battery_health_battery_get_cycle_history()`
- `izs_battery_health_battery_get_temperature()`
- `izs_battery_health_charge_limit_set()`
- `izs_battery_health_charge_limit_get()`
- `izs_battery_health_charge_schedule_set()`
- `izs_battery_health_battery_calibration_status()`
- `izs_battery_health_battery_estimate_runtime()`
- `izs_battery_health_battery_event_subscribe()`
- `izs_battery_health_battery_event_unsubscribe()`

## Formal Verification (`formal_verification.h`)
Contract metadata, invariant checks, proof artifact registration and verification reports.

- `izs_formal_verification_contract_register()`
- `izs_formal_verification_contract_unregister()`
- `izs_formal_verification_invariant_add()`
- `izs_formal_verification_invariant_remove()`
- `izs_formal_verification_verification_job_create()`
- `izs_formal_verification_verification_job_cancel()`
- `izs_formal_verification_verification_job_get_state()`
- `izs_formal_verification_proof_artifact_import()`
- `izs_formal_verification_proof_artifact_verify()`
- `izs_formal_verification_proof_artifact_export()`
- `izs_formal_verification_contract_get_coverage()`
- `izs_formal_verification_verification_get_diagnostics()`

## System Containers (`containers.h`)
Isolated container lifecycle, namespaces, resource limits, image metadata and health reporting.

- `izs_containers_container_create()`
- `izs_containers_container_destroy()`
- `izs_containers_container_start()`
- `izs_containers_container_stop()`
- `izs_containers_container_pause()`
- `izs_containers_container_resume()`
- `izs_containers_container_set_resource_limits()`
- `izs_containers_container_set_namespace_policy()`
- `izs_containers_container_get_state()`
- `izs_containers_container_get_metrics()`
- `izs_containers_container_image_inspect()`
- `izs_containers_container_image_verify()`

## ABI and safety notes

- All functions are proposed IZS64 interface declarations, not linked implementations.
- Handles are opaque 64-bit values and must be validated by the owning service.
- GPU buffer mapping must be permission-checked, bounds-checked and synchronized; applications must not assume a stable physical address.
- Real-time scheduling requests are subject to platform policy and resource admission; callers cannot assume hard real-time guarantees unless the platform explicitly grants them.
- Distributed storage and fault-tolerance operations require authenticated peers, explicit consistency/failure semantics and bounded retries.
- Container APIs must enforce namespace isolation, least privilege, resource quotas and verified image provenance.
- Media codec APIs must validate untrusted bitstreams and enforce output-size and processing limits.
- Battery telemetry and charge policy APIs must respect device firmware safety limits; applications cannot override hardware protections.
- Formal verification APIs report proof-tool results and do not by themselves establish correctness of unmodeled behavior.
