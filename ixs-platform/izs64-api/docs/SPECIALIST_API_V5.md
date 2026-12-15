# IZS64 Specialist API v5

Added 240 declaration-only APIs across 20 specialist modules.

## Modules
- `biometric.h`: Biometric Framework (12 declarations)
- `certificates.h`: Identity and Certificate Services (12 declarations)
- `hardware_security.h`: Hardware Security Services (12 declarations)
- `filesystem_security.h`: Filesystem Security (12 declarations)
- `network_security.h`: Network Security (12 declarations)
- `licensing.h`: Digital Rights and Licensing (12 declarations)
- `content_protection.h`: Content Protection (12 declarations)
- `speech.h`: Speech Framework (12 declarations)
- `accessibility_advanced.h`: Advanced Accessibility (12 declarations)
- `language.h`: Translation and Language Services (12 declarations)
- `location.h`: Location Framework (12 declarations)
- `bluetooth_le.h`: Bluetooth LE Advanced (12 declarations)
- `usb4.h`: USB-C and High-Speed Interconnect (12 declarations)
- `power_optimization.h`: Power Optimization (12 declarations)
- `app_compatibility.h`: Application Compatibility (12 declarations)
- `migration_services.h`: Application and Data Migration (12 declarations)
- `debugging.h`: Developer Debugging and Profiling (12 declarations)
- `testing.h`: Testing and Fuzzing Framework (12 declarations)
- `international_text.h`: International Text and Typography (12 declarations)
- `distributed_security.h`: Distributed Identity and Security (12 declarations)

## ABI and safety rules

- All handles are opaque 64-bit identifiers; callers must not interpret their numeric values.
- APIs are declarations only. They do not imply that a service or hardware capability is implemented.
- Biometric, location, speech capture, licensing, content protection, and distributed identity operations require explicit user consent, least-privilege permissions, revocation, and auditable access.
- Hardware security APIs must delegate to platform trust providers; software must never claim hardware-backed protection when unavailable.
- Network security APIs must use vetted TLS and cryptographic implementations. Do not expose custom cipher negotiation as a general application API.
- Debugging memory access must be restricted to authorized processes and explicit debug permissions.
- Fuzzing and test execution should run in isolated, resource-limited environments.
- Version all extensible structures with `size` and `version` fields before ABI freeze; define error codes, ownership, cancellation, timeouts, and thread-safety.
- No API grants an application permission by itself. The permission broker and policy service remain authoritative.

## Status

These headers provide API contracts only. Native implementations, service daemons, kernel mediation, hardware backends, and conformance tests remain separate work.
