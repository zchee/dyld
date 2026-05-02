/* Compatibility wrapper for private <System/sys/content_protection.h>. */
#ifndef DYLD_COMPAT_SYSTEM_SYS_CONTENT_PROTECTION_H
#define DYLD_COMPAT_SYSTEM_SYS_CONTENT_PROTECTION_H

#if __has_include_next(<System/sys/content_protection.h>)
  #include_next <System/sys/content_protection.h>
#else
  #ifndef PROTECTION_CLASS_A
    #define PROTECTION_CLASS_A 1
  #endif
  #ifndef PROTECTION_CLASS_B
    #define PROTECTION_CLASS_B 2
  #endif
  #ifndef PROTECTION_CLASS_C
    #define PROTECTION_CLASS_C 3
  #endif
  #ifndef PROTECTION_CLASS_D
    #define PROTECTION_CLASS_D 4
  #endif
  #ifndef PROTECTION_CLASS_F
    #define PROTECTION_CLASS_F 6
  #endif
#endif

#endif /* DYLD_COMPAT_SYSTEM_SYS_CONTENT_PROTECTION_H */
