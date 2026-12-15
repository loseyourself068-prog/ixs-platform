#ifndef ICZ_H
#define ICZ_H
/* ICZ v1 public format identifiers. SPDX-License-Identifier: GPL-2.0-or-later */
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define ICZ_FORMAT_VERSION 1u
#define ICZ_CHUNK_SIZE 65536u
#define ICZ_MAGIC "ICZPKG1\0"
typedef enum icz_mode { ICZ_MODE_LUFC=1, ICZ_MODE_NCOM=2 } icz_mode;
typedef enum icz_entry_kind { ICZ_ENTRY_FILE=1, ICZ_ENTRY_DIRECTORY=2, ICZ_ENTRY_SHARED_BLOCK=3, ICZ_ENTRY_REFERENCE=4 } icz_entry_kind;
typedef struct icz_package_info { uint32_t struct_size,format_version; icz_mode mode; uint32_t flags; uint64_t entry_count,uncompressed_size,stored_size; } icz_package_info;
typedef struct icz_entry_info { uint32_t struct_size; icz_entry_kind kind; uint64_t uncompressed_size,stored_size; uint8_t content_hash[32]; } icz_entry_info;
#ifdef __cplusplus
}
#endif
#endif
