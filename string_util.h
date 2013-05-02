/* SOETL - SOE Template Library
 * Joshua M. Kriegshauser
 *
 * memory.h
 *
 * ** SOETL INTERNAL FILE - NOT FOR APPLICATION USE **
 *
 * This file defines memory functions required by soetl containers. It is not
 * intended for use outside of SOETL.
 */

#ifndef SOETL_STRING_UTIL_H
#define SOETL_STRING_UTIL_H
#pragma once

#ifndef SOETL_BASETYPES_H
#include "basetypes.h"
#endif

#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <locale>

namespace soetl
{

// Returns c-style string length in characters (not bytes)
soetl_size_type string_length(const char* s);
soetl_size_type string_length(const wchar_t* s);

// String formatting
soetl_size_type string_format_count(const char* s, ...);
soetl_size_type string_format_count(const wchar_t* s, ...);
soetl_size_type string_format_count_v(const char* s, va_list va);
soetl_size_type string_format_count_v(const wchar_t* s, va_list va);
soetl_size_type string_format(char* d, soetl_size_type dlen, const char* s, ...);
soetl_size_type string_format(wchar_t* d, soetl_size_type dlen, const wchar_t* s, ...);
soetl_size_type string_format_v(char* d, soetl_size_type dlen, const char* s, va_list va);
soetl_size_type string_format_v(wchar_t* d, soetl_size_type dlen, const wchar_t* s, va_list va);

int string_compare(const char* lhs, const char* rhs);
int string_compare(const wchar_t* lhs, const wchar_t* rhs);
int string_compare_i(const char* lhs, const char* rhs);
int string_compare_i(const wchar_t* lhs, const wchar_t* rhs);

// Memory compare
template<typename T> int memory_compare(const T* lhs, const T* rhs, soetl_size_type len);
int memory_compare_i(const char* lhs, const char* rhs, soetl_size_type len);
int memory_compare_i(const wchar_t* lhs, const wchar_t* rhs, soetl_size_type len);

///////////////////////////////////////////////////////////////////////////////
// Inline implementations
///////////////////////////////////////////////////////////////////////////////

inline soetl_size_type string_length(const char* s)
{
    return s ? ::strlen(s) : 0;
}

inline soetl_size_type string_length(const wchar_t* s)
{
    return s ? ::wcslen(s) : 0;
}

///////////////////////////////////////////////////////////////////////////////

inline soetl_size_type string_format_count(const char* s, ...)
{
    va_list va;
    va_start(va, s);
    soetl_size_type count = (soetl_size_type)_vscprintf(s, va);
    va_end(va);
    return count;
}

inline soetl_size_type string_format_count(const wchar_t* s, ...)
{
    va_list va;
    va_start(va, s);
    soetl_size_type count = (soetl_size_type)_vscwprintf(s, va);
    va_end(va);
    return count;
}

inline soetl_size_type string_format_count_v(const char* s, va_list va)
{
    return (soetl_size_type)_vscprintf(s, va);
}

inline soetl_size_type string_format_count_v(const wchar_t* s, va_list va)
{
    return (soetl_size_type)_vscwprintf(s, va);
}

inline soetl_size_type string_format(char* d, soetl_size_type dlen, const char* s, ...)
{
    va_list va;
    va_start(va, s);
    soetl_size_type count = string_format_v(d, dlen, s, va);
    va_end(va);
    return count;
}

inline soetl_size_type string_format(wchar_t* d, soetl_size_type dlen, const wchar_t* s, ...)
{
    va_list va;
    va_start(va, s);
    soetl_size_type count = string_format_v(d, dlen, s, va);
    va_end(va);
    return count;
}

inline soetl_size_type string_format_v(char* d, soetl_size_type dlen, const char* s, va_list va)
{
    return (soetl_size_type)vsprintf_s(d, dlen, s, va);
}

inline soetl_size_type string_format_v(wchar_t* d, soetl_size_type dlen, const wchar_t* s, va_list va)
{
    return (soetl_size_type)vswprintf_s(d, dlen, s, va);
}


///////////////////////////////////////////////////////////////////////////////

inline int string_compare(const char* lhs, const char* rhs)
{
    SOETL_DEBUG_ASSERT(lhs && rhs);
    return ::strcmp(lhs, rhs);
}

inline int string_compare(const wchar_t* lhs, const wchar_t* rhs)
{
    SOETL_DEBUG_ASSERT(lhs && rhs);
    return ::wcscmp(lhs, rhs);
}

inline int string_compare_i(const char* lhs, const char* rhs)
{
    SOETL_DEBUG_ASSERT(lhs && rhs);
    return ::_stricmp(lhs, rhs);
}

inline int string_compare_i(const wchar_t* lhs, const wchar_t* rhs)
{
    SOETL_DEBUG_ASSERT(lhs && rhs);
    return ::_wcsicmp(lhs, rhs);
}

///////////////////////////////////////////////////////////////////////////////

template<typename T> inline int memory_compare(const T* lhs, const T* rhs, soetl_size_type len)
{
    return ::memcmp(lhs, rhs, len * sizeof(T));
}

inline int memory_compare_i(const char* lhs, const char* rhs, soetl_size_type len)
{
    const char* lhs_end = lhs + len;
    while (lhs != lhs_end)
    {
        int lc = towlower(*lhs), rc = towlower(*rhs);
        if (lc != rc)
        {
            return lc - rc;
        }
        ++lhs, ++rhs;
    }
    return 0;
}

inline int memory_compare_i(const wchar_t* lhs, const wchar_t* rhs, soetl_size_type len)
{
    const wchar_t* lhs_end = lhs + len;
    while (lhs != lhs_end)
    {
        int lc = towlower(*lhs), rc = towlower(*rhs);
        if (lc != rc)
        {
            return lc - rc;
        }
        ++lhs, ++rhs;
    }
    return 0;
}

}

#endif