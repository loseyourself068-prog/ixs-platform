#pragma once
#include "ixs/result.hpp"
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace ixs::platform {
enum class FormFactor : std::uint32_t { Desktop=1, Mobile, Tablet, Foldable, Flip, Tv, Wearable, Embedded };
enum Capability : std::uint64_t { Touch=1ull<<0, Keyboard=1ull<<1, Pointer=1ull<<2, MultiDisplay=1ull<<3, Camera=1ull<<4, Audio=1ull<<5, Gpu=1ull<<6, Cellular=1ull<<7, HardwareKeys=1ull<<8 };
struct Display { std::uint32_t width_px{}, height_px{}, refresh_millihz{60000}, scale_milli{1000}, rotation{}; };
struct Snapshot { FormFactor form_factor{FormFactor::Desktop}; std::uint32_t architecture{}, runtime_abi{}; std::uint64_t capabilities{}; std::string platform_id; std::vector<Display> displays; };
struct TargetPolicy { std::uint64_t allowed_form_factors{~0ull}, denied_capabilities{}; std::uint32_t minimum_abi{}, maximum_abi{UINT32_MAX}; };
enum class LayoutClass : std::uint32_t { Compact=1, Medium=2, Expanded=3 };
enum class InputProfile : std::uint32_t { TouchOnly=1, KeyboardPointer=2, Hybrid=3 };
struct Adaptation { LayoutClass layout{LayoutClass::Expanded}; InputProfile input{InputProfile::KeyboardPointer}; std::uint32_t density_milli{1000}; bool multi_window{}; };
struct Compatibility { bool compatible{}; std::vector<std::string> reasons; };
Result<void> validate_snapshot(const Snapshot& snapshot);
Compatibility validate_target(const Snapshot& snapshot, const TargetPolicy& policy);
Adaptation recommend_adaptation(const Snapshot& snapshot, std::uint32_t application_profile=0) noexcept;
}
