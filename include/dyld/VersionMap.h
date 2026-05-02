/*
 * Public-SDK compatibility shim for the generated private dyld/VersionMap.h.
 * Internal SDKs provide a complete release-to-version-set table.  Public SDK
 * tool builds only need a well-formed table definition so code can compile.
 */
#ifndef DYLD_COMPAT_DYLD_VERSION_MAP_H
#define DYLD_COMPAT_DYLD_VERSION_MAP_H

#if __has_include_next(<dyld/VersionMap.h>)
#include_next <dyld/VersionMap.h>
#else

#include <stdint.h>

namespace dyld3 {

struct VersionSetEntry
{
    uint32_t set;
    uint32_t macos;
    uint32_t ios;
    uint32_t watchos;
    uint32_t tvos;
    uint32_t bridgeos;
    uint32_t visionos;
};

static constexpr VersionSetEntry sVersionMap[] = {
    { 0, 0, 0, 0, 0, 0, 0 },
};

} // namespace dyld3

#endif /* __has_include_next(<dyld/VersionMap.h>) */

#endif /* DYLD_COMPAT_DYLD_VERSION_MAP_H */
