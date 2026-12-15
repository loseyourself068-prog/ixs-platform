#ifndef IZS64_CAD_H
#define IZS64_CAD_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* CAD CAE geometry and simulation. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_cad_document_create(uint32_t units, izs_cad_document_t* out_document);
izs_status_t izs_cad_document_open(const char* path, uint32_t flags, izs_cad_document_t* out_document);
izs_status_t izs_cad_entity_create(izs_cad_document_t document, uint32_t entity_type, izs_cad_entity_t* out_entity);
izs_status_t izs_cad_entity_get_geometry(izs_cad_entity_t entity, izs_data_buffer* out_geometry);
izs_status_t izs_cad_constraint_add(izs_cad_document_t document, const izs_cad_constraint* constraint);
izs_status_t izs_cad_mesh_generate(izs_cad_document_t document, const izs_cad_mesh_config* config, izs_cad_mesh_t* out_mesh);
izs_status_t izs_cad_simulation_run(izs_cad_document_t document, const izs_cad_simulation_config* config, izs_cad_job_t* out_job);
izs_status_t izs_cad_document_save(izs_cad_document_t document, const char* path, uint32_t flags);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_CAD_H */
