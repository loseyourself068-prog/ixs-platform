# IZS64 API extensions

This package contains proposed public API declarations for IXS.

## Headers
- `include/izs64/data.h`: 21 requested Data Analytics functions plus `izs_data_buffer_release` (22 declarations).
- `include/izs64/extended.h`: 66 additional declarations across Bluetooth/USB, database, cryptography, notifications, HTTP/WebSocket/transfers, application integration, fonts/text, and system information.
- `include/izs64/office.h`: 392 office-suite declarations across word processing, spreadsheets, presentations, PDF, drawing, review, accessibility, printing, automation and security.
- `include/izs64/cv.h`: 90 secure Clipboard & Sharing declarations.
- `include/izs64/publisher.h`: 70 desktop-publishing declarations.
- `include/izs64/access.h`: 95 relational database and Access-style application declarations.

## API inventory
The original catalog contained 230 proposed functions. Data Analytics adds 21 requested functions (plus one buffer-release helper), and this extension adds 66 functions. The new CV/Publisher/Access headers add 255 declarations. The SDK headers currently expose 734 function declarations: 21 Data Analytics functions, 66 Extended functions, and 392 Office Suite functions. Including the shared `izs_data_buffer_release` helper, there are 480 declarations. The older 230-function base catalog is historical planning material and is not included in this current header count.

## ABI and implementation status
These are interface declarations, not implementations. They do not imply that the kernel or host toolkit currently provides these capabilities. Graphics, networking, databases, notifications, Bluetooth, USB, and text services should generally be implemented as user-space services behind stable IZS64 interfaces; only operations that require privileged kernel mediation should become syscalls.

Before ABI freeze, specify structure versioning, enum values, error codes, handle ownership, buffer ownership, thread-safety, cancellation, permissions, timeouts, and asynchronous completion semantics. Cryptographic operations must use vetted implementations and authenticated encryption modes; the AES declarations intentionally leave the concrete mode and nonce/tag contract to the ABI specification and must not be implemented until that contract is fixed.

The developer SDK mirrors the public headers under `sdk/include/izs64/`. The Office header is included by the `izs64.h` umbrella header. C/C++ header compatibility tests must include the new office header before this extension is considered ABI-frozen.

See `docs/OFFICE_API.md` and `docs/CV_PUBLISHER_ACCESS_API.md` for scope, security requirements and implementation constraints.

## License
SPDX: GPL-2.0-or-later.


## Adobe Creative Suite API v1 (draft)
- Added 352 declaration-only functions in 15 domain headers plus `adobe.h`: image, vector, video, audio, motion graphics, layout, PDF, 3D, creative AI, assets/fonts/stock, collaboration/review, web authoring, learning, technical communication and plugins.
- The full Adobe API family is included from `izs64.h`.
- Combined declaration count: 1086 functions (734 carried forward + 352 new). This is an interface count, not implementation status.
- See `docs/ADOBE_CREATIVE_SUITE_API_V1.md`.


## Platform infrastructure API v4
- Added 120 declaration-only functions across 15 infrastructure modules: boot/firmware, secure boot/attestation, advanced security, graphics core, advanced networking, storage, driver framework, OS update, application lifecycle, user sessions, resource governance, async runtime, ABI management, fault management, and observability.
- See `docs/PLATFORM_INFRASTRUCTURE_API_V4.md`.


## Specialist API v5
- Added 240 declaration-only functions across 20 specialist modules.
- See `docs/SPECIALIST_API_V5.md` and `docs/API_MODULE_INDEX_V5.md`.


## Specialist API v6
Ten additional headers provide 120 declaration-only functions. See `docs/SPECIALIST_API_V6.md` for the module inventory and ABI cautions.


## IZS64 API Expansion v7
- Added 1,054 declaration-only APIs: 80 domain modules with 13 generic request/response operations each, plus 14 catalog and ABI-discovery operations.
- Audited baseline: 1,946 unique function declarations; resulting total: 3,000 unique declarations.
- Public headers are mirrored into the SDK and included by the umbrella header. See `docs/API_EXPANSION_V7.md` and `docs/API_MODULE_INDEX_V7.md`.
- These declarations use versioned `izs_data_buffer` payloads; per-operation schemas and ABI rules remain draft work. No implementations are implied.


## CryptoCore API v1 and Platform Sync API v1
- Added `crypto.h` with provider-neutral digest, AEAD, signature, key exchange, KEM, MAC, password hashing, KDF, CSPRNG, certificate and secure-key contracts.
- Added `platform_sync.h` for device/form-factor detection, capability discovery, adaptive UI profiles, platform change events and developer target restrictions.
- Extended Data Analytics with dataset/view lifecycle, validation, asynchronous filtering and job status declarations.
- New declarations are mirrored under `sdk/include/izs64/` and included by the umbrella header. These remain declarations only.
- See `docs/CRYPTOCORE_API_V1.md` and `docs/PLATFORM_SYNC_API_V1.md`.
