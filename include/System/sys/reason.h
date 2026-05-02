/* Public-SDK compatibility shim for Apple's private System/sys/reason.h. */
#ifndef DYLD_COMPAT_SYSTEM_SYS_REASON_H
#define DYLD_COMPAT_SYSTEM_SYS_REASON_H

#if __has_include_next(<System/sys/reason.h>)
#include_next <System/sys/reason.h>
#else

#include <stdint.h>

#ifndef OS_REASON_DYLD
#define OS_REASON_DYLD 6
#endif

#ifndef EXIT_REASON_PAYLOAD_MAX_LEN
#define EXIT_REASON_PAYLOAD_MAX_LEN 1024
#endif

#ifndef EXIT_REASON_USER_DESC_MAX_LEN
#define EXIT_REASON_USER_DESC_MAX_LEN 128
#endif

#ifdef __cplusplus
extern "C" {
#endif
void abort_with_payload(uint32_t reason_namespace, uint64_t reason_code, void* payload,
                        uint32_t payload_size, const char* reason_string, uint64_t reason_flags)
    __attribute__((noreturn));
#ifdef __cplusplus
}
#endif

#endif /* __has_include_next(<System/sys/reason.h>) */

#endif /* DYLD_COMPAT_SYSTEM_SYS_REASON_H */
