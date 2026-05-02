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

#ifndef _DYLD_OPEN_SOURCE_CORECRYPTO_CCSHA1_H_
#define _DYLD_OPEN_SOURCE_CORECRYPTO_CCSHA1_H_

#if __has_include_next(<corecrypto/ccsha1.h>)
#include_next <corecrypto/ccsha1.h>
#else

#include <corecrypto/ccdigest.h>

#ifndef CCSHA1_OUTPUT_SIZE
#define CCSHA1_OUTPUT_SIZE CC_SHA1_DIGEST_LENGTH
#endif

#ifdef __cplusplus
extern "C" {
#endif

static inline const struct ccdigest_info* ccsha1_di(void)
{
    static const struct ccdigest_info info = { DYLD_CCDIGEST_SHA1, CC_SHA1_DIGEST_LENGTH };
    return &info;
}

#ifdef __cplusplus
}
#endif

#endif /* __has_include_next(<corecrypto/ccsha1.h>) */

#endif /* _DYLD_OPEN_SOURCE_CORECRYPTO_CCSHA1_H_ */
