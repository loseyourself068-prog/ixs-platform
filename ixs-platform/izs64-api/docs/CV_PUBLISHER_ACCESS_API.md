# IZS64 CV, Publisher and Access API additions

SPDX-License-Identifier: GPL-2.0-or-later.

This package adds three public C ABI declaration headers. **These are declarations and design contracts, not implementations.**

## API inventory

- `include/izs64/cv.h`: 90 functions for secure clipboard and sharing.
- `include/izs64/publisher.h`: 70 functions for desktop publishing.
- `include/izs64/access.h`: 95 functions for relational databases and Access-style forms/reports.
- Total new functions: **255**.

## CV security model

CV handles text, images, video, files and structured widget payloads. Treat every payload as untrusted input. The implementation must enforce: (1) per-app least-privilege grants; (2) foreground-only reads by default; (3) explicit user consent for cross-app sharing and sensitive content; (4) expiring, revocable, purpose-bound grants; (5) size quotas and content-type validation; (6) malware scanning and safe decoding in isolated workers; (7) metadata stripping for image exports when requested; (8) authenticated encryption at rest and in transit using vetted cryptographic libraries; (9) integrity checks; (10) append-only, privacy-minimized audit events; (11) secure deletion where the storage medium supports it; and (12) no silent background clipboard polling.

Clipboard history must be opt-in, bounded, and automatically expire. Passwords, authentication tokens, payment data and other secret-classified content should be excluded from history and previews by default. Widgets must be declarative data, schema-validated, capability-limited, and must never be treated as executable code merely because they are copied. A share token must be unguessable, scoped to one item and recipient/purpose, short-lived, revocable, and rate-limited. Never expose raw storage paths or unrestricted filesystem handles to receiving apps.

Do not invent a custom encryption protocol. The ABI intentionally expresses permissions and secure-channel concepts; cryptographic algorithms, key lifecycle, nonce rules and wire format must be fixed in a reviewed security specification before implementation.

## Publisher scope

Publisher APIs cover multi-page projects, page geometry, spreads, master pages, layout grids, text frames and linking, typography, image/vector assets, color profiles, layers, preflight, PDF/PDF-X export, bleed, crop marks, overprint preview and print-production settings. Full CMYK/PDF-X fidelity requires a conforming color-management and PDF backend.

## Access scope

Access APIs cover database lifecycle, schema/table/column/row operations, prepared SQL statements, bound parameters, cursors, query designer, transactions/savepoints, indexes, relations, migrations, forms, validation, reports, roles, backup and diagnostics. SQL execution must use prepared statements for untrusted values; never build SQL by concatenating user input. Enforce database file permissions, query time/memory limits, transaction isolation and least-privilege roles. Macros or form actions must be sandboxed and capability-controlled.

## ABI requirements before freeze

Define all status/error values, enum stability, struct versioning, string encoding (UTF-8), buffer ownership, handle lifetime, thread safety, cancellation, async completion, reentrancy, permission identifiers, quotas, timeout behavior, and error recovery. All output structs should be initialized with `struct_size`; implementations must not read beyond caller-provided structure sizes.

## Implementation boundary

CV, Publisher and Access should primarily be user-space services/libraries. The kernel should provide only primitives such as process isolation, memory protection, secure IPC, filesystem permissions, cryptographic key access and audit mediation. These headers do not make those services available until their implementations and tests exist.
