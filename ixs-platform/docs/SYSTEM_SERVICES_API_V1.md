# IZS64 System Services API Extensions v1

This extension adds 15 system-service domains, with 12 declarations per domain (180 declarations total).

| Header | Scope | Declarations |
|---|---|---:|
| `power.h` | Power management, battery and energy policy | 12 |
| `sensors.h` | Sensor discovery, subscriptions and privacy-aware readings | 12 |
| `display.h` | Display topology, modes, color and HDR management | 12 |
| `input.h` | Touch, pen, gesture, keyboard, pointer and controller input | 12 |
| `printing.h` | Printing, print queues, scanners and document acquisition | 12 |
| `virtualization.h` | Virtual machines, isolated containers and virtual devices | 12 |
| `remote.h` | Remote sessions, secure display streaming and input forwarding | 12 |
| `accessibility.h` | Assistive technologies, semantic UI and accessible interaction | 12 |
| `localization.h` | Locale, language, calendars, collation and regional formats | 12 |
| `notifications.h` | System notifications, channels, actions and delivery policy | 12 |
| `package.h` | Package installation, updates, signatures and dependency resolution | 12 |
| `recovery.h` | Snapshots, backup, restore and system recovery operations | 12 |
| `scheduler.h` | Task scheduling, background jobs and execution constraints | 12 |
| `thermal.h` | Thermal zones, cooling policy and hardware diagnostics | 12 |
| `discovery.h` | Local device discovery, pairing and connection lifecycle | 12 |

## Safety and implementation boundaries

- These are API contracts, not implemented services. A declaration does not mean the feature is available yet.
- Device discovery, sensors, input capture, remote sessions, notifications, background tasks and package installation require explicit permissions and revocable grants.
- Package installation must verify signatures, enforce publisher/trust policy, validate paths, and support transactional rollback.
- Backup and recovery must authenticate manifests, verify integrity before restore, and clearly separate user data from system partitions.
- Virtual machines and remote sessions must be isolated, resource-limited, auditable, and disabled unless explicitly enabled by policy.
- Thermal and power APIs expose diagnostics and policy requests; they must not let untrusted applications override hardware safety limits.
- API calls that may block or perform I/O need asynchronous variants or cancellation semantics in the final ABI.
- Before ABI freeze, define status codes, handle ownership, buffer lifetimes, thread safety, permissions, timeouts, versioning, and async completion.

## Status

All 180 declarations are proposed interfaces. No claim is made that the kernel, services, or hardware backends implement them.
