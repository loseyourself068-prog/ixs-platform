#ifndef IZS64_ADOBE_LEARNING_H
#define IZS64_ADOBE_LEARNING_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Digital learning content authoring, slide-based courses, interactions, quizzes, accessibility, packaging and LMS integration. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_learning_course_t;
typedef uint64_t izs_adobe_learning_lesson_t;
typedef uint64_t izs_adobe_learning_slide_t;
typedef uint64_t izs_adobe_learning_interaction_t;
typedef uint64_t izs_adobe_learning_quiz_t;
typedef uint64_t izs_adobe_learning_question_t;
typedef uint64_t izs_adobe_learning_package_t;

izs_status_t izs_adobe_learning_learning_course_create(const char* title, izs_adobe_learning_course_t* out_course);
izs_status_t izs_adobe_learning_learning_course_open(const char* path, izs_adobe_learning_course_t* out_course);
izs_status_t izs_adobe_learning_learning_course_save(izs_adobe_learning_course_t course, const char* path);
izs_status_t izs_adobe_learning_learning_lesson_create(izs_adobe_learning_course_t course, const char* title, izs_adobe_learning_lesson_t* out_lesson);
izs_status_t izs_adobe_learning_learning_slide_create(izs_adobe_learning_lesson_t lesson, uint32_t layout_id, izs_adobe_learning_slide_t* out_slide);
izs_status_t izs_adobe_learning_learning_slide_add_media(izs_adobe_learning_slide_t slide, const char* path, uint32_t media_type);
izs_status_t izs_adobe_learning_learning_interaction_create(izs_adobe_learning_slide_t slide, uint32_t interaction_type, izs_adobe_learning_interaction_t* out_interaction);
izs_status_t izs_adobe_learning_learning_quiz_create(izs_adobe_learning_course_t course, izs_adobe_learning_quiz_t* out_quiz);
izs_status_t izs_adobe_learning_learning_question_add(izs_adobe_learning_quiz_t quiz, uint32_t question_type, const char* prompt, izs_adobe_learning_question_t* out_question);
izs_status_t izs_adobe_learning_learning_question_add_choice(izs_adobe_learning_question_t question, const char* label, uint32_t is_correct);
izs_status_t izs_adobe_learning_learning_course_set_accessibility(izs_adobe_learning_course_t course, const izs_data_buffer* accessibility_options);
izs_status_t izs_adobe_learning_learning_course_preview(izs_adobe_learning_course_t course, uint32_t viewport, izs_data_buffer* out_preview);
izs_status_t izs_adobe_learning_learning_package_export(izs_adobe_learning_course_t course, uint32_t standard, const char* path, izs_adobe_learning_package_t* out_package);
izs_status_t izs_adobe_learning_learning_package_validate(izs_adobe_learning_package_t package, izs_data_buffer* out_report);
izs_status_t izs_adobe_learning_learning_lms_publish(izs_adobe_learning_package_t package, const izs_data_buffer* lms_target, izs_adobe_job_t* out_job);
izs_status_t izs_adobe_learning_learning_analytics_get(izs_adobe_learning_course_t course, const izs_data_buffer* filters, izs_data_buffer* out_metrics);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_LEARNING_H */
