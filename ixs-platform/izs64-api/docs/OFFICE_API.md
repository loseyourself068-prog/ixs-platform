# IZS64 Office Suite API

## Scope

`include/izs64/office.h` declares the office application interface for a complete suite: word processing, page layout, tables, styles, embedded media, spreadsheets, formula calculation, charts, pivot tables, presentations, drawing, PDF, import/export, review, collaboration, accessibility, proofing, printing, macros, privacy and security.

The header adds **392 office-specific function declarations**. It reuses the shared `izs_status_t` and `izs_data_buffer` definitions from `data.h`.

## API groups

| Area | Coverage |
|---|---|
| Core documents | Lifecycle, metadata, save/open, validation, transactions |
| Word processing | Text ranges, paragraphs, runs, lists, fields, bookmarks |
| Layout | Sections, page setup, headers, footers, pagination |
| Tables | Rows, columns, cells, merge/split, borders and formatting |
| Styles | Style inheritance, themes, templates and collections |
| Media | Images, alt text, crop, sizing, embedded and linked objects |
| Spreadsheets | Workbooks, sheets, ranges, values, filters, sort, freeze panes |
| Formula engine | Parsing, evaluation, functions, named ranges, validation, scenarios |
| Analysis | Charts, pivot tables, sparkline support |
| Presentations | Slides, masters, notes, transitions and slide show control |
| Drawing | Shapes, diagrams, equations, vector import/export |
| PDF | Render, search, annotate, forms, merge/split, signatures, protection |
| Interoperability | Async import/export, format detection, conversion and resources |
| Review | Comments, tracked changes, snapshots and collaboration hooks |
| Accessibility | Audits, reading order, language, roles and descriptions |
| Proofing | Spellcheck, grammar, dictionaries, thesaurus and translation hook |
| Publishing | Search, outline, metadata, statistics, print and rendering |
| Automation | Sandboxed macros with explicit permissions and resource limits |
| Security | Passwords, permissions, redaction, metadata cleanup and sanitization |
| Typography | Font discovery, glyph checks, shaping, measurement and fallback |

## Design constraints

- These are **API contracts only**, not implemented office features. The platform must provide corresponding user-space services and libraries before applications can call them successfully.
- Document editing, formula calculation, rendering, import/export, PDF parsing and print orchestration should generally run in user space. The kernel should provide only secure primitives, process isolation, memory, filesystem and device access.
- Macro execution must use a sandbox with explicit permissions, fuel/time limits, memory limits, cancellation and auditable logs. Never grant macros implicit filesystem, network, process or device access.
- Parsers must enforce size/depth limits, checked arithmetic, decompression limits, safe path handling, and external relationship policies. Do not automatically fetch remote content when opening a document.
- Redaction must remove underlying content, not merely draw a black rectangle over it.
- PDF signing and document encryption require vetted cryptographic implementations and a separately frozen cryptographic profile.
- Collaboration operations require a conflict-resolution model (for example OT or CRDT), stable object IDs and authenticated transport. This header does not prescribe or implement that protocol.
- Every public struct is versioned with `struct_size` where extensibility is expected. ABI rules for ownership, thread safety, error codes, cancellation, encoding, and handle lifetime must be frozen before release.
- Returned `izs_data_buffer` objects are released with `izs_data_buffer_release()`. Borrowed strings and input buffers remain caller-owned unless a future ABI contract explicitly states otherwise.

## Current implementation status

The office header is a broad interface proposal. It does not mean IXS currently contains a word processor, spreadsheet engine, presentation renderer, PDF engine, macro VM, printer backend, or collaboration service. Each module needs implementation, tests, format conformance suites, fuzzing and security review.

## License

SPDX: GPL-2.0-or-later.
