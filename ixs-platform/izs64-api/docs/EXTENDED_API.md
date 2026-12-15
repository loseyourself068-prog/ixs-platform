# IZS64 Extended API Reference (proposed)

## Groups and counts
| Group | Functions |
|---|---:|
| Bluetooth and USB | 10 |
| Database | 10 |
| Cryptography | 8 |
| Notifications | 6 |
| HTTP, WebSocket and transfers | 10 |
| Application integration | 8 |
| Fonts and text layout | 7 |
| System information and preferences | 7 |
| **Total** | **66** |

## Service boundaries
These interfaces describe stable application-facing contracts. Bluetooth, USB enumeration, databases, notification delivery, HTTP/WebSocket, file transfers, font loading, shaping and theme preferences are normally serviced by user-space components. The kernel should enforce access control and provide the necessary device, memory, process and IPC primitives, rather than exposing every high-level operation as a syscall.

## Important contract gaps before implementation
- Define the exact AES authenticated-encryption mode, nonce size, tag placement and failure behavior. Do not expose unauthenticated encryption as a general secure-storage primitive.
- Define key import/export policy, key lifetime, zeroization, algorithm identifiers and hardware-backed key behavior.
- Define database statement grammar, parameter binding, cursor lifetime and transaction isolation.
- Define HTTP redirect, TLS validation, certificate policy, cancellation and response-body lifetime.
- Define notification permission states and action callback delivery.
- Define font/text buffer lifetime, shaping flags, script/language handling and rendering surface format.
- Define versioned structure conventions (`struct_size`), UTF-8 rules, output-buffer sizing and stable error codes.

## Status
Declarations only. No runtime implementation or conformance claim is made by adding these headers.
