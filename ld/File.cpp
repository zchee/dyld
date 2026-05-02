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

#include "File.h"

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>

namespace ld {

File::ReadOnlyMapping::ReadOnlyMapping(ReadOnlyMapping&& other)
{
    buffer._data       = other.buffer._data;
    buffer._size       = other.buffer._size;
    other.buffer._data = nullptr;
    other.buffer._size = 0;
}

File::ReadOnlyMapping& File::ReadOnlyMapping::operator=(ReadOnlyMapping&& other)
{
    if ( this != &other ) {
        reset();
        buffer._data       = other.buffer._data;
        buffer._size       = other.buffer._size;
        other.buffer._data = nullptr;
        other.buffer._size = 0;
    }
    return *this;
}

File::ReadOnlyMapping::~ReadOnlyMapping()
{
    reset();
}

void File::ReadOnlyMapping::reset()
{
    if ( buffer._data != nullptr )
        ::munmap((void*)buffer._data, buffer._size);
    buffer._data = nullptr;
    buffer._size = 0;
}

mach_o::Error File::forEachLine(const char* path, mach_o::Error (^callback)(CString line))
{
    ReadOnlyMapping mapping;
    if ( mach_o::Error err = mapReadOnlyAt(path, nullptr, mapping) )
        return err;
    if ( mapping.buffer.empty() )
        return mach_o::Error::none();

    const char* const begin = (const char*)mapping.buffer.data();
    const char* const end   = begin + mapping.buffer.size();
    const char*       line  = begin;

    for ( const char* p = begin; p != end; ++p ) {
        if ( *p != '\n' )
            continue;

        size_t lineLen = (size_t)(p - line);
        if ( (lineLen != 0) && (line[lineLen - 1] == '\r') )
            --lineLen;
        std::string lineString(line, lineLen);
        if ( mach_o::Error err = callback(CString(lineString)) )
            return err;
        line = p + 1;
    }

    if ( line != end ) {
        size_t lineLen = (size_t)(end - line);
        if ( (lineLen != 0) && (line[lineLen - 1] == '\r') )
            --lineLen;
        std::string lineString(line, lineLen);
        if ( mach_o::Error err = callback(CString(lineString)) )
            return err;
    }

    return mach_o::Error::none();
}

mach_o::Error File::mapReadOnlyAt(const char* path, const char* rootPath,
                                  ReadOnlyMapping& mapping, char* resolvedPath)
{
    if ( path == nullptr )
        return mach_o::Error("missing file path");

    std::string fullPath;
    if ( (rootPath != nullptr) && (path[0] != '/') ) {
        fullPath = rootPath;
        if ( !fullPath.empty() && (fullPath.back() != '/') )
            fullPath += '/';
        fullPath += path;
        path = fullPath.c_str();
    }

    int fd = ::open(path, O_RDONLY);
    if ( fd == -1 )
        return mach_o::Error("cannot open('%s'), errno=%d", path, errno);

    struct stat statBuf;
    if ( ::fstat(fd, &statBuf) == -1 ) {
        int savedErrno = errno;
        ::close(fd);
        return mach_o::Error("cannot stat('%s'), errno=%d", path, savedErrno);
    }

    if ( !S_ISREG(statBuf.st_mode) ) {
        ::close(fd);
        return mach_o::Error("not a regular file: '%s'", path);
    }

    mapping.reset();
    if ( statBuf.st_size == 0 ) {
        ::close(fd);
        if ( resolvedPath != nullptr )
            (void)::realpath(path, resolvedPath);
        return mach_o::Error::none();
    }

    const void* mapped = ::mmap(nullptr, (size_t)statBuf.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    int savedErrno = errno;
    ::close(fd);
    if ( mapped == MAP_FAILED )
        return mach_o::Error("cannot mmap() file '%s', errno=%d", path, savedErrno);

    mapping.buffer._data = (const uint8_t*)mapped;
    mapping.buffer._size = (size_t)statBuf.st_size;

    if ( resolvedPath != nullptr )
        (void)::realpath(path, resolvedPath);

    return mach_o::Error::none();
}

} // namespace ld
