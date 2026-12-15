# IZS64 Adobe Creative Suite API v1 (draft)

## Purpose and scope

This package adds a broad, product-family-neutral API foundation for building native creative, document, video, audio, 3D, web, learning and technical-communication applications on XISS. It is designed to cover workflows represented by Adobe products such as Photoshop, Illustrator, Lightroom, Premiere, After Effects, Audition, InDesign, InCopy, Acrobat, Animate, Character Animator, Media Encoder, Bridge, Dreamweaver, Express, Firefly, Fresco, Substance 3D, Frame.io, Captivate, FrameMaker and RoboHelp. Product coverage is a mapping of capabilities, not a claim of binary or plugin compatibility with Adobe's proprietary applications.

## Architecture principles

- These are IZS64 ABI declarations only. They are not implementations, Adobe SDK replacements, or a promise that existing Adobe binaries will run on XISS.
- Keep rendering, media codecs, color management, databases, font shaping, AI inference, collaboration and document engines in user-space services. The kernel should provide memory isolation, scheduling, IPC, device access control and secure handles.
- All handles are opaque 64-bit values. Services must validate ownership, lifetime, access rights and generation before use.
- Long-running work uses job handles and must support cancellation, progress, bounded resource use and deterministic cleanup.
- Data buffers need explicit ownership, maximum lengths, encoding and lifetime rules in the frozen ABI.
- File importers must be sandboxed, length-bounded and hardened against malformed inputs. Never execute embedded scripts or plugins automatically during document import.
- AI calls require explicit user consent, clear local/cloud processing disclosure, content provenance where available, and policy checks.
- Plugins must be capability-scoped, signed or trust-verified, sandboxed, and denied ambient filesystem/network/device access by default.
- Color workflows must preserve profile metadata and explicitly distinguish display RGB, scene-linear, print CMYK and device-specific spaces.
- Time values in media APIs must be defined by the ABI as rational timebases, not assumed floating-point seconds.

## Product-family mapping

| Adobe product family | Primary IZS64 modules |
|---|---|
| Photoshop, Camera Raw, Lightroom, Fresco | `adobe_image.h`, `adobe_assets.h`, `adobe_ai.h` |
| Illustrator | `adobe_vector.h`, `adobe_image.h`, `adobe_assets.h` |
| Premiere Pro, Premiere Rush, Media Encoder | `adobe_video.h`, `adobe_audio.h`, `adobe_assets.h` |
| After Effects, Animate, Character Animator | `adobe_motion.h`, `adobe_video.h`, `adobe_audio.h` |
| Audition | `adobe_audio.h`, `adobe_video.h` |
| InDesign, InCopy, Express | `adobe_layout.h`, `adobe_vector.h`, `adobe_pdf.h` |
| Acrobat, Scan, PDF services | `adobe_pdf.h`, `adobe_ai.h`, `adobe_assets.h` |
| Substance 3D family | `adobe_3d.h`, `adobe_image.h`, `adobe_assets.h` |
| Bridge, Stock, Fonts, Creative Cloud Libraries | `adobe_assets.h`, `adobe_collab.h` |
| Frame.io, Behance, Portfolio, review workflows | `adobe_collab.h`, `adobe_assets.h`, `adobe_web.h` |
| Dreamweaver and web authoring | `adobe_web.h`, `adobe_assets.h`, `adobe_plugin.h` |
| Firefly and generative creative workflows | `adobe_ai.h`, plus the relevant media module |
| Captivate, Connect and learning content workflows | `adobe_learning.h`, `adobe_video.h`, `adobe_audio.h` |
| FrameMaker, RoboHelp and technical communication | `adobe_technical.h`, `adobe_layout.h`, `adobe_pdf.h` |
| Cross-app extensions and automation | `adobe_plugin.h` |

## Modules and declarations

## adobe_image.h  (33 declarations)

**Scope:** Raster imaging, RAW development, image documents, layers, masks, selections, brushes, filters and export.

