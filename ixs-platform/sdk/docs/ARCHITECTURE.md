# SDK architecture

## Package layers

1. `IXS::ixs` is the implemented C++20 host-toolkit library.
2. `ixs-pack`, `ixs-inspect`, `ixs-sign`, `ixs-verify`, and `ixs-keygen` are host command-line tools.
3. `include/izs64/` is the C-facing IZS64 declaration surface. It is an ABI contract draft, not a linked runtime.
4. C/C++ examples and templates demonstrate the two surfaces without pretending the IZS64 services are implemented.

## ABI boundary

The host toolkit and the target OS runtime are separate. A successful host build proves that the host toolkit compiles; it does not prove that an IXS binary can execute on XISS. IZS64 function declarations must not be treated as available symbols until a target runtime exports them.

## Runtime implementation direction

Device, database, network, notification, font, and analytics functionality should normally be exposed through user-space services and permission-checked IPC. The kernel should provide only the primitives and privileged mediation those services require.
