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

#ifndef _DYLD_OPEN_SOURCE_COMMONDIGESTSPI_H_
#define _DYLD_OPEN_SOURCE_COMMONDIGESTSPI_H_

#if __has_include_next(<CommonCrypto/CommonDigestSPI.h>)
#include_next <CommonCrypto/CommonDigestSPI.h>
#else

#include <CommonCrypto/CommonDigest.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    kCCDigestNone   = 0,
    kCCDigestSHA1   = 1,
    kCCDigestSHA256 = 2,
};

static inline void CCDigest(uint32_t digestType, const void* data, size_t len, uint8_t* digest)
{
    switch ( digestType ) {
        case kCCDigestSHA1:
            CC_SHA1(data, (CC_LONG)len, digest);
            break;
        case kCCDigestSHA256:
            CC_SHA256(data, (CC_LONG)len, digest);
            break;
        default:
            break;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* __has_include_next(<CommonCrypto/CommonDigestSPI.h>) */

#endif /* _DYLD_OPEN_SOURCE_COMMONDIGESTSPI_H_ */
