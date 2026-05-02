/* Alias System/sys/fsgetpath.h to public SDK declarations when needed. */
#ifndef DYLD_COMPAT_SYSTEM_SYS_FSGETPATH_H
#define DYLD_COMPAT_SYSTEM_SYS_FSGETPATH_H

#if __has_include_next(<System/sys/fsgetpath.h>)
#include_next <System/sys/fsgetpath.h>
#else
#include <errno.h>
#include <sys/fsgetpath.h>
#include <sys/mount.h>
#include <sys/syscall.h>
#include <unistd.h>

#if __has_include(<sys/_types/_fsobj_id_t.h>)
#include <sys/_types/_fsobj_id_t.h>
#endif

#if defined(SYS_openbyid_np) && defined(__APPLE__)
static inline int openbyid_np(const fsid_t* fsid, const fsobj_id_t* objid, int flags)
{
    return (int)syscall(SYS_openbyid_np, fsid, objid, flags);
}
#else
static inline int openbyid_np(const fsid_t* fsid, const fsobj_id_t* objid, int flags)
{
    (void)fsid;
    (void)objid;
    (void)flags;
    errno = ENOTSUP;
    return -1;
}
#endif
#endif

#endif /* DYLD_COMPAT_SYSTEM_SYS_FSGETPATH_H */
