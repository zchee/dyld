/* Public-SDK compatibility shim for Apple's private os/atomic_private.h. */
#ifndef DYLD_COMPAT_OS_ATOMIC_PRIVATE_H
#define DYLD_COMPAT_OS_ATOMIC_PRIVATE_H

#if __has_include_next(<os/atomic_private.h>)
#include_next <os/atomic_private.h>
#else
#include <stdatomic.h>
#endif

#endif /* DYLD_COMPAT_OS_ATOMIC_PRIVATE_H */
