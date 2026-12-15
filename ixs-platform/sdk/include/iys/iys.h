#ifndef IYS_H
#define IYS_H
/* IYS v1 single-file application container identifiers. SPDX-License-Identifier: GPL-2.0-or-later */
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define IYS_FORMAT_VERSION 1u
#define IYS_APPLICATION_EXTENSION ".iys"
#define IYS_MAGIC "IYSAPP1\0"
typedef enum iys_architecture { IYS_ARCH_UNKNOWN=0,IYS_ARCH_X86_64=1,IYS_ARCH_ARM32=2,IYS_ARCH_ARM64=3,IYS_ARCH_RISCV32=4,IYS_ARCH_RISCV64=5 } iys_architecture;
typedef enum iys_section_kind { IYS_SECTION_CODE=1,IYS_SECTION_RESOURCES=2,IYS_SECTION_METADATA=3,IYS_SECTION_ARCH_SLICE=4,IYS_SECTION_DEPENDENCY_MANIFEST=5,IYS_SECTION_SIGNATURE=6 } iys_section_kind;
typedef struct iys_file_info { uint32_t struct_size,format_version,flags,architecture_count; uint64_t section_count,total_payload_size; } iys_file_info;
#ifdef __cplusplus
}
#endif
#endif
