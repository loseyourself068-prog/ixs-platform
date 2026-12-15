#ifndef IZS64_V7_COMPLIANCE_EVALUATION_H
#define IZS64_V7_COMPLIANCE_EVALUATION_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 v7: Security Compliance Evaluation. Draft declarations; payload schemas are versioned per operation. */
#include "data.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_compliance_evaluation_ext_create(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_destroy(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_open(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_close(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_get_info(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_query(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_configure(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_validate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_enumerate(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_subscribe(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_unsubscribe(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_export_state(const izs_data_buffer* request, izs_data_buffer* response);
izs_status_t izs_compliance_evaluation_ext_import_state(const izs_data_buffer* request, izs_data_buffer* response);

#ifdef __cplusplus
} /* extern "C" */
#endif
#endif /* IZS64_V7_COMPLIANCE_EVALUATION_H */
