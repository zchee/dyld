/*
 * Copyright (c) 2026 Apple Inc. All rights reserved.
 *
 * @APPLE_LICENSE_HEADER_START@
 *
 * This file contains Original Code and/or Modifications of Original Code
 * as defined in and that are subject to the Apple Public Source License
 * Version 2.0 (the 'License'). You may not use this file except in
 * compliance with the License. Please obtain a copy of the License at
 * http://www.opensource.apple.com/apsl/ and read it before using this
 * file.
 *
 * The Original Code and all software distributed under the License are
 * distributed on an 'AS IS' basis, WITHOUT WARRANTY OF ANY KIND, EITHER
 * EXPRESS OR IMPLIED, AND APPLE HEREBY DISCLAIMS ALL SUCH WARRANTIES,
 * INCLUDING WITHOUT LIMITATION, ANY WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE, QUIET ENJOYMENT OR NON-INFRINGEMENT.
 * Please see the License for the specific language governing rights and
 * limitations under the License.
 *
 * @APPLE_LICENSE_HEADER_END@
 */

#ifndef _MACH_O_DYLD_AVAILABILITY_H_
#define _MACH_O_DYLD_AVAILABILITY_H_

#include <Availability.h>
#include <TargetConditionals.h>

#ifndef TARGET_OS_EXCLAVEKIT
#define TARGET_OS_EXCLAVEKIT 0
#endif

/*
 * Older/internal dyld sources still use the historical PLATFORM_IOSMAC
 * spelling.  Public SDKs expose the same Mach-O platform as
 * PLATFORM_MACCATALYST.
 */
#ifndef PLATFORM_IOSMAC
  #ifdef PLATFORM_MACCATALYST
    #define PLATFORM_IOSMAC PLATFORM_MACCATALYST
  #else
    #define PLATFORM_IOSMAC 6
  #endif
#endif

/*
 * The open-source dyld headers carry annotations for Apple-internal
 * platforms.  Public SDK AvailabilityInternal.h may not define those
 * platform helper macros, even though clang accepts the availability
 * platform spelling.  Provide guarded definitions so the annotations keep
 * compiling with public SDKs and defer to the SDK whenever it supplies them.
 */
#ifndef __API_AVAILABLE_PLATFORM_bridgeos
#define __API_AVAILABLE_PLATFORM_bridgeos(x) bridgeos,introduced=x
#endif

#ifndef __API_DEPRECATED_PLATFORM_bridgeos
#define __API_DEPRECATED_PLATFORM_bridgeos(x,y) bridgeos,introduced=x,deprecated=y
#endif

#ifndef __API_OBSOLETED_PLATFORM_bridgeos
#define __API_OBSOLETED_PLATFORM_bridgeos(x,y,z) bridgeos,introduced=x,deprecated=y,obsoleted=z
#endif

#ifndef __API_UNAVAILABLE_PLATFORM_bridgeos
#define __API_UNAVAILABLE_PLATFORM_bridgeos bridgeos,unavailable
#endif

#ifndef DYLD_EXCLAVEKIT_UNAVAILABLE
#define DYLD_EXCLAVEKIT_UNAVAILABLE
#endif

#endif /* _MACH_O_DYLD_AVAILABILITY_H_ */
