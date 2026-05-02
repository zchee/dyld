/* -*- mode: C++; c-basic-offset: 4; tab-width: 4 -*-
 *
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

#ifndef _DYLD_OPEN_SOURCE_SANDBOX_PRIVATE_H_
#define _DYLD_OPEN_SOURCE_SANDBOX_PRIVATE_H_

#if __has_include_next(<sandbox/private.h>)
#include_next <sandbox/private.h>
#else

#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned int sandbox_filter_type;

#ifndef SANDBOX_FILTER_NONE
#define SANDBOX_FILTER_NONE 0x0000U
#endif
#ifndef SANDBOX_FILTER_PATH
#define SANDBOX_FILTER_PATH 0x0001U
#endif
#ifndef SANDBOX_FILTER_SYSCALL_NUMBER
#define SANDBOX_FILTER_SYSCALL_NUMBER 0x0002U
#endif
#ifndef SANDBOX_CHECK_NO_REPORT
#define SANDBOX_CHECK_NO_REPORT 0x40000000U
#endif

static inline int sandbox_check(pid_t pid, const char* operation, sandbox_filter_type filter, ...)
{
    (void)pid;
    (void)operation;
    (void)filter;
    return 0;
}

#ifdef __cplusplus
}
#endif

#endif /* __has_include_next(<sandbox/private.h>) */

#endif /* _DYLD_OPEN_SOURCE_SANDBOX_PRIVATE_H_ */
