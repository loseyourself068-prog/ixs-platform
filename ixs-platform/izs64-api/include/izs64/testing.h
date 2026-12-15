#ifndef IZS64_TESTING_H
#define IZS64_TESTING_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Testing and Fuzzing Framework. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_testing_suite_create(const char* name, uint64_t* out_suite);
izs_status_t izs_testing_case_register(uint64_t suite, const char* name, uint64_t* out_case);
izs_status_t izs_testing_case_set_timeout(uint64_t test_case, uint64_t timeout_ms);
izs_status_t izs_testing_fixture_register(uint64_t suite, const void* fixture, uint64_t size);
izs_status_t izs_testing_suite_run(uint64_t suite, uint64_t* out_run);
izs_status_t izs_testing_run_cancel(uint64_t run);
izs_status_t izs_testing_run_results(uint64_t run, izs_data_buffer* out_results);
izs_status_t izs_testing_coverage_start(uint64_t process, uint64_t* out_session);
izs_status_t izs_testing_coverage_stop(uint64_t session, izs_data_buffer* out_report);
izs_status_t izs_testing_fuzz_target_register(const char* name, uint64_t* out_target);
izs_status_t izs_testing_fuzz_run(uint64_t target, const void* config, uint64_t size, uint64_t* out_run);
izs_status_t izs_testing_fuzz_corpus_export(uint64_t run, izs_data_buffer* out_corpus);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_TESTING_H */
