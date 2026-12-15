#ifndef IZS64_ADOBE_COLLAB_H
#define IZS64_ADOBE_COLLAB_H

/* SPDX-License-Identifier: GPL-2.0-or-later */
/* IZS64 Adobe Creative Suite API: Creative Cloud-style libraries, reviews, comments, version history, shared sessions, presence and media review workflows. */
/* ABI declarations only. These declarations do not implement Adobe software or its proprietary SDKs. */
#include <stddef.h>
#include <stdint.h>
#include "adobe_base.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t izs_adobe_collab_workspace_t;
typedef uint64_t izs_adobe_collab_share_t;
typedef uint64_t izs_adobe_collab_review_t;
typedef uint64_t izs_adobe_collab_comment_t;
typedef uint64_t izs_adobe_collab_session_t;
typedef uint64_t izs_adobe_collab_participant_t;

izs_status_t izs_adobe_collab_collab_workspace_create(const char* name, izs_adobe_collab_workspace_t* out_workspace);
izs_status_t izs_adobe_collab_collab_workspace_join(const char* invite_token, izs_adobe_collab_workspace_t* out_workspace);
izs_status_t izs_adobe_collab_collab_workspace_leave(izs_adobe_collab_workspace_t workspace);
izs_status_t izs_adobe_collab_collab_share_create(izs_adobe_collab_workspace_t workspace, uint64_t resource_id, uint32_t permission, izs_adobe_collab_share_t* out_share);
izs_status_t izs_adobe_collab_collab_share_revoke(izs_adobe_collab_share_t share);
izs_status_t izs_adobe_collab_collab_review_create(izs_adobe_collab_workspace_t workspace, uint64_t resource_id, izs_adobe_collab_review_t* out_review);
izs_status_t izs_adobe_collab_collab_review_add_comment(izs_adobe_collab_review_t review, int64_t time_or_page, const char* text, izs_adobe_collab_comment_t* out_comment);
izs_status_t izs_adobe_collab_collab_comment_resolve(izs_adobe_collab_comment_t comment, uint32_t resolved);
izs_status_t izs_adobe_collab_collab_comment_set_anchor(izs_adobe_collab_comment_t comment, const izs_data_buffer* anchor);
izs_status_t izs_adobe_collab_collab_version_list(uint64_t resource_id, izs_data_buffer* out_versions);
izs_status_t izs_adobe_collab_collab_version_restore(uint64_t resource_id, uint64_t version_id);
izs_status_t izs_adobe_collab_collab_session_start(izs_adobe_collab_workspace_t workspace, uint64_t resource_id, izs_adobe_collab_session_t* out_session);
izs_status_t izs_adobe_collab_collab_session_end(izs_adobe_collab_session_t session);
izs_status_t izs_adobe_collab_collab_presence_update(izs_adobe_collab_session_t session, uint32_t state, const izs_data_buffer* cursor_or_selection);
izs_status_t izs_adobe_collab_collab_participant_list(izs_adobe_collab_session_t session, izs_data_buffer* out_participants);
izs_status_t izs_adobe_collab_collab_sync_status(izs_adobe_collab_workspace_t workspace, izs_data_buffer* out_status);
izs_status_t izs_adobe_collab_collab_sync_pause(izs_adobe_collab_workspace_t workspace, uint32_t paused);
izs_status_t izs_adobe_collab_collab_audit_export(izs_adobe_collab_workspace_t workspace, const char* path);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* IZS64_ADOBE_COLLAB_H */
