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

#ifndef ld_File_h
#define ld_File_h

#include <stddef.h>
#include <stdint.h>

#include <string>

#include "CString.h"
#include "Error.h"

namespace ld {

class File
{
public:
    struct ReadOnlyMapping
    {
        class Buffer
        {
        public:
            const uint8_t*  data() const { return _data; }
            size_t          size() const { return _size; }
            bool            empty() const { return (_size == 0); }

        private:
            friend struct ReadOnlyMapping;
            friend class File;

            const uint8_t*  _data = nullptr;
            size_t          _size = 0;
        };

                        ReadOnlyMapping() = default;
                        ReadOnlyMapping(const ReadOnlyMapping&) = delete;
        ReadOnlyMapping& operator=(const ReadOnlyMapping&) = delete;
                        ReadOnlyMapping(ReadOnlyMapping&& other);
        ReadOnlyMapping& operator=(ReadOnlyMapping&& other);
                        ~ReadOnlyMapping();

        Buffer          buffer;

    private:
        friend class File;

        void            reset();
    };

    static mach_o::Error    forEachLine(const char* path,
                                        mach_o::Error (^callback)(CString line));
    static mach_o::Error    mapReadOnlyAt(const char* path, const char* rootPath,
                                          ReadOnlyMapping& mapping,
                                          char* realPath=nullptr);
};

} // namespace ld

#endif // ld_File_h
