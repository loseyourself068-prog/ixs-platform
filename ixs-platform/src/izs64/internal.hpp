#pragma once
#include <cstddef>

namespace izs::runtime {
bool register_allocation(void *pointer, std::size_t size) noexcept;
void release_allocation(void *pointer) noexcept;
}