- `izs_adobe_image_image_document_create`
- `izs_adobe_image_image_document_open`
- `izs_adobe_image_image_document_save`
- `izs_adobe_image_image_document_close`
- `izs_adobe_image_image_document_get_info`
- `izs_adobe_image_image_document_set_resolution`
- `izs_adobe_image_image_document_set_profile`
- `izs_adobe_image_image_layer_create`
- `izs_adobe_image_image_layer_duplicate`
- `izs_adobe_image_image_layer_delete`
- `izs_adobe_image_image_layer_reorder`
- `izs_adobe_image_image_layer_set_opacity`
- `izs_adobe_image_image_layer_set_blend_mode`
- `izs_adobe_image_image_layer_transform`
- `izs_adobe_image_image_layer_merge_down`
- `izs_adobe_image_image_layer_get_bounds`
- `izs_adobe_image_image_mask_create`
- `izs_adobe_image_image_mask_invert`
- `izs_adobe_image_image_mask_apply`
- `izs_adobe_image_image_mask_set_density`
- `izs_adobe_image_image_selection_create`
- `izs_adobe_image_image_selection_feather`
- `izs_adobe_image_image_selection_invert`
- `izs_adobe_image_image_selection_to_mask`
- `izs_adobe_image_image_brush_create`
- `izs_adobe_image_image_brush_set_dynamics`
- `izs_adobe_image_image_filter_apply`
- `izs_adobe_image_image_filter_preview`
- `izs_adobe_image_image_pixel_buffer_read`
- `izs_adobe_image_image_pixel_buffer_write`
- `izs_adobe_image_image_raw_open`
- `izs_adobe_image_image_raw_develop`
- `izs_adobe_image_image_export`

## adobe_vector.h  (26 declarations)

**Scope:** Vector documents, paths, nodes, shapes, symbols, gradients, patterns, brushes and SVG/PDF interchange.

- `izs_adobe_vector_vector_document_create`
- `izs_adobe_vector_vector_document_open`
- `izs_adobe_vector_vector_document_save`
- `izs_adobe_vector_vector_document_close`
- `izs_adobe_vector_vector_document_set_artboard`
- `izs_adobe_vector_vector_artboard_create`
- `izs_adobe_vector_vector_path_create`
- `izs_adobe_vector_vector_path_move_to`
- `izs_adobe_vector_vector_path_line_to`
- `izs_adobe_vector_vector_path_cubic_to`
- `izs_adobe_vector_vector_path_close`
- `izs_adobe_vector_vector_path_boolean`
- `izs_adobe_vector_vector_path_simplify`
- `izs_adobe_vector_vector_path_transform`
- `izs_adobe_vector_vector_path_get_bounds`
- `izs_adobe_vector_vector_node_insert`
- `izs_adobe_vector_vector_node_set_handles`
- `izs_adobe_vector_vector_node_delete`
- `izs_adobe_vector_vector_shape_create`
- `izs_adobe_vector_vector_shape_set_fill`
- `izs_adobe_vector_vector_shape_set_stroke`
- `izs_adobe_vector_vector_gradient_create`
- `izs_adobe_vector_vector_gradient_set_stop`
- `izs_adobe_vector_vector_symbol_create`
- `izs_adobe_vector_vector_symbol_instance`
- `izs_adobe_vector_vector_export`

## adobe_video.h  (32 declarations)

**Scope:** Non-linear video editing, projects, sequences, tracks, clips, transitions, effects, captions and encoding handoff.

- `izs_adobe_video_video_project_create`
- `izs_adobe_video_video_project_open`
- `izs_adobe_video_video_project_save`
- `izs_adobe_video_video_project_close`
- `izs_adobe_video_video_project_import_media`
- `izs_adobe_video_video_sequence_create`
- `izs_adobe_video_video_sequence_set_color_pipeline`
- `izs_adobe_video_video_sequence_get_duration`
- `izs_adobe_video_video_track_create`
- `izs_adobe_video_video_track_set_mute`
- `izs_adobe_video_video_track_set_lock`
- `izs_adobe_video_video_clip_insert`
- `izs_adobe_video_video_clip_trim`
- `izs_adobe_video_video_clip_move`
- `izs_adobe_video_video_clip_split`
- `izs_adobe_video_video_clip_set_speed`
- `izs_adobe_video_video_clip_set_transform`
- `izs_adobe_video_video_clip_set_audio_gain`
- `izs_adobe_video_video_transition_create`
- `izs_adobe_video_video_transition_attach`
- `izs_adobe_video_video_marker_create`
- `izs_adobe_video_video_marker_delete`
- `izs_adobe_video_video_caption_import`
- `izs_adobe_video_video_caption_export`
- `izs_adobe_video_video_render_preview`
- `izs_adobe_video_video_export_submit`
- `izs_adobe_video_video_export_cancel`
- `izs_adobe_video_video_export_get_progress`
- `izs_adobe_video_video_export_get_report`
- `izs_adobe_video_video_proxy_generate`
- `izs_adobe_video_video_audio_waveform`
- `izs_adobe_video_video_media_probe`

