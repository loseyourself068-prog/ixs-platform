# IZS64 Platform Detection and Sync API v1

Adds a common application-facing interface for device discovery, form-factor detection, display/input capability discovery, adaptive UI recommendations, platform-change subscriptions and developer-authored target policies. Supported form-factor identifiers include desktop, mobile, tablet, foldable, flip, TV, wearable and embedded.

`izs_platform_sync` is a convenience entry point that returns an adaptation profile. It does not silently synchronize private user data or grant privileges. Device information is exposed according to permission policy. Target restrictions can narrow compatibility but cannot elevate application privileges.

The host toolkit implements context lifecycle, snapshot ingestion through `izs_platform_context_update_snapshot`, platform/display queries, adaptation and deny-only target-policy evaluation. The OS-specific provider is responsible for hardware discovery and publishing validated snapshots. Subscription/change-event functions currently return an explicit unsupported status until an OS event broker is defined. Compatibility reports are serialized as JSON into an IZS64-managed data buffer. These are host services, not kernel syscalls. Structure versioning, event payloads, capability-bit assignments, ABI negotiation, permissions, hotplug races and async cancellation semantics must be fixed before ABI freeze.
