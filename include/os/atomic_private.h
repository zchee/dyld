/* Public-SDK compatibility shim for Apple's private os/atomic_private.h. */
#ifndef DYLD_COMPAT_OS_ATOMIC_PRIVATE_H
#define DYLD_COMPAT_OS_ATOMIC_PRIVATE_H

#if __has_include_next(<os/atomic_private.h>)
#include_next <os/atomic_private.h>
#else
#include <stdatomic.h>
#if defined(__cplusplus)
#ifdef atomic_is_lock_free
#undef atomic_is_lock_free
#endif
#ifdef atomic_load
#undef atomic_load
#endif
#ifdef atomic_load_explicit
#undef atomic_load_explicit
#endif
#ifdef atomic_store
#undef atomic_store
#endif
#ifdef atomic_store_explicit
#undef atomic_store_explicit
#endif
#ifdef atomic_exchange
#undef atomic_exchange
#endif
#ifdef atomic_exchange_explicit
#undef atomic_exchange_explicit
#endif
#ifdef atomic_compare_exchange_strong
#undef atomic_compare_exchange_strong
#endif
#ifdef atomic_compare_exchange_strong_explicit
#undef atomic_compare_exchange_strong_explicit
#endif
#ifdef atomic_compare_exchange_weak
#undef atomic_compare_exchange_weak
#endif
#ifdef atomic_compare_exchange_weak_explicit
#undef atomic_compare_exchange_weak_explicit
#endif
#endif
#endif

#endif /* DYLD_COMPAT_OS_ATOMIC_PRIVATE_H */
