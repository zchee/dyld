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

#ifndef _DYLD_OPEN_SOURCE_SIMPLE_H_
#define _DYLD_OPEN_SOURCE_SIMPLE_H_

#if __has_include_next(<_simple.h>)
#include_next <_simple.h>
#else

#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _dyld_simple_string {
    char*  buffer;
    size_t length;
    size_t capacity;
} _dyld_simple_string;

typedef void* _SIMPLE_STRING;

static inline _dyld_simple_string* _simple_storage(_SIMPLE_STRING string)
{
    return (_dyld_simple_string*)string;
}

static inline bool _simple_ensure_capacity(_SIMPLE_STRING string, size_t required)
{
    _dyld_simple_string* storage = _simple_storage(string);
    if ( storage == NULL )
        return false;

    if ( required <= storage->capacity )
        return true;

    size_t newCapacity = storage->capacity;
    while ( newCapacity < required )
        newCapacity *= 2;

    char* newBuffer = (char*)realloc(storage->buffer, newCapacity);
    if ( newBuffer == NULL )
        return false;

    storage->buffer   = newBuffer;
    storage->capacity = newCapacity;
    return true;
}

static inline _SIMPLE_STRING _simple_salloc(void)
{
    const size_t initialCapacity = 256;
    _dyld_simple_string* storage = (_dyld_simple_string*)calloc(1, sizeof(_dyld_simple_string));
    if ( storage == NULL )
        return NULL;

    storage->buffer = (char*)calloc(initialCapacity, sizeof(char));
    if ( storage->buffer == NULL ) {
        free(storage);
        return NULL;
    }

    storage->capacity = initialCapacity;
    return (_SIMPLE_STRING)storage;
}

static inline void _simple_sfree(_SIMPLE_STRING string)
{
    _dyld_simple_string* storage = _simple_storage(string);
    if ( storage == NULL )
        return;

    free(storage->buffer);
    free(storage);
}

static inline const char* _simple_string(_SIMPLE_STRING string)
{
    _dyld_simple_string* storage = _simple_storage(string);
    if ( storage == NULL || storage->buffer == NULL )
        return "";

    return storage->buffer;
}

static inline void _simple_sresize(_SIMPLE_STRING string)
{
    _dyld_simple_string* storage = _simple_storage(string);
    if ( storage == NULL || storage->buffer == NULL )
        return;

    storage->length = strlen(storage->buffer);
}

static inline void _simple_vsprintf(_SIMPLE_STRING string, const char* format, va_list ap) __attribute__((format(printf, 2, 0)));

static inline void _simple_vsprintf(_SIMPLE_STRING string, const char* format, va_list ap)
{
    _dyld_simple_string* storage = _simple_storage(string);
    if ( storage == NULL || format == NULL )
        return;

    va_list measureList;
    va_copy(measureList, ap);
    int writeLength = vsnprintf(NULL, 0, format, measureList);
    va_end(measureList);
    if ( writeLength < 0 )
        return;

    size_t required = storage->length + (size_t)writeLength + 1;
    if ( !_simple_ensure_capacity(string, required) )
        return;

    vsnprintf(&storage->buffer[storage->length], storage->capacity - storage->length, format, ap);
    storage->length += (size_t)writeLength;
}

static inline void _simple_vdprintf(int fd, const char* format, va_list ap) __attribute__((format(printf, 2, 0)));

static inline void _simple_vdprintf(int fd, const char* format, va_list ap)
{
    if ( fd == -1 || format == NULL )
        return;

    vdprintf(fd, format, ap);
}

static inline void _simple_dprintf(int fd, const char* format, ...) __attribute__((format(printf, 2, 3)));

static inline void _simple_dprintf(int fd, const char* format, ...)
{
    va_list list;
    va_start(list, format);
    _simple_vdprintf(fd, format, list);
    va_end(list);
}

static inline const char* _simple_getenv(const char** apple, const char* key)
{
    if ( key == NULL )
        return NULL;

    size_t keyLength = strlen(key);
    if ( apple != NULL ) {
        for ( const char** entry = apple; *entry != NULL; ++entry ) {
            if ( (strncmp(*entry, key, keyLength) == 0) && ((*entry)[keyLength] == '=') )
                return &(*entry)[keyLength + 1];
        }
    }

    return getenv(key);
}

#ifdef __cplusplus
}
#endif

#endif /* __has_include_next(<_simple.h>) */

#endif /* _DYLD_OPEN_SOURCE_SIMPLE_H_ */
