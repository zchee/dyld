/* Compatibility wrapper for private <System/sys/mman.h>. */
#ifndef DYLD_COMPAT_SYSTEM_SYS_MMAN_H
#define DYLD_COMPAT_SYSTEM_SYS_MMAN_H

#if __has_include_next(<System/sys/mman.h>)
  #include_next <System/sys/mman.h>
#else
  #include <sys/mman.h>
#endif

#endif /* DYLD_COMPAT_SYSTEM_SYS_MMAN_H */
