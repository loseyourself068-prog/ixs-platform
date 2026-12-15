# Widget foundation

The current widget layer is host-side infrastructure: manifest parsing, permission and memory policy, registry, bounded event queue, RGBA canvas primitives, and accessibility-node validation. It does not execute widget code, provide a security sandbox, connect to camera/audio devices, or integrate with an ISS desktop compositor.
