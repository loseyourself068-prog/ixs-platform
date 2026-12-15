#include "ixs/builder.hpp"
#include "ixs/process.hpp"
#include "ixs/byte_reader.hpp"

#include <cassert>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

using namespace ixs;

namespace {
class MockBackend final : public ProcessBackend {
public:
    bool fail_base{};
    bool fail_map{};
    bool expect_pie{true};
    std::uint64_t selected_base{0x2000};
    bool aborted{};
    bool started{};
    std::vector<std::string> calls;

    Result<ProcessId> create(const ProcessCreateInfo& info) override {
        calls.emplace_back("create");
        assert(info.architecture == Architecture::RISCV64);
        assert(info.abi == 1 && info.entry == 0x1000);
        assert(info.position_independent == expect_pie);
        return ProcessId{77};
    }
    Result<std::uint64_t> load_base(ProcessId id) override {
        calls.emplace_back("load-base");
        assert(id.value == 77);
        if (fail_base) return make_error(ErrorCode::Io, "simulated address-space reservation failure");
        return selected_base;
    }
    Result<void> map_image(ProcessId id, std::span<const std::byte> bytes,
                           std::span<const ProcessSegment> segments) override {
        calls.emplace_back("map");
        assert(id.value == 77 && !bytes.empty() && segments.size() == 1);
        ByteReader reader(bytes);
        assert(reader.u64(0x1000).value() == 0x2100);
        if (fail_map) return make_error(ErrorCode::Io, "simulated mapping failure");
        return {};
    }
    Result<void> resolve_imports(ProcessId id, const Image& image) override {
        calls.emplace_back("imports");
        assert(id.value == 77 && image.imports.empty());
        return {};
    }
    Result<void> seal_image(ProcessId id,
                            std::span<const ProcessSegment> segments) override {
        calls.emplace_back("seal");
        assert(id.value == 77 && segments.size() == 1);
        return {};
    }
    Result<void> set_initial_state(ProcessId id, std::uint64_t entry) override {
        calls.emplace_back("initial-state");
        assert(id.value == 77 && entry == 0x2000);
        return {};
    }
    Result<void> start(ProcessId id) override {
        calls.emplace_back("start");
        assert(id.value == 77);
        started = true;
        return {};
    }
    void abort(ProcessId id) noexcept override {
        assert(id.value == 77);
        aborted = true;
        calls.emplace_back("abort");
    }
};

std::vector<std::byte> make_image(bool pie = true) {
    BuildSpec spec;
    spec.architecture = Architecture::RISCV64;
    spec.abi = 1;
    spec.flags = pie ? bits(ImageFlag::PIE) : 0U;
    spec.entry = 0x1000;
    spec.image_base = 0x1000;
    spec.manifest = "name=process-test\nversion=1\n";
    BuildSection text;
    text.name = ".text";
    text.type = 1;
    text.flags = bits(SectionFlag::Read) | bits(SectionFlag::Execute);
    text.virtual_address = 0x1000;
    text.memory_size = 4;
    text.data = {std::byte{0x13}, std::byte{0}, std::byte{0}, std::byte{0}};
    spec.sections.push_back(text);
    auto built = build_image(spec);
    assert(built);
    return std::move(built.value());
}
}

int main() {
    const auto file = make_image();
    LaunchOptions options;
    options.prepare.host.architecture = Architecture::RISCV64;
    options.relocations.push_back({0x1000, 0x100, RelocationKind::Absolute64, 0});
    MockBackend backend;
    auto launched = launch_process(file, options, backend);
    assert(launched && launched.value().id.value == 77);
    assert(launched.value().entry == 0x2000);
    assert(backend.started && !backend.aborted);
    const std::vector<std::string> expected{
        "create", "load-base", "map", "imports", "seal", "initial-state", "start"};
    assert(backend.calls == expected);

    MockBackend base_failing;
    base_failing.fail_base = true;
    auto base_rejected = launch_process(file, options, base_failing);
    assert(!base_rejected && base_failing.aborted && !base_failing.started);
    assert((base_failing.calls == std::vector<std::string>{"create", "load-base", "abort"}));

    MockBackend failing;
    failing.fail_map = true;
    auto rejected = launch_process(file, options, failing);
    assert(!rejected && failing.aborted && !failing.started);
    assert((failing.calls == std::vector<std::string>{"create", "load-base", "map", "abort"}));

    // Invalid input is rejected before the OS backend can create a process.
    MockBackend fixed_base_backend;
    fixed_base_backend.expect_pie = false;
    auto fixed_base_file = make_image(false);
    LaunchOptions fixed_base_options;
    fixed_base_options.prepare.host.architecture = Architecture::RISCV64;
    auto fixed_base_rejected = launch_process(fixed_base_file, fixed_base_options,
                                              fixed_base_backend);
    assert(!fixed_base_rejected && fixed_base_backend.aborted && !fixed_base_backend.started);
    assert((fixed_base_backend.calls == std::vector<std::string>{"create", "load-base", "abort"}));

    MockBackend untouched;
    auto malformed = file;
    malformed[0] = std::byte{'X'};
    assert(!launch_process(malformed, options, untouched));
    assert(untouched.calls.empty());

    std::cout << "process runtime tests passed\n";
}
