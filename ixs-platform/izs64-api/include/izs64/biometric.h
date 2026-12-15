#ifndef IZS64_BIOMETRIC_H
#define IZS64_BIOMETRIC_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Biometric Framework. ABI declarations only; service implementation is separate. */
#include "specialist_types.h"
#ifdef __cplusplus
extern "C" {
#endif
izs_status_t izs_biometric_enumerate_sensors(uint32_t* out_count);
izs_status_t izs_biometric_get_sensor_info(uint64_t sensor_id, izs_data_buffer* out_info);
izs_status_t izs_biometric_begin_enrollment(uint64_t sensor_id, uint64_t* out_enrollment);
izs_status_t izs_biometric_add_enrollment_sample(uint64_t enrollment, const void* sample, uint64_t sample_size);
izs_status_t izs_biometric_finish_enrollment(uint64_t enrollment, uint64_t* out_credential);
izs_status_t izs_biometric_cancel_enrollment(uint64_t enrollment);
izs_status_t izs_biometric_begin_verification(uint64_t sensor_id, uint64_t* out_request);
izs_status_t izs_biometric_get_verification_result(uint64_t request, uint32_t* out_result);
izs_status_t izs_biometric_revoke_credential(uint64_t credential);
izs_status_t izs_biometric_list_credentials(izs_data_buffer* out_credentials);
izs_status_t izs_biometric_set_consent_policy(uint64_t sensor_id, uint32_t policy);
izs_status_t izs_biometric_get_privacy_status(uint64_t sensor_id, uint32_t* out_status);
#ifdef __cplusplus
}
#endif
#endif /* IZS64_BIOMETRIC_H */
