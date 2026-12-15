#ifndef IZS64_ADOBE_VECTOR_H
#define IZS64_ADOBE_VECTOR_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Vector documents, paths, nodes, shapes, symbols, gradients, patterns, brushes and SVG/PDF interchange. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_vector_document_t;
typedef uint64_t izs_adobe_vector_path_t;
typedef uint64_t izs_adobe_vector_node_t;
typedef uint64_t izs_adobe_vector_shape_t;
typedef uint64_t izs_adobe_vector_gradient_t;
typedef uint64_t izs_adobe_vector_symbol_t;
typedef uint64_t izs_adobe_vector_pattern_t;
typedef uint64_t izs_adobe_vector_brush_t;

izs_status_t izs_adobe_vector_vector_document_create(izs_adobe_vector_document_t* out_document);
izs_status_t izs_adobe_vector_vector_document_open(const char* path, izs_adobe_vector_document_t* out_document);
izs_status_t izs_adobe_vector_vector_document_save(izs_adobe_vector_document_t document, const char* path, uint32_t format);
izs_status_t izs_adobe_vector_vector_document_close(izs_adobe_vector_document_t document);
izs_status_t izs_adobe_vector_vector_document_set_artboard(izs_adobe_vector_document_t document, uint32_t index, const double bounds[4]);
izs_status_t izs_adobe_vector_vector_artboard_create(izs_adobe_vector_document_t document, const double bounds[4], uint32_t* out_index);
izs_status_t izs_adobe_vector_vector_path_create(izs_adobe_vector_document_t document, izs_adobe_vector_path_t* out_path);
izs_status_t izs_adobe_vector_vector_path_move_to(izs_adobe_vector_path_t path, double x, double y);
izs_status_t izs_adobe_vector_vector_path_line_to(izs_adobe_vector_path_t path, double x, double y);
izs_status_t izs_adobe_vector_vector_path_cubic_to(izs_adobe_vector_path_t path, const double points[6]);
izs_status_t izs_adobe_vector_vector_path_close(izs_adobe_vector_path_t path);
izs_status_t izs_adobe_vector_vector_path_boolean(izs_adobe_vector_path_t a, izs_adobe_vector_path_t b, uint32_t operation, izs_adobe_vector_path_t* out_path);
izs_status_t izs_adobe_vector_vector_path_simplify(izs_adobe_vector_path_t path, double tolerance);
izs_status_t izs_adobe_vector_vector_path_transform(izs_adobe_vector_path_t path, const double matrix_3x3[9]);
izs_status_t izs_adobe_vector_vector_path_get_bounds(izs_adobe_vector_path_t path, double out_bounds[4]);
izs_status_t izs_adobe_vector_vector_node_insert(izs_adobe_vector_path_t path, uint32_t index, double x, double y, izs_adobe_vector_node_t* out_node);
izs_status_t izs_adobe_vector_vector_node_set_handles(izs_adobe_vector_node_t node, const double in_handle[2], const double out_handle[2]);
izs_status_t izs_adobe_vector_vector_node_delete(izs_adobe_vector_node_t node);
izs_status_t izs_adobe_vector_vector_shape_create(izs_adobe_vector_document_t document, uint32_t shape_type, const double bounds[4], izs_adobe_vector_shape_t* out_shape);
izs_status_t izs_adobe_vector_vector_shape_set_fill(izs_adobe_vector_shape_t shape, const izs_data_buffer* paint);
izs_status_t izs_adobe_vector_vector_shape_set_stroke(izs_adobe_vector_shape_t shape, const izs_data_buffer* stroke);
izs_status_t izs_adobe_vector_vector_gradient_create(izs_adobe_vector_document_t document, uint32_t gradient_type, izs_adobe_vector_gradient_t* out_gradient);
izs_status_t izs_adobe_vector_vector_gradient_set_stop(izs_adobe_vector_gradient_t gradient, uint32_t index, float offset, const float rgba[4]);
izs_status_t izs_adobe_vector_vector_symbol_create(izs_adobe_vector_document_t document, const char* name, izs_adobe_vector_symbol_t* out_symbol);
izs_status_t izs_adobe_vector_vector_symbol_instance(izs_adobe_vector_symbol_t symbol, izs_adobe_vector_document_t document, izs_adobe_vector_shape_t* out_instance);
izs_status_t izs_adobe_vector_vector_export(izs_adobe_vector_document_t document, const char* path, uint32_t format, const izs_data_buffer* options);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_VECTOR_H */
