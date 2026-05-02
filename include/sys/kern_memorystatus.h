/* Public-SDK compatibility shim for Apple's private sys/kern_memorystatus.h. */
#ifndef DYLD_COMPAT_SYS_KERN_MEMORYSTATUS_H
#define DYLD_COMPAT_SYS_KERN_MEMORYSTATUS_H

#if __has_include_next(<sys/kern_memorystatus.h>)
#include_next <sys/kern_memorystatus.h>
#else

#include <stdint.h>
#include <sys/types.h>

#ifndef MEMORYSTATUS_CMD_INCREASE_JETSAM_TASK_LIMIT
#define MEMORYSTATUS_CMD_INCREASE_JETSAM_TASK_LIMIT 5
#endif

#ifdef __cplusplus
extern "C" {
#endif
int memorystatus_control(uint32_t command, int32_t pid, uint32_t flags, void* buffer, size_t buffersize);
#ifdef __cplusplus
}
#endif

#endif /* __has_include_next(<sys/kern_memorystatus.h>) */

#endif /* DYLD_COMPAT_SYS_KERN_MEMORYSTATUS_H */
