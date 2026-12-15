# Memory and loading boundary

The library currently validates virtual section ranges and produces a host-side `LoadPlan`. It does not allocate or map memory, manipulate page tables, apply relocations, or start programs. Architecture-specific relocation formats remain undefined until the IXS ABI is formally specified.
