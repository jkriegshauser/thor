/* SOETL - SOE Template Library
 * Joshua M. Kriegshauser
 *
 * sort.h
 *
 * ** SOETL INTERNAL FILE - NOT FOR APPLICATION USE **
 *
 * This file defines the STL-compatible swap function. It is a separate file to allow for
 * easy specialization.
 */

#ifndef SOETL_SWAP_H
#define SOETL_SWAP_H
#pragma once

namespace soetl
{

template <class T> void swap(T& lhs, T& rhs)
{
    T temp(lhs);
    lhs = rhs;
    rhs = temp;
}

} // namespace soetl

#endif

