/*
 * Compatibility wrapper for Apple's private <System/sys/commpage.h>.
 *
 * Open-source dyld includes this private path when building selected tools,
 * but public SDKs only ship <sys/commpage.h>.  Prefer the private header when
 * present and otherwise expose just the commpage addresses used by dyld's
 * public-SDK tool builds.
 */
#ifndef DYLD_COMPAT_SYSTEM_SYS_COMMPAGE_H
#define DYLD_COMPAT_SYSTEM_SYS_COMMPAGE_H

#if __has_include_next(<System/sys/commpage.h>)
  #include_next <System/sys/commpage.h>
#else
  #include <sys/commpage.h>
  #include <stdint.h>

  #ifndef _COMM_PAGE_BASE_ADDRESS
    #if defined(__x86_64__)
      #define _COMM_PAGE_BASE_ADDRESS (0x00007fffffe00000ULL)
    #else
      #define _COMM_PAGE_BASE_ADDRESS (0x0000000fffffc000ULL)
    #endif
  #endif

  #ifndef _COMM_PAGE_CPU_CAPABILITIES64
    #define _COMM_PAGE_CPU_CAPABILITIES64 ((const uint64_t*)(uintptr_t)(_COMM_PAGE_BASE_ADDRESS + 0x010ULL))
  #endif

  #ifndef _COMM_PAGE_CPUFAMILY
    #define _COMM_PAGE_CPUFAMILY (*((const uint32_t*)(uintptr_t)(_COMM_PAGE_BASE_ADDRESS + 0x038ULL)))
  #endif

  #ifndef _COMM_PAGE_DEV_FIRM
    #define _COMM_PAGE_DEV_FIRM ((const uint32_t*)(uintptr_t)(_COMM_PAGE_BASE_ADDRESS + 0x048ULL))
  #endif

  #ifndef _COMM_PAGE_DTRACE_DOF_ENABLED
    #define _COMM_PAGE_DTRACE_DOF_ENABLED ((const uint8_t*)(uintptr_t)(_COMM_PAGE_BASE_ADDRESS + 0x04CULL))
  #endif

  #ifndef _COMM_PAGE_DYLD_FLAGS
    #define _COMM_PAGE_DYLD_FLAGS ((const void*)(uintptr_t)(_COMM_PAGE_BASE_ADDRESS + 0x0F0ULL))
  #endif
#endif

#endif /* DYLD_COMPAT_SYSTEM_SYS_COMMPAGE_H */
