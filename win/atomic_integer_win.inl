/* SOETL - SOE Template Library
 * Joshua M. Kriegshauser
 *
 * win/atomic_integer_win.inl
 *
 * Windows atomic_integer implmentation
 */

#include "../atomic_integer.h"

#include <intrin.h>

// Definitions from intrin.h reproduced here so as to not carry intrin.h and windows.h everywhere.
extern "C" {
long __cdecl _InterlockedIncrement(long volatile *);
long __cdecl _InterlockedDecrement(long volatile *);
long _InterlockedCompareExchange (long volatile *, long, long);
long _InterlockedExchange(long volatile *, long);
long _InterlockedExchangeAdd(long volatile *, long);
};
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedDecrement)
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchange)
#pragma intrinsic(_InterlockedExchangeAdd)

namespace soetl
{

namespace
{

template<typename T> struct convert_long
{
    static volatile long* as_longp(volatile T& t)
    {
        SOETL_COMPILETIME_ASSERT(sizeof(long) == sizeof(T), InvalidSizeAssumption);
        return (volatile long*)(&t);
    }

    static long as_long(const T& t)
    {
        return *(long*)(&t);
    }

    static T as_type(long l)
    {
        return *(T*)(&l);
    }
};

}

template<typename T> atomic_integer<T>::atomic_integer()
: integer_(0)
{
    // TODO: validate T is an integer POD type
    SOETL_DEBUG_ASSERT(((soetl_size_type)(&integer_) & (sizeof(T) - 1)) == 0); // Ensure we're properly aligned
}

template<typename T> atomic_integer<T>::atomic_integer(const T t)
: integer_(t)
{
    SOETL_COMPILETIME_ASSERT(sizeof(long) == sizeof(T), InvalidSizeAssumption);
    SOETL_DEBUG_ASSERT(((soetl_size_type)(&integer_) & (sizeof(T) - 1)) == 0); // Ensure we're properly aligned
}

template<typename T> atomic_integer<T>::atomic_integer(const atomic_integer& rhs)
: integer_(rhs.integer_)
{
    SOETL_COMPILETIME_ASSERT(sizeof(long) == sizeof(T), InvalidSizeAssumption);
    SOETL_DEBUG_ASSERT(((soetl_size_type)(&integer_) & (sizeof(T) - 1)) == 0); // Ensure we're properly aligned
}

// Destructor
template<typename T> atomic_integer<T>::~atomic_integer()
{}

    // Operator overloading
template<typename T> T atomic_integer<T>::operator = (const T t)
{
    exchange(t);
    return t;
}

template<typename T> T atomic_integer<T>::operator = (const atomic_integer& rhs)
{
    const T t = rhs.get();
    exchange(t);
    return t;
}
    
template<typename T> T atomic_integer<T>::operator -- ()
{
    typedef convert_long<T> cvt;
    return cvt::as_type(_InterlockedDecrement(cvt::as_longp(integer_)));
}

template<typename T> T atomic_integer<T>::operator -- (int)
{
    typedef convert_long<T> cvt;
    T t = cvt::as_type(_InterlockedDecrement(cvt::as_longp(integer_)));
    return ++t;
}

template<typename T> T atomic_integer<T>::operator ++ ()
{
    typedef convert_long<T> cvt;
    return cvt::as_type(_InterlockedIncrement(cvt::as_longp(integer_)));
}

template<typename T> T atomic_integer<T>::operator ++ (int)
{
    typedef convert_long<T> cvt;
    T t = cvt::as_type(_InterlockedIncrement(cvt::as_longp(integer_)));
    return --t;
}
    
template<typename T> atomic_integer<T>::operator T () const
{
    return get();
}

    // Explicit functions
template<typename T> T atomic_integer<T>::set(const T t)
{
    exchange(t);
    return t;
}

template<typename T> T atomic_integer<T>::get() const
{
    return integer_;
}

template<typename T> T atomic_integer<T>::exchange(const T rhs)
{
    typedef convert_long<T> cvt;
    return cvt::as_type(_InterlockedExchange(cvt::as_longp(integer_), cvt::as_long(rhs)));
}

template<typename T> T atomic_integer<T>::compare_exchange(const T rhs, const T comp)
{
    typedef convert_long<T> cvt;
    return cvt::as_type(_InterlockedCompareExchange(cvt::as_longp(integer_), cvt::as_long(rhs), cvt::as_long(comp)));
}

};