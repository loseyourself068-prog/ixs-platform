#ifndef IZS64_ASYNC_RUNTIME_H
#define IZS64_ASYNC_RUNTIME_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Asynchronous Runtime. ABI declarations only; implementation is platform-service dependent. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_async_queue_create(uint32_t concurrency, uint64_t* out_queue);
izs_status_t izs_async_queue_destroy(uint64_t queue);
izs_status_t izs_async_submit(uint64_t queue, const izs_async_operation* operation, uint64_t* out_token);
izs_status_t izs_async_cancel(uint64_t queue, uint64_t token);
izs_status_t izs_async_wait(uint64_t queue, uint64_t token, uint64_t timeout_ns, izs_async_result* out_result);
izs_status_t izs_async_poll(uint64_t queue, izs_data_buffer* out_results);
izs_status_t izs_event_loop_run(uint64_t loop);
izs_status_t izs_event_loop_stop(uint64_t loop);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_ASYNC_RUNTIME_H */
