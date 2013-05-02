/* SOETL - SOE Template Library
 * Joshua M. Kriegshauser
 *
 * basetypes.h
 *
 * ** SOETL INTERNAL FILE - NOT FOR APPLICATION USE **
 *
 * This file defines base types needed by all soetl containers.  It should only need to be
 * included by soetl files, never by application code.
 */

#ifndef SOETL_BASETYPES_H
#define SOETL_BASETYPES_H
#pragma once

#ifdef _DEBUG
#define SOETL_DEBUG 1
#endif

// GCC and Visual Studio apparently want this different
#ifdef _MSC_VER
#define SOETL_TYPENAME typename
#define SOETL_ALIGN_OF(type) __alignof(type)

#pragma warning(disable:4324) // warning: structure was padded due to __declspec(align())
#else
#define SOETL_TYPENAME
#define SOETL_ALIGN_OF(type) __alignof__(type)
#endif

#include <stddef.h>

typedef size_t        soetl_size_type;
typedef ptrdiff_t     soetl_diff_type;
typedef unsigned char soetl_byte;

namespace soetl
{

typedef soetl_size_type size_type;
typedef soetl_diff_type difference_type;

enum { SOETL_GUARANTEED_ALIGNMENT = (2 * sizeof(soetl_size_type)) };

}; // namespace soetl

#ifndef SOETL_ASSERT
    #ifdef SOETL_DEBUG
        #include <assert.h>
        #define SOETL_ASSERT(expr) assert(expr)
    #else
        #define SOETL_ASSERT(expr) static_cast<void>(0)
    #endif
#endif

#ifdef SOETL_DEBUG
#define SOETL_DEBUG_ASSERT(expr) SOETL_ASSERT(expr)
#else
#define SOETL_DEBUG_ASSERT(expr) static_cast<void>(0)
#endif

#define SOETL_COMPILETIME_ASSERT(expr,msg) typedef char ERROR_##msg[1][(expr)]

inline int SuppressWarning( int i ) { return i; }
#define SOETL_SUPPRESS_WARNING(expr) SuppressWarning((expr))

#define SOETL_UNUSED(expr) static_cast<void>(expr)

#define SOETL_OFFSET_OF(__struct, __member) (size_t)((soetl_byte*)&(((__struct*)1)->__member) - (soetl_byte*)1)

#define SOETL_INIT_MEM(__addr, __bytes, __pattern) memset((__addr), (__pattern), (__bytes))

#ifdef SOETL_DEBUG
#define SOETL_DEBUG_INIT_MEM(__addr, __bytes, __pattern) SOETL_INIT_MEM(__addr, __bytes, __pattern)
#else
#define SOETL_DEBUG_INIT_MEM(__addr, __bytes, __pattern) static_cast<void>(0)
#endif

// Block some specific warnings
#ifdef _MSC_VER
#pragma warning(disable:4345) /* behavior change: an object of POD type constructed with an initializer of the form() will be default-initialized */
#pragma warning(disable:4180) /* qualifier applied to function type has no meaning; ignored */
#endif

#endif