## adobe_audio.h  (27 declarations)

**Scope:** Digital audio workstations, multitrack sessions, waveforms, mixing, routing, effects, automation and loudness analysis.

- `izs_adobe_audio_audio_session_create`
- `izs_adobe_audio_audio_session_open`
- `izs_adobe_audio_audio_session_save`
- `izs_adobe_audio_audio_session_close`
- `izs_adobe_audio_audio_track_create`
- `izs_adobe_audio_audio_track_set_pan`
- `izs_adobe_audio_audio_track_set_gain`
- `izs_adobe_audio_audio_track_set_solo`
- `izs_adobe_audio_audio_track_set_mute`
- `izs_adobe_audio_audio_clip_import`
- `izs_adobe_audio_audio_clip_trim`
- `izs_adobe_audio_audio_clip_move`
- `izs_adobe_audio_audio_clip_split`
- `izs_adobe_audio_audio_bus_create`
- `izs_adobe_audio_audio_bus_route_track`
- `izs_adobe_audio_audio_effect_insert`
- `izs_adobe_audio_audio_effect_set_parameter`
- `izs_adobe_audio_audio_effect_bypass`
- `izs_adobe_audio_audio_automation_create`
- `izs_adobe_audio_audio_automation_add_point`
- `izs_adobe_audio_audio_render_mixdown`
- `izs_adobe_audio_audio_analyze_loudness`
- `izs_adobe_audio_audio_analyze_spectrum`
- `izs_adobe_audio_audio_noise_profile_capture`
- `izs_adobe_audio_audio_noise_reduction_apply`
- `izs_adobe_audio_audio_time_stretch`
- `izs_adobe_audio_audio_pitch_shift`

## adobe_motion.h  (28 declarations)

**Scope:** Compositing, motion graphics, keyframes, expressions, tracking, rotoscoping, character rigs and animation rendering.

- `izs_adobe_motion_motion_composition_create`
- `izs_adobe_motion_motion_composition_open`
- `izs_adobe_motion_motion_composition_save`
- `izs_adobe_motion_motion_composition_close`
- `izs_adobe_motion_motion_layer_create`
- `izs_adobe_motion_motion_layer_duplicate`
- `izs_adobe_motion_motion_layer_set_parent`
- `izs_adobe_motion_motion_layer_set_blend_mode`
- `izs_adobe_motion_motion_layer_set_3d`
- `izs_adobe_motion_motion_property_get`
- `izs_adobe_motion_motion_property_set`
- `izs_adobe_motion_motion_keyframe_add`
- `izs_adobe_motion_motion_keyframe_remove`
- `izs_adobe_motion_motion_keyframe_set_interpolation`
- `izs_adobe_motion_motion_expression_set`
- `izs_adobe_motion_motion_expression_validate`
- `izs_adobe_motion_motion_effect_apply`
- `izs_adobe_motion_motion_mask_create`
- `izs_adobe_motion_motion_mask_set_path`
- `izs_adobe_motion_motion_track_analyze`
- `izs_adobe_motion_motion_track_apply`
- `izs_adobe_motion_motion_roto_brush_refine`
- `izs_adobe_motion_motion_character_rig_create`
- `izs_adobe_motion_motion_character_bind_parameter`
- `izs_adobe_motion_motion_lipsync_analyze`
- `izs_adobe_motion_motion_render_submit`
- `izs_adobe_motion_motion_render_cancel`
- `izs_adobe_motion_motion_render_get_status`

## adobe_layout.h  (27 declarations)

**Scope:** Page layout, editorial publishing, typography, stories, text frames, tables, master pages, books and preflight.

