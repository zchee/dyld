/* Public-SDK compatibility shim for Apple's private sys/kdebug_private.h. */
#ifndef DYLD_COMPAT_SYS_KDEBUG_PRIVATE_H
#define DYLD_COMPAT_SYS_KDEBUG_PRIVATE_H

#if __has_include_next(<sys/kdebug_private.h>)
#include_next <sys/kdebug_private.h>
#else

#include <stdbool.h>
#include <stdint.h>
#include <sys/kdebug.h>

#ifdef __cplusplus
extern "C" {
#endif

bool kdebug_is_enabled(uint32_t code);
int kdebug_trace(uint32_t code, uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4);
uint64_t kdebug_trace_string(uint32_t debugid, uint64_t str_id, const char* str);

#ifdef __cplusplus
}
#endif

#ifndef DBG_DYLD_UUID
#define DBG_DYLD_UUID (5)
#endif
#ifndef DBG_DYLD_UUID_MAP_A
#define DBG_DYLD_UUID_MAP_A             (0)
#define DBG_DYLD_UUID_MAP_B             (1)
#define DBG_DYLD_UUID_MAP_32_A          (2)
#define DBG_DYLD_UUID_MAP_32_B          (3)
#define DBG_DYLD_UUID_MAP_32_C          (4)
#define DBG_DYLD_UUID_UNMAP_A           (5)
#define DBG_DYLD_UUID_UNMAP_B           (6)
#define DBG_DYLD_UUID_UNMAP_32_A        (7)
#define DBG_DYLD_UUID_UNMAP_32_B        (8)
#define DBG_DYLD_UUID_UNMAP_32_C        (9)
#define DBG_DYLD_UUID_SHARED_CACHE_A    (10)
#define DBG_DYLD_UUID_SHARED_CACHE_B    (11)
#define DBG_DYLD_UUID_SHARED_CACHE_32_A (12)
#define DBG_DYLD_UUID_SHARED_CACHE_32_B (13)
#define DBG_DYLD_UUID_SHARED_CACHE_32_C (14)
#define DBG_DYLD_AOT_UUID_MAP_A         (15)
#define DBG_DYLD_AOT_UUID_MAP_B         (16)
#endif

#endif /* __has_include_next(<sys/kdebug_private.h>) */

#endif /* DYLD_COMPAT_SYS_KDEBUG_PRIVATE_H */
