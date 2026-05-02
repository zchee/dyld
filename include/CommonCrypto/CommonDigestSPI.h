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
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    kCCDigestNone   = 0,
    kCCDigestSHA1   = 1,
    kCCDigestSHA256 = 2,
};

typedef struct {
    uint32_t digestType;
    union {
        CC_SHA1_CTX   sha1;
        CC_SHA256_CTX sha256;
    } state;
} *CCDigestRef;

static inline size_t CCDigestGetOutputSize(uint32_t digestType)
{
    switch ( digestType ) {
        case kCCDigestSHA1:
            return CC_SHA1_DIGEST_LENGTH;
        case kCCDigestSHA256:
            return CC_SHA256_DIGEST_LENGTH;
        default:
            return 0;
    }
}

static inline CCDigestRef CCDigestCreate(uint32_t digestType)
{
    CCDigestRef digestRef = (CCDigestRef)calloc(1, sizeof(*digestRef));
    if ( digestRef == NULL )
        return NULL;

    digestRef->digestType = digestType;
    switch ( digestType ) {
        case kCCDigestSHA1:
            CC_SHA1_Init(&digestRef->state.sha1);
            break;
        case kCCDigestSHA256:
            CC_SHA256_Init(&digestRef->state.sha256);
            break;
        default:
            free(digestRef);
            return NULL;
    }
    return digestRef;
}

static inline int CCDigestUpdate(CCDigestRef digestRef, const void* data, size_t len)
{
    if ( digestRef == NULL )
        return -1;

    const uint8_t* bytes = (const uint8_t*)data;
    while ( len != 0 ) {
        CC_LONG chunk = (len > UINT32_MAX) ? UINT32_MAX : (CC_LONG)len;
        switch ( digestRef->digestType ) {
            case kCCDigestSHA1:
                CC_SHA1_Update(&digestRef->state.sha1, bytes, chunk);
                break;
            case kCCDigestSHA256:
                CC_SHA256_Update(&digestRef->state.sha256, bytes, chunk);
                break;
            default:
                return -1;
        }
        bytes += chunk;
        len -= chunk;
    }
    return 0;
}

static inline int CCDigestFinal(CCDigestRef digestRef, uint8_t* digest)
{
    if ( (digestRef == NULL) || (digest == NULL) )
        return -1;

    switch ( digestRef->digestType ) {
        case kCCDigestSHA1:
            CC_SHA1_Final(digest, &digestRef->state.sha1);
            break;
        case kCCDigestSHA256:
            CC_SHA256_Final(digest, &digestRef->state.sha256);
            break;
        default:
            return -1;
    }
    return 0;
}

static inline void CCDigestDestroy(CCDigestRef digestRef)
{
    free(digestRef);
}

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