- `izs_adobe_layout_layout_document_create`
- `izs_adobe_layout_layout_document_open`
- `izs_adobe_layout_layout_document_save`
- `izs_adobe_layout_layout_document_close`
- `izs_adobe_layout_layout_page_create`
- `izs_adobe_layout_layout_page_duplicate`
- `izs_adobe_layout_layout_page_delete`
- `izs_adobe_layout_layout_page_set_margins`
- `izs_adobe_layout_layout_spread_create`
- `izs_adobe_layout_layout_master_create`
- `izs_adobe_layout_layout_master_apply`
- `izs_adobe_layout_layout_frame_create`
- `izs_adobe_layout_layout_frame_link`
- `izs_adobe_layout_layout_frame_set_inset`
- `izs_adobe_layout_layout_story_create`
- `izs_adobe_layout_layout_story_set_text`
- `izs_adobe_layout_layout_story_get_text`
- `izs_adobe_layout_layout_story_apply_style`
- `izs_adobe_layout_layout_style_create`
- `izs_adobe_layout_layout_style_set_property`
- `izs_adobe_layout_layout_table_create`
- `izs_adobe_layout_layout_table_merge_cells`
- `izs_adobe_layout_layout_book_create`
- `izs_adobe_layout_layout_book_add_document`
- `izs_adobe_layout_layout_preflight_run`
- `izs_adobe_layout_layout_preflight_get_report`
- `izs_adobe_layout_layout_export_pdf`

## adobe_pdf.h  (30 declarations)

**Scope:** PDF parsing, rendering, editing, page trees, forms, annotations, OCR handoff, accessibility and digital-signature workflows.

- `izs_adobe_pdf_pdf_document_open`
- `izs_adobe_pdf_pdf_document_create`
- `izs_adobe_pdf_pdf_document_save`
- `izs_adobe_pdf_pdf_document_close`
- `izs_adobe_pdf_pdf_document_get_metadata`
- `izs_adobe_pdf_pdf_document_set_metadata`
- `izs_adobe_pdf_pdf_document_validate`
- `izs_adobe_pdf_pdf_page_count`
- `izs_adobe_pdf_pdf_page_insert`
- `izs_adobe_pdf_pdf_page_delete`
- `izs_adobe_pdf_pdf_page_reorder`
- `izs_adobe_pdf_pdf_page_rotate`
- `izs_adobe_pdf_pdf_page_render`
- `izs_adobe_pdf_pdf_page_extract_text`
- `izs_adobe_pdf_pdf_page_add_watermark`
- `izs_adobe_pdf_pdf_object_import`
- `izs_adobe_pdf_pdf_annotation_create`
- `izs_adobe_pdf_pdf_annotation_set_contents`
- `izs_adobe_pdf_pdf_form_field_create`
- `izs_adobe_pdf_pdf_form_field_set_value`
- `izs_adobe_pdf_pdf_form_flatten`
- `izs_adobe_pdf_pdf_signature_prepare`
- `izs_adobe_pdf_pdf_signature_verify`
- `izs_adobe_pdf_pdf_ocr_submit`
- `izs_adobe_pdf_pdf_accessibility_check`
- `izs_adobe_pdf_pdf_accessibility_set_alt_text`
- `izs_adobe_pdf_pdf_export_images`
- `izs_adobe_pdf_pdf_redaction_apply`
- `izs_adobe_pdf_pdf_document_encrypt`
- `izs_adobe_pdf_pdf_document_decrypt_authorized`

## adobe_3d.h  (24 declarations)

**Scope:** 3D scene graphs, meshes, UVs, materials, texture baking, procedural nodes, cameras, lighting and rendering.

- `izs_adobe_3d_3d_scene_create`
- `izs_adobe_3d_3d_scene_open`
- `izs_adobe_3d_3d_scene_save`
- `izs_adobe_3d_3d_scene_close`
- `izs_adobe_3d_3d_node_create`
- `izs_adobe_3d_3d_node_set_transform`
- `izs_adobe_3d_3d_node_set_parent`
- `izs_adobe_3d_3d_mesh_create`
- `izs_adobe_3d_3d_mesh_set_vertices`
- `izs_adobe_3d_3d_mesh_set_indices`
- `izs_adobe_3d_3d_mesh_recalculate_normals`
- `izs_adobe_3d_3d_mesh_uv_unwrap`
- `izs_adobe_3d_3d_material_create`
- `izs_adobe_3d_3d_material_set_parameter`
- `izs_adobe_3d_3d_texture_import`
- `izs_adobe_3d_3d_texture_bake`
- `izs_adobe_3d_3d_camera_create`
- `izs_adobe_3d_3d_camera_set_projection`
- `izs_adobe_3d_3d_light_create`
- `izs_adobe_3d_3d_render_submit`
- `izs_adobe_3d_3d_render_cancel`
- `izs_adobe_3d_3d_render_get_progress`
- `izs_adobe_3d_3d_substance_graph_evaluate`
- `izs_adobe_3d_3d_asset_convert`

## adobe_ai.h  (18 declarations)

**Scope:** Creative AI service contracts for model discovery, generation jobs, inpainting, upscaling, vectorization, provenance and safety review.

