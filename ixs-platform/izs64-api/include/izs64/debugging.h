#ifndef IZS64_DEBUGGING_H
#define IZS64_DEBUGGING_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Developer Debugging and Profiling. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_debug_debug_session_create(uint64_t process, uint64_t* out_session);
izs_status_t izs_debug_debug_session_attach(uint64_t session);
izs_status_t izs_debug_debug_session_detach(uint64_t session);
izs_status_t izs_debug_breakpoint_set(uint64_t session, uint64_t address, uint64_t* out_breakpoint);
izs_status_t izs_debug_breakpoint_remove(uint64_t session, uint64_t breakpoint);
izs_status_t izs_debug_thread_state_query(uint64_t session, uint64_t thread, izs_data_buffer* out_state);
izs_status_t izs_debug_memory_read(uint64_t session, uint64_t address, void* buffer, uint64_t size);
izs_status_t izs_debug_symbol_load(uint64_t session, const char* path);
izs_status_t izs_debug_stack_trace_capture(uint64_t session, uint64_t thread, izs_data_buffer* out_frames);
izs_status_t izs_debug_profiler_start(uint64_t process, const void* config, uint64_t size, uint64_t* out_profiler);
izs_status_t izs_debug_profiler_stop(uint64_t profiler, izs_data_buffer* out_report);
izs_status_t izs_debug_trace_export(uint64_t trace, izs_data_buffer* out_trace);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_DEBUGGING_H */
