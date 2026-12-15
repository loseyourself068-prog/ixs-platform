# IZS64 Platform Infrastructure API v4

Added 120 declaration-only functions in 15 modules.

## Modules
- `boot_firmware.h`: Boot and Firmware Management (8 declarations)
- `secure_boot.h`: Secure Boot and Attestation (8 declarations)
- `advanced_security.h`: Advanced Security and Isolation (8 declarations)
- `graphics_core.h`: Graphics Core and GPU Resource Management (8 declarations)
- `network_advanced.h`: Advanced Networking (8 declarations)
- `storage_advanced.h`: Advanced Storage Management (8 declarations)
- `driver_framework.h`: Driver Framework (8 declarations)
- `os_update.h`: Operating System Update (8 declarations)
- `app_lifecycle.h`: Application Lifecycle (8 declarations)
- `user_sessions.h`: User and Session Management (8 declarations)
- `resource_governance.h`: Resource Governance (8 declarations)
- `async_runtime.h`: Asynchronous Runtime (8 declarations)
- `abi_management.h`: ABI and Compatibility Management (8 declarations)
- `fault_management.h`: Error and Fault Management (8 declarations)
- `observability.h`: System Observability and Performance (8 declarations)

## ABI and security notes

- These declarations are API contracts only; they do not imply an implemented kernel or service.
- Firmware update, boot selection, secure boot policy, key-store access, firewall, driver loading, OS updates, application installation and session management require privileged services, authorization checks, signed metadata, rollback protection and audit trails.
- GPU, networking, storage pools, tracing and profiling should normally be exposed through brokered user-space services; kernel entry points should remain minimal.
- Async operations require documented cancellation races, completion ownership, timeout behavior and queue shutdown semantics.
- All structures referenced by pointer (for example `izs_boot_info`, `izs_gpu_info`, `izs_async_operation`) are forward contract types and must receive versioned definitions before ABI freeze.
- Do not expose raw kernel pointers as ABI handles. Handles must be opaque, scoped, revocable and validated on every use.
- These headers depend on the existing `advanced_types.h` and common IZS64 base types.