- `izs_adobe_ai_ai_model_list`
- `izs_adobe_ai_ai_model_get_info`
- `izs_adobe_ai_ai_job_submit`
- `izs_adobe_ai_ai_job_cancel`
- `izs_adobe_ai_ai_job_get_status`
- `izs_adobe_ai_ai_job_get_result`
- `izs_adobe_ai_ai_image_inpaint`
- `izs_adobe_ai_ai_image_outpaint`
- `izs_adobe_ai_ai_image_upscale`
- `izs_adobe_ai_ai_vector_generate`
- `izs_adobe_ai_ai_video_generate`
- `izs_adobe_ai_ai_audio_generate`
- `izs_adobe_ai_ai_content_credentials_attach`
- `izs_adobe_ai_ai_content_credentials_verify`
- `izs_adobe_ai_ai_safety_review`
- `izs_adobe_ai_ai_safety_review_get_report`
- `izs_adobe_ai_ai_model_set_privacy_policy`
- `izs_adobe_ai_ai_result_export`

## adobe_assets.h  (23 declarations)

**Scope:** Creative asset management, metadata, search, fonts, stock licensing references, libraries, presets and batch processing.

- `izs_adobe_assets_asset_library_open`
- `izs_adobe_assets_asset_library_create`
- `izs_adobe_assets_asset_library_close`
- `izs_adobe_assets_asset_import`
- `izs_adobe_assets_asset_export`
- `izs_adobe_assets_asset_get_metadata`
- `izs_adobe_assets_asset_set_metadata`
- `izs_adobe_assets_asset_generate_thumbnail`
- `izs_adobe_assets_asset_search`
- `izs_adobe_assets_asset_collection_create`
- `izs_adobe_assets_asset_collection_add`
- `izs_adobe_assets_asset_collection_remove`
- `izs_adobe_assets_asset_version_create`
- `izs_adobe_assets_asset_version_restore`
- `izs_adobe_assets_font_catalog_search`
- `izs_adobe_assets_font_get_info`
- `izs_adobe_assets_font_activate`
- `izs_adobe_assets_font_deactivate`
- `izs_adobe_assets_font_shape_text`
- `izs_adobe_assets_preset_catalog_list`
- `izs_adobe_assets_preset_apply`
- `izs_adobe_assets_stock_license_record`
- `izs_adobe_assets_asset_batch_convert`

## adobe_collab.h  (18 declarations)

**Scope:** Creative Cloud-style libraries, reviews, comments, version history, shared sessions, presence and media review workflows.

- `izs_adobe_collab_collab_workspace_create`
- `izs_adobe_collab_collab_workspace_join`
- `izs_adobe_collab_collab_workspace_leave`
- `izs_adobe_collab_collab_share_create`
- `izs_adobe_collab_collab_share_revoke`
- `izs_adobe_collab_collab_review_create`
- `izs_adobe_collab_collab_review_add_comment`
- `izs_adobe_collab_collab_comment_resolve`
- `izs_adobe_collab_collab_comment_set_anchor`
- `izs_adobe_collab_collab_version_list`
- `izs_adobe_collab_collab_version_restore`
- `izs_adobe_collab_collab_session_start`
- `izs_adobe_collab_collab_session_end`
- `izs_adobe_collab_collab_presence_update`
- `izs_adobe_collab_collab_participant_list`
- `izs_adobe_collab_collab_sync_status`
- `izs_adobe_collab_collab_sync_pause`
- `izs_adobe_collab_collab_audit_export`

## adobe_web.h  (16 declarations)

**Scope:** Web and experience authoring: site projects, HTML/CSS/JS resources, live preview, accessibility checks, deployment and forms.

- `izs_adobe_web_web_site_create`
- `izs_adobe_web_web_site_open`
- `izs_adobe_web_web_site_save`
- `izs_adobe_web_web_page_create`
- `izs_adobe_web_web_page_set_title`
- `izs_adobe_web_web_resource_add`
- `izs_adobe_web_web_resource_set_content`
- `izs_adobe_web_web_preview_start`
- `izs_adobe_web_web_preview_stop`
- `izs_adobe_web_web_accessibility_audit`
- `izs_adobe_web_web_performance_audit`
- `izs_adobe_web_web_form_create`
- `izs_adobe_web_web_form_add_field`
- `izs_adobe_web_web_site_build`
- `izs_adobe_web_web_site_publish`
- `izs_adobe_web_web_publish_cancel`

