/* THOR - THOR Template Library
 * Joshua M. Kriegshauser
 *
 * policy.h
 *
 * ** THOR INTERNAL FILE - NOT FOR APPLICATION USE **
 *
 * This file defines policy classes for use by internal THOR constructs.
 */

#ifndef THOR_POLICY_H
#define THOR_POLICY_H
#pragma once

#ifndef THOR_ATOMIC_INTEGER_H
#include "atomic_integer.h"
#endif

namespace thor
{

namespace policy
{

///////////////////////////////////////////////////////////////////////////////
// Reference counting policy types
///////////////////////////////////////////////////////////////////////////////

// Defines a thread-safe reference counting policy. Ref-counted objects using
// this policy can be used across multiple threads.
struct thread_safe_ref_count
{
    atomic_integer<thor_size_type> refcount_;
    thread_safe_ref_count(size_type initial_count = 0) : refcount_(initial_count) {}
};

// Defines a fast, but thread-unsafe reference counting policy. Ref-counted objects
// using this policy should not be used across multiple threads.
struct unsafe_ref_count
{
    thor_size_type refcount_;
    unsafe_ref_count(size_type initial_count = 0) : refcount_(initial_count) {}
};

struct delete_this_on_zero_refcount
{
protected:
    virtual ~delete_this_on_zero_refcount() {}
    void on_zero_refcount() { delete this; }
};

struct notify_on_zero_refcount
{
protected:
    virtual ~notify_on_zero_refcount() {}
    virtual void on_zero_refcount() = 0;
};

} // namespace thor::policy

} // namespace thor

#endif