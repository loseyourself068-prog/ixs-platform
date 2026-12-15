# Platform Sync host runtime v1

The provider-neutral C++ host model in `ixs/platform_sync.hpp` validates platform
snapshots (form factor, bounded display inventory, capability consistency and
identifier), evaluates deny-only developer target policies, and computes
conservative UI adaptation recommendations. The policy can reject a target;
it cannot grant privileges. The host model does not probe physical hardware,
subscribe to OS device notifications, or change display modes.

Form-factor bit positions are `enum value - 1`. Display refresh is expressed
in millihertz and scale in thousandths. These are host-runtime v1 semantics,
not a frozen external ABI.

## IZS64 host bridge update

The host library now implements the synchronous subset of `izs64/platform_sync.h`:
context lifecycle, provider snapshot publication, platform/display queries,
adaptation, target-policy set/get, and compatibility evaluation. OS-specific
code must publish a snapshot through `izs_platform_context_update_snapshot`.
The host library deliberately does not pretend to discover hardware itself.
Subscriptions/change events remain unsupported until an OS event broker exists.
Compatibility reports are returned as JSON in an IZS64-managed `izs_data_buffer`,
which callers must release with `izs_data_buffer_release`.

The bridge uses the IZS64 C structs as the public ABI and delegates validation,
policy and adaptation to the same C++ platform model, avoiding duplicate rules.
