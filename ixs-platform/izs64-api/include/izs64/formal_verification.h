#ifndef IZS64_FORMAL_VERIFICATION_H
#define IZS64_FORMAL_VERIFICATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Formal Verification: Contract metadata, invariant checks, proof artifact registration and verification reports. */
/* ABI declarations only. Implementations and policy contracts are specified separately. */
#include <stdint.h>
#include "data.h"

#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_formal_verification_contract_register(const izs_data_buffer* contract, uint64_t* out_contract);
izs_status_t izs_formal_verification_contract_unregister(uint64_t contract);
izs_status_t izs_formal_verification_invariant_add(uint64_t contract, const izs_data_buffer* invariant, uint64_t* out_invariant);
izs_status_t izs_formal_verification_invariant_remove(uint64_t invariant);
izs_status_t izs_formal_verification_verification_job_create(uint64_t contract, const izs_data_buffer* options, uint64_t* out_job);
izs_status_t izs_formal_verification_verification_job_cancel(uint64_t job);
izs_status_t izs_formal_verification_verification_job_get_state(uint64_t job, izs_data_buffer* out_state);
izs_status_t izs_formal_verification_proof_artifact_import(uint64_t contract, const izs_data_buffer* artifact, uint64_t* out_proof);
izs_status_t izs_formal_verification_proof_artifact_verify(uint64_t proof, izs_data_buffer* out_report);
izs_status_t izs_formal_verification_proof_artifact_export(uint64_t proof, izs_data_buffer* out_artifact);
izs_status_t izs_formal_verification_contract_get_coverage(uint64_t contract, izs_data_buffer* out_coverage);
izs_status_t izs_formal_verification_verification_get_diagnostics(uint64_t job, izs_data_buffer* out_diagnostics);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_FORMAL_VERIFICATION_H */
