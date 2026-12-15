#pragma once

#include "ixs/runtime.hpp"
#include "ixs/relocation.hpp"

#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace ixs {

// Opaque identifier owned by the operating-system process manager.
struct ProcessId {
    std::uint64_t value{};
    friend bool operator==(const ProcessId&, const ProcessId&) = default;
};

enum class ProcessState : std::uint8_t {
    Created, Ready, Running, Suspended, Exited, Failed
};

struct ProcessCreateInfo {
    std::string name;
    Architecture architecture{Architecture::X86_64};
    std::uint16_t abi{};
    std::uint64_t entry{};          // Entry VA in the preferred image address space.
    std::uint64_t preferred_base{};
    std::uint64_t image_size{};
    bool position_independent{};
    bool system_application{};
};

struct ProcessSegment {
    std::uint64_t image_offset{};       // Offset in the materialized byte buffer.
    std::uint64_t virtual_address{};    // VA in the preferred image address space.
    std::uint64_t memory_size{};
    std::uint32_t permissions{};
};

// Implemented by the target OS kernel/process manager. Methods must enforce
// page permissions, W^X, address-space isolation, import policy and lifecycle
// rules. This interface deliberately does not execute IXS code in the host
// toolkit process.
class ProcessBackend {
public:
    virtual ~ProcessBackend() = default;

    virtual Result<ProcessId> create(const ProcessCreateInfo& info) = 0;
    // Returns the actual base corresponding to Header::image_base.
    virtual Result<std::uint64_t> load_base(ProcessId process) = 0;
    virtual Result<void> map_image(ProcessId process,
                                   std::span<const std::byte> image,
                                   std::span<const ProcessSegment> segments) = 0;
    virtual Result<void> resolve_imports(ProcessId process,
                                         const Image& image) = 0;
    virtual Result<void> seal_image(ProcessId process,
                                   std::span<const ProcessSegment> segments) = 0;
    virtual Result<void> set_initial_state(ProcessId process,
                                           std::uint64_t entry) = 0;
    virtual Result<void> start(ProcessId process) = 0;
    virtual void abort(ProcessId process) noexcept = 0;
};

struct LaunchOptions {
    PrepareOptions prepare{};
    std::string process_name{"ixs-process"};
    // Relocations decoded from the image relocation metadata by the caller.
    // Empty is valid for fixed-base images and images without relocations.
    std::vector<Relocation> relocations;
};

struct LaunchedProcess {
    ProcessId id{};
    Architecture architecture{};
    std::uint64_t entry{};
    std::uint64_t image_size{};
};

// Secure launch orchestration for an OS-provided backend. All file validation
// and materialization happens before a process is created. Any backend failure
// after creation invokes abort() so partially-created processes are not left
// runnable.
Result<LaunchedProcess> launch_process(std::span<const std::byte> file,
                                       const LaunchOptions& options,
                                       ProcessBackend& backend);

} // namespace ixs