## adobe_learning.h  (16 declarations)

**Scope:** Digital learning content authoring, slide-based courses, interactions, quizzes, accessibility, packaging and LMS integration.

- `izs_adobe_learning_learning_course_create`
- `izs_adobe_learning_learning_course_open`
- `izs_adobe_learning_learning_course_save`
- `izs_adobe_learning_learning_lesson_create`
- `izs_adobe_learning_learning_slide_create`
- `izs_adobe_learning_learning_slide_add_media`
- `izs_adobe_learning_learning_interaction_create`
- `izs_adobe_learning_learning_quiz_create`
- `izs_adobe_learning_learning_question_add`
- `izs_adobe_learning_learning_question_add_choice`
- `izs_adobe_learning_learning_course_set_accessibility`
- `izs_adobe_learning_learning_course_preview`
- `izs_adobe_learning_learning_package_export`
- `izs_adobe_learning_learning_package_validate`
- `izs_adobe_learning_learning_lms_publish`
- `izs_adobe_learning_learning_analytics_get`

## adobe_technical.h  (14 declarations)

**Scope:** Technical communication, structured authoring, topic maps, reusable content, help systems and controlled output generation.

- `izs_adobe_technical_technical_publication_create`
- `izs_adobe_technical_technical_topic_create`
- `izs_adobe_technical_technical_topic_import`
- `izs_adobe_technical_technical_topic_set_content`
- `izs_adobe_technical_technical_map_create`
- `izs_adobe_technical_technical_map_add_topic`
- `izs_adobe_technical_technical_map_validate`
- `izs_adobe_technical_technical_component_reuse`
- `izs_adobe_technical_technical_component_set_version`
- `izs_adobe_technical_technical_output_generate`
- `izs_adobe_technical_technical_output_get_status`
- `izs_adobe_technical_technical_link_check`
- `izs_adobe_technical_technical_localization_export`
- `izs_adobe_technical_technical_localization_import`

## adobe_plugin.h  (20 declarations)

**Scope:** Cross-application extension contracts: plugin manifests, capability permissions, commands, panels, menus, events, scripting and host discovery.

- `izs_adobe_plugin_plugin_host_query`
- `izs_adobe_plugin_plugin_manifest_validate`
- `izs_adobe_plugin_plugin_register`
- `izs_adobe_plugin_plugin_unregister`
- `izs_adobe_plugin_plugin_request_capabilities`
- `izs_adobe_plugin_plugin_revoke_capability`
- `izs_adobe_plugin_plugin_command_register`
- `izs_adobe_plugin_plugin_command_invoke`
- `izs_adobe_plugin_plugin_panel_register`
- `izs_adobe_plugin_plugin_panel_set_state`
- `izs_adobe_plugin_plugin_menu_add_item`
- `izs_adobe_plugin_plugin_event_subscribe`
- `izs_adobe_plugin_plugin_event_unsubscribe`
- `izs_adobe_plugin_plugin_script_context_create`
- `izs_adobe_plugin_plugin_script_execute`
- `izs_adobe_plugin_plugin_script_cancel`
- `izs_adobe_plugin_plugin_storage_get`
- `izs_adobe_plugin_plugin_storage_set`
- `izs_adobe_plugin_plugin_storage_clear`
- `izs_adobe_plugin_plugin_audit_get`

## Count and validation

- New Adobe-family API function declarations: **352**.
- New module headers: **15**, plus `adobe.h` umbrella.
- Existing IZS64 API declarations carried forward from CV/Publisher/Access v3: **734** (not reimplemented here).
- Combined declared API function count: **1086**.
- This count measures declarations only, not implemented functions or supported Adobe applications.

## Not included yet

The following require separate specifications and implementations: native rendering engines, codecs and codec licensing, GPU backends, ICC color-management engine, font shaping engine, PDF conformance engine, 3D renderer, AI models/inference providers, cloud services, plugin sandbox/runtime, project file compatibility, and the IXS-Runner/kernel integration. Adobe project formats and proprietary plugin ABIs are not reverse-engineered or claimed compatible.

## ABI freeze checklist

Before implementation or ABI freeze, define stable numeric enum values, error-code ranges, structure sizes and versioning, endianness, alignment, buffer ownership, thread safety, cancellation races, async completion, handle invalidation, permission IDs, resource quotas, timebase representation, color-space identifiers, codec capability negotiation, and service version negotiation.

License: GPL-2.0-or-later.
