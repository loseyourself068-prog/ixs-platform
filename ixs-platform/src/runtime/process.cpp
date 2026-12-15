#include "ixs/process.hpp"
#include "ixs/checked_math.hpp"

#include <utility>

namespace ixs {
Result<LaunchedProcess> launch_process(std::span<const std::byte> file,
                                       const LaunchOptions& options,
                                       ProcessBackend& backend) {
    auto prepared = prepare_image(file, options.prepare);
    if (!prepared) return prepared.error();

    const auto& image = prepared.value().image;
    ProcessCreateInfo info;
    info.name = options.process_name;
    info.architecture = image.header.architecture;
    info.abi = image.header.abi;
    info.entry = image.header.entry;
    info.preferred_base = image.header.image_base;
    info.image_size = prepared.value().mapped.image_size;
    info.position_independent = (image.header.flags & bits(ImageFlag::PIE)) != 0;
    info.system_application = (image.header.flags & bits(ImageFlag::SYSTEM_APP)) != 0;

    std::vector<ProcessSegment> segments;
    segments.reserve(prepared.value().mapped.segments.size());
    for (const auto& segment : prepared.value().mapped.segments) {
        segments.push_back({segment.image_offset, segment.virtual_address,
                            segment.memory_size, segment.permissions});
    }

    auto created = backend.create(info);
    if (!created) return created.error();
    const ProcessId process = created.value();

    auto load_base = backend.load_base(process);
    if (!load_base) { backend.abort(process); return load_base.error(); }
    const bool is_pie = (image.header.flags & bits(ImageFlag::PIE)) != 0;
    if (!is_pie && load_base.value() != image.header.image_base) {
        backend.abort(process);
        return make_error(ErrorCode::PolicyDenied,
                          "Fixed-base image was not placed at its preferred base");
    }

    auto relocated = apply_relocations(prepared.value().mapped.bytes,
                                       options.relocations,
                                       load_base.value(),
                                       image.header.image_base,
                                       image.header.architecture);
    if (!relocated) { backend.abort(process); return relocated.error(); }

    std::uint64_t actual_entry = image.header.entry;
    if (load_base.value() >= image.header.image_base) {
        auto rebased = checked_add(actual_entry, load_base.value() - image.header.image_base);
        if (!rebased) { backend.abort(process); return rebased.error(); }
        actual_entry = rebased.value();
    } else {
        const auto delta = image.header.image_base - load_base.value();
        if (delta > actual_entry) {
            backend.abort(process);
            return make_error(ErrorCode::IntegerOverflow, "Rebased entry underflows address space");
        }
        actual_entry -= delta;
    }

    auto mapped = backend.map_image(process, prepared.value().mapped.bytes, segments);
    if (!mapped) { backend.abort(process); return mapped.error(); }

    auto imports = backend.resolve_imports(process, image);
    if (!imports) { backend.abort(process); return imports.error(); }

    auto sealed = backend.seal_image(process, segments);
    if (!sealed) { backend.abort(process); return sealed.error(); }

    auto initial = backend.set_initial_state(process, actual_entry);
    if (!initial) { backend.abort(process); return initial.error(); }

    auto started = backend.start(process);
    if (!started) { backend.abort(process); return started.error(); }

    return LaunchedProcess{process, image.header.architecture,
                           actual_entry, prepared.value().mapped.image_size};
}

} // namespace ixs
