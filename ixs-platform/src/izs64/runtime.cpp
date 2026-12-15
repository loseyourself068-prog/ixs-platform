#include "izs64/data.h"
#include "internal.hpp"
#include <cstdlib>
#include <mutex>
#include <unordered_map>
#include <openssl/crypto.h>

namespace {
std::mutex g_alloc_mutex;
std::unordered_map<void *, std::size_t> g_allocations;
}

namespace izs::runtime {
bool register_allocation(void *pointer, std::size_t size) noexcept {
    try {
        std::lock_guard lock(g_alloc_mutex);
        return g_allocations.emplace(pointer, size).second;
    } catch (...) { return false; }
}
void release_allocation(void *pointer) noexcept {
    if (!pointer) return;
    std::size_t size = 0;
    {
        std::lock_guard lock(g_alloc_mutex);
        auto it = g_allocations.find(pointer);
        if (it == g_allocations.end()) return;
        size = it->second;
        g_allocations.erase(it);
    }
    OPENSSL_cleanse(pointer, size);
    std::free(pointer);
}
}

extern "C" void izs_data_buffer_release(izs_data_buffer *buffer) {
    if (!buffer) return;
    izs::runtime::release_allocation(buffer->data);
    buffer->data = nullptr;
    buffer->size = 0;
    buffer->capacity = 0;
}
