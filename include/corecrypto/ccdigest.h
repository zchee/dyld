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

#ifndef _DYLD_OPEN_SOURCE_CORECRYPTO_CCDIGEST_H_
#define _DYLD_OPEN_SOURCE_CORECRYPTO_CCDIGEST_H_

#if __has_include_next(<corecrypto/ccdigest.h>)
#include_next <corecrypto/ccdigest.h>
#else

#include <CommonCrypto/CommonDigest.h>
#include <limits.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    DYLD_CCDIGEST_SHA1   = 1,
    DYLD_CCDIGEST_SHA256 = 2,
    DYLD_CCDIGEST_SHA384 = 3,
};

struct ccdigest_info {
    uint32_t algorithm;
    uint32_t output_size;
};

typedef struct dyld_ccdigest_ctx {
    uint32_t algorithm;
    union {
        CC_SHA1_CTX   sha1;
        CC_SHA256_CTX sha256;
        CC_SHA512_CTX sha384;
    } state;
} dyld_ccdigest_ctx;

#define ccdigest_di_decl(di, name) uint64_t name[(sizeof(dyld_ccdigest_ctx) + sizeof(uint64_t) - 1) / sizeof(uint64_t)]

static inline void ccdigest_init(const struct ccdigest_info* di, void* ctx)
{
    dyld_ccdigest_ctx* digestCtx = (dyld_ccdigest_ctx*)ctx;
    digestCtx->algorithm = di->algorithm;

    switch ( di->algorithm ) {
        case DYLD_CCDIGEST_SHA1:
            CC_SHA1_Init(&digestCtx->state.sha1);
            break;
        case DYLD_CCDIGEST_SHA256:
            CC_SHA256_Init(&digestCtx->state.sha256);
            break;
        case DYLD_CCDIGEST_SHA384:
            CC_SHA384_Init(&digestCtx->state.sha384);
            break;
    }
}

static inline void ccdigest_update(const struct ccdigest_info* di, void* ctx, unsigned long len, const void* data)
{
    dyld_ccdigest_ctx* digestCtx = (dyld_ccdigest_ctx*)ctx;
    const uint8_t* bytes = (const uint8_t*)data;

    while ( len != 0 ) {
        CC_LONG chunk = (len > UINT_MAX) ? (CC_LONG)UINT_MAX : (CC_LONG)len;

        switch ( di->algorithm ) {
            case DYLD_CCDIGEST_SHA1:
                CC_SHA1_Update(&digestCtx->state.sha1, bytes, chunk);
                break;
            case DYLD_CCDIGEST_SHA256:
                CC_SHA256_Update(&digestCtx->state.sha256, bytes, chunk);
                break;
            case DYLD_CCDIGEST_SHA384:
                CC_SHA384_Update(&digestCtx->state.sha384, bytes, chunk);
                break;
        }

        bytes += chunk;
        len   -= chunk;
    }
}

static inline void ccdigest_final(const struct ccdigest_info* di, void* ctx, unsigned char* digest)
{
    dyld_ccdigest_ctx* digestCtx = (dyld_ccdigest_ctx*)ctx;

    switch ( di->algorithm ) {
        case DYLD_CCDIGEST_SHA1:
            CC_SHA1_Final(digest, &digestCtx->state.sha1);
            break;
        case DYLD_CCDIGEST_SHA256:
            CC_SHA256_Final(digest, &digestCtx->state.sha256);
            break;
        case DYLD_CCDIGEST_SHA384:
            CC_SHA384_Final(digest, &digestCtx->state.sha384);
            break;
    }
}

static inline void ccdigest_di_clear(const struct ccdigest_info* di, void* ctx)
{
    (void)di;
    memset(ctx, 0, sizeof(dyld_ccdigest_ctx));
}

#ifdef __cplusplus
}
#endif

#endif /* __has_include_next(<corecrypto/ccdigest.h>) */

#endif /* _DYLD_OPEN_SOURCE_CORECRYPTO_CCDIGEST_H_ */
