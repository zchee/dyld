/* Public-SDK compatibility shim for Apple's private System/atexit.h. */
#ifndef DYLD_COMPAT_SYSTEM_ATEXIT_H
#define DYLD_COMPAT_SYSTEM_ATEXIT_H

#if __has_include_next(<System/atexit.h>)
#include_next <System/atexit.h>
#else

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __cxa_range_t {
    const void* addr;
    uintptr_t length;
} __cxa_range_t;

void __cxa_finalize_ranges(const __cxa_range_t ranges[], unsigned int count);

#ifdef __cplusplus
}
#endif

#endif /* __has_include_next(<System/atexit.h>) */

#endif /* DYLD_COMPAT_SYSTEM_ATEXIT_H */
