/*
 * Compatibility wrapper for Apple's private
 * <System/machine/cpu_capabilities.h>.
 */
#ifndef DYLD_COMPAT_SYSTEM_MACHINE_CPU_CAPABILITIES_H
#define DYLD_COMPAT_SYSTEM_MACHINE_CPU_CAPABILITIES_H

#if __has_include_next(<System/machine/cpu_capabilities.h>)
  #include_next <System/machine/cpu_capabilities.h>
#else
  #include <System/sys/commpage.h>
  #include <stdint.h>

  #ifndef kHasSSE4_1
    #define kHasSSE4_1   (1ULL << 0)
  #endif
  #ifndef kHasFMA
    #define kHasFMA      (1ULL << 1)
  #endif
  #ifndef kHasAVX1_0
    #define kHasAVX1_0   (1ULL << 2)
  #endif
  #ifndef kHasAVX2_0
    #define kHasAVX2_0   (1ULL << 3)
  #endif
  #ifndef kHasAVX512F
    #define kHasAVX512F  (1ULL << 4)
  #endif
  #ifndef kHasAVX512BW
    #define kHasAVX512BW (1ULL << 5)
  #endif
  #ifndef kHasBMI1
    #define kHasBMI1     (1ULL << 6)
  #endif

  #ifndef CPUFAMILY_INTEL_HASWELL
    #define CPUFAMILY_INTEL_HASWELL 0x78ea4fbc
  #endif
#endif

#endif /* DYLD_COMPAT_SYSTEM_MACHINE_CPU_CAPABILITIES_H */
