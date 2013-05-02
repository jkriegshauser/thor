/* THOR - THOR Template Library
 * Joshua M. Kriegshauser
 *
 * basetypes.h
 *
 * ** THOR INTERNAL FILE - NOT FOR APPLICATION USE **
 *
 * This file defines base types needed by all THOR containers.  It should only need to be
 * included by THOR files, never by application code.
 */

#ifndef THOR_BASETYPES_H
#define THOR_BASETYPES_H
#pragma once

#ifdef _DEBUG
#define THOR_DEBUG 1
#endif

// GCC and Visual Studio apparently want this different
#ifdef _MSC_VER
#define THOR_TYPENAME typename
#define THOR_ALIGN_OF(type) __alignof(type)

#pragma warning(disable:4324) // warning: structure was padded due to __declspec(align())
#else
#define THOR_TYPENAME
#define THOR_ALIGN_OF(type) __alignof__(type)
#endif

#include <stddef.h>

typedef size_t        thor_size_type;
typedef ptrdiff_t     thor_diff_type;
typedef unsigned char thor_byte;

namespace thor
{

typedef thor_size_type size_type;
typedef thor_diff_type difference_type;

enum { THOR_GUARANTEED_ALIGNMENT = (2 * sizeof(thor_size_type)) };

}; // namespace thor

#ifndef THOR_ASSERT
    #ifdef THOR_DEBUG
        #include <assert.h>
        #define THOR_ASSERT(expr) assert(expr)
    #else
        #define THOR_ASSERT(expr) static_cast<void>(0)
    #endif
#endif

#ifdef THOR_DEBUG
#define THOR_DEBUG_ASSERT(expr) THOR_ASSERT(expr)
#else
#define THOR_DEBUG_ASSERT(expr) static_cast<void>(0)
#endif

#define THOR_COMPILETIME_ASSERT(expr,msg) typedef char ERROR_##msg[1][(expr)]

inline int SuppressWarning( int i ) { return i; }
#define THOR_SUPPRESS_WARNING(expr) SuppressWarning((expr))

#define THOR_UNUSED(expr) static_cast<void>(expr)

#define THOR_OFFSET_OF(__struct, __member) (size_t)((thor_byte*)&(((__struct*)1)->__member) - (thor_byte*)1)

#define THOR_INIT_MEM(__addr, __bytes, __pattern) memset((__addr), (__pattern), (__bytes))

#ifdef THOR_DEBUG
#define THOR_DEBUG_INIT_MEM(__addr, __bytes, __pattern) THOR_INIT_MEM(__addr, __bytes, __pattern)
#else
#define THOR_DEBUG_INIT_MEM(__addr, __bytes, __pattern) static_cast<void>(0)
#endif

// Block some specific warnings
#ifdef _MSC_VER
#pragma warning(disable:4345) /* behavior change: an object of POD type constructed with an initializer of the form() will be default-initialized */
#pragma warning(disable:4180) /* qualifier applied to function type has no meaning; ignored */
#endif

#endif

