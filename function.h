/* SOETL - SOE Template Library
 * Joshua M. Kriegshauser
 *
 * function.h
 *
 * This file defines several STL-compatible functors
 */

#ifndef SOETL_FUNCTION_H
#define SOETL_FUNCTION_H
#pragma once

namespace soetl
{

template <class Arg, class Result> class unary_function
{
public:
    typedef Arg     argument_type;
    typedef Result  result_type;
};

template <class Arg1, class Arg2, class Result> class binary_function
{
public:
    typedef Arg1    first_argument_type;
    typedef Arg2    second_argument_type;
    typedef Result  result_type;
};

template <class Pair> class select1st : public unary_function<Pair, typename Pair::first_type>
{
public:
    typedef unary_function<Pair, typename Pair::first_type> base_type;
    typedef typename base_type::argument_type argument_type;
    typedef typename base_type::result_type   result_type;

    const result_type& operator () (const argument_type& p) const
    {
        return p.first;
    }
};

template <class T> class identity : public unary_function<T, T>
{
public:
    const T& operator () (const T& t) const
    {
        return t;
    }
};

template <class T> struct less
{
    bool operator () (const T& lhs, const T& rhs) const
    {
        return lhs < rhs;
    }
};

template <class T> struct greater
{
    bool operator () (const T& lhs, const T& rhs) const
    {
        return lhs > rhs;
    }
};

template <class T> struct equal_to
{
    bool operator () (const T& lhs, const T& rhs) const
    {
        return lhs == rhs;
    }
};

}; // namespace soetl

#endif

