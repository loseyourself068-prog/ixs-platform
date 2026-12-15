#ifndef IZS64_ADOBE_3D_H
#define IZS64_ADOBE_3D_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: 3D scene graphs, meshes, UVs, materials, texture baking, procedural nodes, cameras, lighting and rendering. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_3d_scene_t;
typedef uint64_t izs_adobe_3d_node_t;
typedef uint64_t izs_adobe_3d_mesh_t;
typedef uint64_t izs_adobe_3d_material_t;
typedef uint64_t izs_adobe_3d_texture_t;
typedef uint64_t izs_adobe_3d_camera_t;
typedef uint64_t izs_adobe_3d_light_t;
typedef uint64_t izs_adobe_3d_render_job_t;


izs_status_t izs_adobe_3d_3d_scene_create(izs_adobe_3d_scene_t* out_scene);
izs_status_t izs_adobe_3d_3d_scene_open(const char* path, izs_adobe_3d_scene_t* out_scene);
izs_status_t izs_adobe_3d_3d_scene_save(izs_adobe_3d_scene_t scene, const char* path, uint32_t format);
izs_status_t izs_adobe_3d_3d_scene_close(izs_adobe_3d_scene_t scene);
izs_status_t izs_adobe_3d_3d_node_create(izs_adobe_3d_scene_t scene, uint32_t node_type, izs_adobe_3d_node_t* out_node);
izs_status_t izs_adobe_3d_3d_node_set_transform(izs_adobe_3d_node_t node, const double matrix_4x4[16]);
izs_status_t izs_adobe_3d_3d_node_set_parent(izs_adobe_3d_node_t node, izs_adobe_3d_node_t parent);
izs_status_t izs_adobe_3d_3d_mesh_create(izs_adobe_3d_scene_t scene, izs_adobe_3d_mesh_t* out_mesh);
izs_status_t izs_adobe_3d_3d_mesh_set_vertices(izs_adobe_3d_mesh_t mesh, const izs_data_buffer* vertices);
izs_status_t izs_adobe_3d_3d_mesh_set_indices(izs_adobe_3d_mesh_t mesh, const izs_data_buffer* indices);
izs_status_t izs_adobe_3d_3d_mesh_recalculate_normals(izs_adobe_3d_mesh_t mesh);
izs_status_t izs_adobe_3d_3d_mesh_uv_unwrap(izs_adobe_3d_mesh_t mesh, uint32_t algorithm, izs_adobe_job_t* out_job);
izs_status_t izs_adobe_3d_3d_material_create(izs_adobe_3d_scene_t scene, izs_adobe_3d_material_t* out_material);
izs_status_t izs_adobe_3d_3d_material_set_parameter(izs_adobe_3d_material_t material, const char* parameter, const izs_data_buffer* value);
izs_status_t izs_adobe_3d_3d_texture_import(izs_adobe_3d_scene_t scene, const char* path, izs_adobe_3d_texture_t* out_texture);
izs_status_t izs_adobe_3d_3d_texture_bake(izs_adobe_3d_mesh_t mesh, izs_adobe_3d_material_t material, uint32_t map_type, uint32_t resolution, izs_adobe_job_t* out_job);
izs_status_t izs_adobe_3d_3d_camera_create(izs_adobe_3d_scene_t scene, izs_adobe_3d_camera_t* out_camera);
izs_status_t izs_adobe_3d_3d_camera_set_projection(izs_adobe_3d_camera_t camera, uint32_t projection, double fov_or_ortho);
izs_status_t izs_adobe_3d_3d_light_create(izs_adobe_3d_scene_t scene, uint32_t light_type, izs_adobe_3d_light_t* out_light);
izs_status_t izs_adobe_3d_3d_render_submit(izs_adobe_3d_scene_t scene, const izs_data_buffer* settings, const char* output_path, izs_adobe_3d_render_job_t* out_job);
izs_status_t izs_adobe_3d_3d_render_cancel(izs_adobe_3d_render_job_t job);
izs_status_t izs_adobe_3d_3d_render_get_progress(izs_adobe_3d_render_job_t job, uint32_t* out_percent);
izs_status_t izs_adobe_3d_3d_substance_graph_evaluate(uint64_t graph_id, const izs_data_buffer* inputs, izs_data_buffer* out_outputs);
izs_status_t izs_adobe_3d_3d_asset_convert(const char* input_path, const char* output_path, uint32_t target_format);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_3D_H */
