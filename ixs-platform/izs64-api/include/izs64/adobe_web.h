#ifndef IZS64_ADOBE_WEB_H
#define IZS64_ADOBE_WEB_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Web and experience authoring: site projects, HTML/CSS/JS resources, live preview, accessibility checks, deployment and forms. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_web_site_t;
typedef uint64_t izs_adobe_web_page_t;
typedef uint64_t izs_adobe_web_resource_t;
typedef uint64_t izs_adobe_web_preview_t;
typedef uint64_t izs_adobe_web_publish_job_t;
typedef uint64_t izs_adobe_web_form_t;


izs_status_t izs_adobe_web_web_site_create(const char* name, izs_adobe_web_site_t* out_site);
izs_status_t izs_adobe_web_web_site_open(const char* path, izs_adobe_web_site_t* out_site);
izs_status_t izs_adobe_web_web_site_save(izs_adobe_web_site_t site, const char* path);
izs_status_t izs_adobe_web_web_page_create(izs_adobe_web_site_t site, const char* route, izs_adobe_web_page_t* out_page);
izs_status_t izs_adobe_web_web_page_set_title(izs_adobe_web_page_t page, const char* title);
izs_status_t izs_adobe_web_web_resource_add(izs_adobe_web_page_t page, uint32_t resource_type, const char* path, izs_adobe_web_resource_t* out_resource);
izs_status_t izs_adobe_web_web_resource_set_content(izs_adobe_web_resource_t resource, const void* bytes, size_t length);
izs_status_t izs_adobe_web_web_preview_start(izs_adobe_web_site_t site, uint32_t port, izs_adobe_web_preview_t* out_preview);
izs_status_t izs_adobe_web_web_preview_stop(izs_adobe_web_preview_t preview);
izs_status_t izs_adobe_web_web_accessibility_audit(izs_adobe_web_site_t site, izs_data_buffer* out_report);
izs_status_t izs_adobe_web_web_performance_audit(izs_adobe_web_site_t site, izs_data_buffer* out_report);
izs_status_t izs_adobe_web_web_form_create(izs_adobe_web_page_t page, const char* name, izs_adobe_web_form_t* out_form);
izs_status_t izs_adobe_web_web_form_add_field(izs_adobe_web_form_t form, uint32_t field_type, const char* name);
izs_status_t izs_adobe_web_web_site_build(izs_adobe_web_site_t site, const izs_data_buffer* build_options, izs_adobe_job_t* out_job);
izs_status_t izs_adobe_web_web_site_publish(izs_adobe_web_site_t site, const izs_data_buffer* destination, izs_adobe_web_publish_job_t* out_job);
izs_status_t izs_adobe_web_web_publish_cancel(izs_adobe_web_publish_job_t job);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_WEB_H */
