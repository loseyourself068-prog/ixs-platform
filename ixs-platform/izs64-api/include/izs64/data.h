#ifndef IZS64_DATA_H
#define IZS64_DATA_H

/*
 * IZS64 Data Analytics API (proposed public interface)
 * SPDX-License-Identifier: GPL-2.0-or-later
 *
 * This header declares the data API contract only. It does not imply that
 * the functions are implemented by the current IXS host toolkit or kernel.
 */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int32_t izs_status_t;
typedef uint64_t izs_dataset_t;
typedef uint64_t izs_data_view_t;
typedef uint64_t izs_data_job_t;

typedef enum izs_data_type {
    IZS_DATA_NULL = 0,
    IZS_DATA_BOOL = 1,
    IZS_DATA_INT64 = 2,
    IZS_DATA_UINT64 = 3,
    IZS_DATA_FLOAT64 = 4,
    IZS_DATA_UTF8 = 5,
    IZS_DATA_BYTES = 6
} izs_data_type;

typedef struct izs_data_value {
    izs_data_type type;
    uint32_t flags;
    size_t size;
    union {
        uint8_t boolean_value;
        int64_t int64_value;
        uint64_t uint64_value;
        double float64_value;
        const char *utf8_value;
        const void *bytes_value;
    } as;
} izs_data_value;

typedef struct izs_data_statistics {
    uint64_t count;
    uint64_t null_count;
    double minimum;
    double maximum;
    double mean;
    double median;
    double variance;
    double standard_deviation;
} izs_data_statistics;

typedef struct izs_data_correlation {
    double coefficient;
    uint64_t paired_count;
} izs_data_correlation;

typedef struct izs_data_outlier {
    uint64_t row_index;
    double numeric_value;
    double score;
} izs_data_outlier;

typedef struct izs_data_buffer {
    void *data;
    size_t size;
    size_t capacity;
} izs_data_buffer;

/* Dataset lifecycle and schema */
izs_status_t izs_data_create_dataset(izs_dataset_t *out_dataset);
izs_status_t izs_data_destroy_dataset(izs_dataset_t dataset);
izs_status_t izs_data_add_column(izs_dataset_t dataset, const char *name,
                                 izs_data_type type);
izs_status_t izs_data_add_row(izs_dataset_t dataset, uint64_t *out_row_index);
izs_status_t izs_data_remove_row(izs_dataset_t dataset, uint64_t row_index);

/* Value access */
izs_status_t izs_data_get_value(izs_dataset_t dataset, uint64_t row_index,
                                const char *column, izs_data_value *out_value);
izs_status_t izs_data_set_value(izs_dataset_t dataset, uint64_t row_index,
                                const char *column, const izs_data_value *value);

/* Transformations */
izs_status_t izs_data_filter(izs_dataset_t dataset, const char *expression,
                             izs_data_view_t *out_view);
izs_status_t izs_data_sort(izs_dataset_t dataset, const char *column,
                           uint8_t descending, izs_data_view_t *out_view);
izs_status_t izs_data_group_by(izs_dataset_t dataset, const char *column,
                               izs_data_view_t *out_view);
izs_status_t izs_data_join(izs_dataset_t left, izs_dataset_t right,
                           const char *left_key, const char *right_key,
                           izs_dataset_t *out_dataset);
izs_status_t izs_data_merge(izs_dataset_t destination, izs_dataset_t source);

/* Statistics and analysis */
izs_status_t izs_data_get_statistics(izs_dataset_t dataset, const char *column,
                                     izs_data_statistics *out_statistics);
izs_status_t izs_data_get_mean(izs_dataset_t dataset, const char *column,
                               double *out_mean);
izs_status_t izs_data_get_median(izs_dataset_t dataset, const char *column,
                                 double *out_median);
izs_status_t izs_data_get_variance(izs_dataset_t dataset, const char *column,
                                   double *out_variance);
izs_status_t izs_data_get_stddev(izs_dataset_t dataset, const char *column,
                                 double *out_standard_deviation);
izs_status_t izs_data_get_correlation(izs_dataset_t dataset,
                                      const char *column_a, const char *column_b,
                                      izs_data_correlation *out_correlation);
izs_status_t izs_data_detect_outliers(izs_dataset_t dataset, const char *column,
                                      double threshold, izs_data_buffer *out_items);

/* Import and export. Format identifiers are implementation-defined strings. */
izs_status_t izs_data_export(izs_dataset_t dataset, const char *format,
                             izs_data_buffer *out_buffer);
izs_status_t izs_data_import(const void *data, size_t size, const char *format,
                             izs_dataset_t *out_dataset);

/* Release memory returned through izs_data_buffer. */
void izs_data_buffer_release(izs_data_buffer *buffer);

#ifdef __cplusplus
}
#endif

#endif /* IZS64_DATA_H */
