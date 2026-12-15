# IXS-Runner platform plan

The planned host Runner targets are:

1. Windows
2. Linux

Android, macOS, and iOS are not current IXS-Runner targets in the present roadmap.

## Architecture

Keep one shared format-validation and policy core, with separate Windows and Linux platform adapters for process creation, memory mapping, permissions, file access, and diagnostics. Do not fork the loader logic into unrelated implementations.

## Current status

The existing IXS toolkit parses, validates, builds, inspects, signs, and verifies the project's IXS v1 container on the host. It does **not** execute native IXS programs, create target processes, map executable pages into an OS process, or connect to the ISS/XISS kernel. No IXS-Runner executable is shipped in this preview.

Runner implementation is gated on a frozen executable ABI, architecture-specific relocation and calling conventions, a defined IYS/IXS launch contract, and platform-specific security review.
