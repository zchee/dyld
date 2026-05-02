/* Public-SDK compatibility shim for Apple's private pthread/tsd_private.h. */
#ifndef DYLD_COMPAT_PTHREAD_TSD_PRIVATE_H
#define DYLD_COMPAT_PTHREAD_TSD_PRIVATE_H

#if __has_include_next(<pthread/tsd_private.h>)
#include_next <pthread/tsd_private.h>
#else

#include <pthread.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * The public SDK does not expose static TSD-key initialization.  The open-source
 * build only needs the declaration to compile tools that do not allocate dyld's
 * shared-cache static keys, so this fallback is intentionally a no-op.
 */
static inline int pthread_key_init_np(int key, void (*destructor)(void*))
{
    (void)key;
    (void)destructor;
    return 0;
}

#ifdef __cplusplus
}
#endif

#endif /* __has_include_next(<pthread/tsd_private.h>) */

#endif /* DYLD_COMPAT_PTHREAD_TSD_PRIVATE_H */
