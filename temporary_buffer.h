/* SOETL - SOE Template Library
 * Joshua M. Kriegshauser
 *
 * temporary_buffer.h
 *
 * ** SOETL INTERNAL FILE - NOT FOR APPLICATION USE **
 *
 * This file defines an internally-used temporary buffer (a sort of simplified vector).
 */

#ifndef SOETL_TEMPORARY_BUFFER_H
#define SOETL_TEMPORARY_BUFFER_H
#pragma once

#ifndef SOETL_BASETYPES_H
#include "basetypes.h"
#endif

#ifndef SOETL_ITERATOR_H
#include "iterator.h"
#endif

#ifndef SOETL_MEMORY_H
#include "memory.h"
#endif

#ifndef SOETL_TYPETRAITS_H
#include "typetraits.h"
#endif

namespace soetl
{

template <class ForwardIterator, class T> class __TemporaryBuffer
{
public:
    __TemporaryBuffer(ForwardIterator first, ForwardIterator last)
    {
        m_size = soetl::distance(first, last);
        m_requested_size = m_size;
        m_elements = memory::align_alloc<T>::alloc(m_size);
        typetraits<T>::range_construct(m_elements, m_elements + m_size);
    }
    ~__TemporaryBuffer()
    {
        typetraits<T>::range_destruct(m_elements, m_elements + m_size);
        memory::align_alloc<T>::free(m_elements);
        m_elements = 0;
    }

    T* begin()
    {
        return m_elements;
    }

    T* end()
    {
        return m_elements + m_size;
    }

    difference_type size() const
    {
        return m_size;
    }

    difference_type requested_size() const
    {
        return m_requested_size;
    }

private:
    T* m_elements;
    difference_type m_size;
    difference_type m_requested_size;

    // Prevent copy/assign
    __TemporaryBuffer(const __TemporaryBuffer&);
    __TemporaryBuffer& operator = (const __TemporaryBuffer&);
};

}

#endif
