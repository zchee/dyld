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

#ifndef _DYLD_OPEN_SOURCE_SOFTLINKING_WEAKLINKING_H_
#define _DYLD_OPEN_SOURCE_SOFTLINKING_WEAKLINKING_H_

#if __has_include_next(<SoftLinking/WeakLinking.h>)
#include_next <SoftLinking/WeakLinking.h>
#else

/*
 * The Apple-internal WeakLinking.h marks selected imports as weak while also
 * forcing the linker to keep an import entry.  Open-source tool builds only
 * need the macro to be present when those optional paths are compiled out, so
 * keep the fallback intentionally inert instead of changing symbol visibility.
 */
#define WEAK_LINK_FORCE_IMPORT(_symbol)

#endif /* __has_include_next(<SoftLinking/WeakLinking.h>) */

#endif /* _DYLD_OPEN_SOURCE_SOFTLINKING_WEAKLINKING_H_ */
