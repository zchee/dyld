/*
 * Public-SDK compatibility shim for Apple's private os/lock_private.h.
 * Uses the SDK private header when present, otherwise maps the subset used by
 * dyld's open-source build to public os/lock primitives.
 */
#ifndef DYLD_COMPAT_OS_LOCK_PRIVATE_H
#define DYLD_COMPAT_OS_LOCK_PRIVATE_H

#if __has_include_next(<os/lock_private.h>)
#include_next <os/lock_private.h>
#else

#include <os/lock.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uintptr_t os_unfair_lock_options_t;
#ifndef OS_UNFAIR_LOCK_NONE
#define OS_UNFAIR_LOCK_NONE ((os_unfair_lock_options_t)0)
#endif

typedef struct os_unfair_recursive_lock_s {
    os_unfair_lock lock;
} os_unfair_recursive_lock;

typedef os_unfair_recursive_lock* os_unfair_recursive_lock_t;

#ifndef OS_UNFAIR_RECURSIVE_LOCK_INIT
#define OS_UNFAIR_RECURSIVE_LOCK_INIT { OS_UNFAIR_LOCK_INIT }
#endif

static inline void os_unfair_lock_lock_with_options(os_unfair_lock_t lock, os_unfair_lock_options_t options)
{
    (void)options;
    os_unfair_lock_lock(lock);
}

static inline void os_unfair_recursive_lock_lock_with_options(os_unfair_recursive_lock_t lock, os_unfair_lock_options_t options)
{
    (void)options;
    os_unfair_lock_lock(&lock->lock);
}

static inline void os_unfair_recursive_lock_unlock(os_unfair_recursive_lock_t lock)
{
    os_unfair_lock_unlock(&lock->lock);
}

static inline void os_unfair_recursive_lock_unlock_forked_child(os_unfair_recursive_lock_t lock)
{
    os_unfair_lock_unlock(&lock->lock);
}

#ifdef __cplusplus
}
#endif

#endif /* __has_include_next(<os/lock_private.h>) */

#endif /* DYLD_COMPAT_OS_LOCK_PRIVATE_H */
