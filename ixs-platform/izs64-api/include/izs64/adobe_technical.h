#ifndef IZS64_ADOBE_TECHNICAL_H
#define IZS64_ADOBE_TECHNICAL_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Technical communication, structured authoring, topic maps, reusable content, help systems and controlled output generation. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_technical_publication_t;
typedef uint64_t izs_adobe_technical_topic_t;
typedef uint64_t izs_adobe_technical_map_t;
typedef uint64_t izs_adobe_technical_component_t;
typedef uint64_t izs_adobe_technical_output_job_t;


izs_status_t izs_adobe_technical_technical_publication_create(const char* title, izs_adobe_technical_publication_t* out_publication);
izs_status_t izs_adobe_technical_technical_topic_create(izs_adobe_technical_publication_t publication, const char* topic_id, izs_adobe_technical_topic_t* out_topic);
izs_status_t izs_adobe_technical_technical_topic_import(izs_adobe_technical_publication_t publication, const char* path, uint32_t format, izs_adobe_technical_topic_t* out_topic);
izs_status_t izs_adobe_technical_technical_topic_set_content(izs_adobe_technical_topic_t topic, const void* structured_data, size_t length);
izs_status_t izs_adobe_technical_technical_map_create(izs_adobe_technical_publication_t publication, izs_adobe_technical_map_t* out_map);
izs_status_t izs_adobe_technical_technical_map_add_topic(izs_adobe_technical_map_t map, izs_adobe_technical_topic_t topic, uint32_t position);
izs_status_t izs_adobe_technical_technical_map_validate(izs_adobe_technical_map_t map, izs_data_buffer* out_report);
izs_status_t izs_adobe_technical_technical_component_reuse(izs_adobe_technical_publication_t publication, const char* component_key, izs_adobe_technical_component_t* out_component);
izs_status_t izs_adobe_technical_technical_component_set_version(izs_adobe_technical_component_t component, const char* version);
izs_status_t izs_adobe_technical_technical_output_generate(izs_adobe_technical_publication_t publication, uint32_t output_type, const char* path, izs_adobe_technical_output_job_t* out_job);
izs_status_t izs_adobe_technical_technical_output_get_status(izs_adobe_technical_output_job_t job, izs_data_buffer* out_status);
izs_status_t izs_adobe_technical_technical_link_check(izs_adobe_technical_publication_t publication, izs_data_buffer* out_report);
izs_status_t izs_adobe_technical_technical_localization_export(izs_adobe_technical_publication_t publication, const char* path, uint32_t format);
izs_status_t izs_adobe_technical_technical_localization_import(izs_adobe_technical_publication_t publication, const char* path, uint32_t format);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_TECHNICAL_H */
