#ifndef IZS64_ADOBE_AI_H
#define IZS64_ADOBE_AI_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Creative AI service contracts for model discovery, generation jobs, inpainting, upscaling, vectorization, provenance and safety review. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_ai_model_t;
typedef uint64_t izs_adobe_ai_generation_job_t;
typedef uint64_t izs_adobe_ai_mask_t;
typedef uint64_t izs_adobe_ai_result_t;
typedef uint64_t izs_adobe_ai_review_t;

izs_status_t izs_adobe_ai_ai_model_list(uint32_t capability_filter, izs_data_buffer* out_models);
izs_status_t izs_adobe_ai_ai_model_get_info(const char* model_id, izs_data_buffer* out_info);
izs_status_t izs_adobe_ai_ai_job_submit(const char* model_id, const izs_data_buffer* prompt_and_options, izs_adobe_ai_generation_job_t* out_job);
izs_status_t izs_adobe_ai_ai_job_cancel(izs_adobe_ai_generation_job_t job);
izs_status_t izs_adobe_ai_ai_job_get_status(izs_adobe_ai_generation_job_t job, izs_data_buffer* out_status);
izs_status_t izs_adobe_ai_ai_job_get_result(izs_adobe_ai_generation_job_t job, izs_adobe_ai_result_t* out_result);
izs_status_t izs_adobe_ai_ai_image_inpaint(izs_adobe_ai_model_t model, const izs_data_buffer* image, const izs_data_buffer* mask, const char* prompt, izs_adobe_ai_generation_job_t* out_job);
izs_status_t izs_adobe_ai_ai_image_outpaint(izs_adobe_ai_model_t model, const izs_data_buffer* image, const double canvas_bounds[4], const char* prompt, izs_adobe_ai_generation_job_t* out_job);
izs_status_t izs_adobe_ai_ai_image_upscale(izs_adobe_ai_model_t model, const izs_data_buffer* image, uint32_t scale, izs_adobe_ai_generation_job_t* out_job);
izs_status_t izs_adobe_ai_ai_vector_generate(izs_adobe_ai_model_t model, const char* prompt, uint32_t output_format, izs_adobe_ai_generation_job_t* out_job);
izs_status_t izs_adobe_ai_ai_video_generate(izs_adobe_ai_model_t model, const izs_data_buffer* prompt_and_references, izs_adobe_ai_generation_job_t* out_job);
izs_status_t izs_adobe_ai_ai_audio_generate(izs_adobe_ai_model_t model, const izs_data_buffer* prompt_and_options, izs_adobe_ai_generation_job_t* out_job);
izs_status_t izs_adobe_ai_ai_content_credentials_attach(izs_adobe_ai_result_t result, const izs_data_buffer* provenance);
izs_status_t izs_adobe_ai_ai_content_credentials_verify(const izs_data_buffer* asset, izs_data_buffer* out_verification);
izs_status_t izs_adobe_ai_ai_safety_review(const izs_data_buffer* prompt_or_asset, uint32_t policy_id, izs_adobe_ai_review_t* out_review);
izs_status_t izs_adobe_ai_ai_safety_review_get_report(izs_adobe_ai_review_t review, izs_data_buffer* out_report);
izs_status_t izs_adobe_ai_ai_model_set_privacy_policy(izs_adobe_ai_model_t model, const izs_data_buffer* privacy_policy);
izs_status_t izs_adobe_ai_ai_result_export(izs_adobe_ai_result_t result, const char* path, uint32_t format);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_AI_H */
