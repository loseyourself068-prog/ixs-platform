# IZS64 Data Analytics API

## Function groups

### Dataset and schema
- `izs_data_create_dataset`
- `izs_data_destroy_dataset`
- `izs_data_add_column`
- `izs_data_add_row`
- `izs_data_remove_row`

### Value access
- `izs_data_get_value`
- `izs_data_set_value`

### Transformations
- `izs_data_filter`
- `izs_data_sort`
- `izs_data_group_by`
- `izs_data_join`
- `izs_data_merge`

### Statistics and analysis
- `izs_data_get_statistics`
- `izs_data_get_mean`
- `izs_data_get_median`
- `izs_data_get_variance`
- `izs_data_get_stddev`
- `izs_data_get_correlation`
- `izs_data_detect_outliers`

### Import and export
- `izs_data_export`
- `izs_data_import`
- `izs_data_buffer_release` (supporting ownership function)

## Design requirements before implementation

1. Define stable error codes for invalid handles, invalid columns, type mismatch,
   malformed expressions, unsupported formats, and allocation failures.
2. Specify whether statistics use population or sample variance. The eventual
   implementation must document the selected convention.
3. Define sorting behavior for nulls, NaN values, and equal keys.
4. Define join types and duplicate-key behavior; the current declaration is a
   minimal contract and may need an options structure before ABI freeze.
5. Define an allow-listed, non-evaluating filter grammar. Never execute arbitrary
   code supplied as a filter expression.
6. Specify buffer allocation, alignment, maximum sizes, and release behavior.
7. Add cancellation and progress reporting for operations that may be long-running.
8. Add conformance tests for empty datasets, large inputs, malformed values,
   encoding errors, and deterministic results.

These are API proposals, not implemented runtime capabilities.
