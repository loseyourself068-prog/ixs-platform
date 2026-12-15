# IZS64 API catalogue status

The current primary public IZS64 header catalogue exposes **4,063 unique function-like API names** (counted across the public headers). This is declaration coverage only. It is not a count of implemented services, and declarations do not become callable until an OS-side provider implements the ABI.

## Historical catalogue milestones

- Base, Data Analytics, Extended, and Office API families.
- Adobe-oriented API declarations across specialist domains.
- Platform infrastructure API v4.
- Specialist API expansions v5 and v6.
- API catalogue expansions v7 and v8.
- CryptoCore and Platform Sync declaration families.

The historical counts in individual milestone documents describe their respective snapshots and must not be added together to calculate the current total. The current total is the 4,063-name catalogue count above.

## Implementation boundary

The IXS host toolkit does not implement the IZS64 OS-facing services. CryptoCore and Platform Sync currently provide public contracts only. Each API family requires an ABI review, ownership/error semantics, a provider implementation, and runtime tests before it can be advertised as an available service.
