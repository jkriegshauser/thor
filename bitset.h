/* THOR - THOR Template Library
 * Joshua M. Kriegshauser
 *
 * bitset.h
 *
 * Implementation of a C++ Standard Library-compatible bitset
 */

#ifndef THOR_BITSET_H
#define THOR_BITSET_H
#pragma once

#ifndef THOR_BASETYPES_H
#include "basetypes.h"
#endif

#ifndef THOR_BASIC_STRING_H
#include "basic_string.h"
#endif

#ifndef THOR_VECTOR_H
#include "vector.h"
#endif

namespace thor
{

template <unsigned N> class bitset
{
public:
	typedef bool value_type;
	typedef bool* pointer;
	typedef const bool* const_pointer;
	typedef const bool& const_reference;
	typedef thor_size_type size_type;
	typedef thor_diff_type difference_type;

	const static size_type bitsize = (size_type)N;

	// A proxy class that acts as a reference to a single bit
	class reference
	{
		thor_size_type* data_;
		thor_size_type  mask_;

		reference(thor_size_type* d, thor_size_type mask) : data_(d), mask_(mask) {}
	public:
		reference(const reference& rhs) : data_(rhs.data_), mask_(rhs.mask_) {}
		~reference() {}

		operator bool () const
		{
			THOR_ASSERT(data_);
			THOR_ASSERT(mask_ != 0);
			return (*data_ & mask_) == mask_;
		}

		bool operator ~ () const
		{
			return ! operator bool();
		}

		reference& operator = (bool b)
		{
			THOR_ASSERT(data_);
			THOR_ASSERT(mask_ != 0);
			if (b)
			{
				*data_ |= mask_;
			}
			else
			{
				*data_ &= ~mask_;
			}
			return *this;
		}

		reference& operator = (const reference& rhs)
		{
			return operator = ((bool)rhs);
		}

		reference& flip()
		{
			THOR_ASSERT(data_);
			THOR_ASSERT(mask_ != 0);
			*data_ ^= mask_;
			return *this;
		}
	};

	bitset();
	bitset(unsigned long val);
	bitset(const bitset& rhs);
	template <class Ch> explicit bitset(const basic_string<Ch>& s, size_type pos = 0, size_type n = basic_string<Ch>::npos);
	~bitset();

	bitset& operator = (const bitset& rhs);

	bitset& operator &= (const bitset& rhs);
	bitset& operator |= (const bitset& rhs);
	bitset& operator ^= (const bitset& rhs);
	bitset& operator <<= (size_type t);
	bitset& operator >>= (size_type t);
	bitset  operator << (size_type t) const;
	bitset  operator >> (size_type t) const;
	bitset& set();
	bitset& flip();
	bitset  operator ~ () const;
	bitset& reset();
	bitset& set(size_type n, int val = 1);
	bitset& reset(size_type n);
	bitset& flip(size_type n);
	size_type size() const										{ return bitsize_; }
	size_type count() const										{ return bitsize_; }
	value_type any() const;
	value_type none() const;
	value_type test(size_type n) const;
	reference operator [] (size_type n);
	value_type operator [] (size_type n) const;
	unsigned long to_ulong() const;
	template<class Ch> basic_string<Ch> to_string() const;

private:
	const static size_type bits_per_size_type = sizeof(size_type) * 8;
	const static size_type storage_size = (bitsize + (bits_per_size_type - 1)) / bits_per_size_type;

	void ensure(size_type bits);

	typedef vector<size_type, (unsigned)storage_size> vector_type;
	vector_type data_;
	size_type bitsize_;
};

}

template<unsigned N> bool operator == (const thor::bitset<N>& lhs, const thor::bitset<N>& rhs);
template<unsigned N> bool operator != (const thor::bitset<N>& lhs, const thor::bitset<N>& rhs);
template<unsigned N> thor::bitset<N> operator & (const thor::bitset<N>& lhs, const thor::bitset<N>& rhs);
template<unsigned N> thor::bitset<N> operator | (const thor::bitset<N>& lhs, const thor::bitset<N>& rhs);
template<unsigned N> thor::bitset<N> operator ^ (const thor::bitset<N>& lhs, const thor::bitset<N>& rhs);

///////////////////////////////////////////////////////////////////////////////
// Implementation
///////////////////////////////////////////////////////////////////////////////

namespace thor
{

template<unsigned N> bitset<N>::bitset()
	: data_(storage_size)
	, bitsize_(bitsize)
{}

template<unsigned N> bitset<N>::bitset(unsigned long uval)
	: data_(storage_size)
	, bitsize_(bitsize)
{
	if (THOR_SUPPRESS_WARNING(bitsize == 0))
	{
		// Resize to take the entire value
		ensure(sizeof(uval) * 8);
	}
	size_type uvalx = size_type(uval);
	uvalx <<= (8 * (sizeof(size_type) - sizeof(uval)));
	data_[0] |= uvalx;
}

template<unsigned N> bitset<N>::bitset(const bitset& rhs)
	: data_(rhs.data_)
	, bitsize_(rhs.bitsize_)
{}

template<unsigned N> template<class Ch> bitset<N>::bitset(const basic_string<Ch>& s, size_type pos, size_type n)
	: data_(storage_size)
	, bitsize_(bitsize)
{
	if (pos < s.size())
	{
		if (n > (s.size() - pos)) n = s.size() - pos;
		ensure(n);
		size_type* data = &data_[0];
		size_type bit = bits_per_size_type - 1;
		const Ch* c = s.c_str() + pos;
		const Ch* end = c + n;
		do
		{
			if (*c == Ch('1'))
			{
				*data |= (size_type(1) << bit);
			}
			else if (*c == Ch('0'))
			{
				// Ignore; everything should be zero at this point
			}
			else
			{
				THOR_ASSERT(0);
			}
			++c;
			if (bit-- == 0)
			{
				bit = bits_per_size_type - 1;
				++data;
			}
		} while (c < end);
	}
}

template<unsigned N> bitset<N>::~bitset()
{}

template<unsigned N> bitset<N>& bitset<N>::operator = (const bitset& rhs)
{
	data_ = rhs.data_;
	bitsize_ = rhs.bitsize_;
	return *this;
}

template<unsigned N> bitset<N>& bitset<N>::operator &= (const bitset& rhs)
{
	if (THOR_SUPPRESS_WARNING(bitsize == 0))
	{
		// resize to match rhs
		ensure(rhs.size());

		// must ensure that we only perform the operation on the number of bits in rhs
		const size_type leftover = rhs.size() % bits_per_size_type;
		const size_type iters = rhs.size() / bits_per_size_type;

		for (vector_type::iterator iter(data_.begin()), rhsiter(rhs.data_.begin());
			 iters != 0;
			 ++iter, ++rhsiter, --iters)
		{
			*iter &= *rhsiter;
		}

		if (leftover > 0)
		{
			const size_type mask = (*rhsiter & ~((size_type(1) << (bits_per_size_type - leftover)) - 1)) |
								   (*iter    &  ((size_type(1) << (bits_per_size_type - leftover)) - 1));
			*iter &= mask;
		}
	}
	else
	{
		for (vector_type::iterator iter(data_.begin()), rhsiter(rhs.data_.begin());
			 iter != data_.end();
			 ++iter, ++rhsiter)
		{
			*iter &= *rhsiter;
		}
	}
	return *this;
}

template<unsigned N> bitset<N>& bitset<N>::operator |= (const bitset& rhs)
{
	if (THOR_SUPPRESS_WARNING(bitsize == 0))
	{
		// resize to match rhs
		ensure(rhs.size());

		// must ensure that we only perform the operation on the number of bits in rhs
		const size_type leftover = rhs.size() % bits_per_size_type;
		const size_type iters = rhs.size() / bits_per_size_type;

		for (vector_type::iterator iter(data_.begin()), rhsiter(rhs.data_.begin());
			 iters != 0;
			 ++iter, ++rhsiter, --iters)
		{
			*iter |= *rhsiter;
		}

		if (leftover > 0)
		{
			const size_type mask = *rhsiter & ~((size_type(1) << (bits_per_size_type - leftover)) - 1);
			*iter |= mask;
		}
	}
	else
	{
		for (vector_type::iterator iter(data_.begin()), rhsiter(rhs.data_.begin());
			 iter != data_.end();
			 ++iter, ++rhsiter)
		{
			*iter |= *rhsiter;
		}
	}
	return *this;
}

template<unsigned N> bitset<N>& bitset<N>::operator ^= (const bitset& rhs)
{
	if (THOR_SUPPRESS_WARNING(bitsize == 0))
	{
		// resize to match rhs
		ensure(rhs.size());

		// must ensure that we only perform the operation on the number of bits in rhs
		const size_type leftover = rhs.size() % bits_per_size_type;
		const size_type iters = rhs.size() / bits_per_size_type;

		for (vector_type::iterator iter(data_.begin()), rhsiter(rhs.data_.begin());
			 iters != 0;
			 ++iter, ++rhsiter, --iters)
		{
			*iter ^= *rhsiter;
		}

		if (leftover > 0)
		{
			const size_type mask = *rhsiter & ~((size_type(1) << (bits_per_size_type - leftover)) - 1);
			*iter ^= mask;
		}
	}
	else
	{
		for (vector_type::iterator iter(data_.begin()), rhsiter(rhs.data_.begin());
			 iter != data_.end();
			 ++iter, ++rhsiter)
		{
			*iter ^= *rhsiter;
		}
	}
	return *this;
}

template<unsigned N> bitset<N>& bitset<N>::operator <<= (size_type t)
{
	if (t >= bitsize_)
	{
		reset();
	}
	else if (t > 0)
	{
		const size_type skip = t / bits_per_size_type;
		const size_type shift_bits = t % bits_per_size_type;
		const size_type remainder_bits = (bits_per_size_type - shift);

		vector_type::iterator to = data_.begin();
		vector_type::iterator from = to + skip;
		for (; from != data_.end(); ++to)
		{
			*to = *from;
			*to <<= shift_bits;
			if (++from != data_.end())
			{
				*to |= (*from >> remainder_bits);
			}
		}

		for (; to != data_.end(); ++to)
		{
			*to = size_type(0);
		}
	}
	return *this;
}

template<unsigned N> bitset<N>& bitset<N>::operator >>= (size_type t)
{
	if (t >= bitsize_)
	{
		reset();
	}
	else if (t > 0)
	{
		const size_type skip = t / bits_per_size_type;
		const size_type shift_bits = t % bits_per_size_type;
		const size_type remainder_bits = (bits_per_size_type - shift);

		vector_type::reverse_iterator to = data_.rbegin();
		vector_type::reverse_iterator from = to + skip;
		for (; from != data_.rend(); ++to)
		{
			*to = *from;
			*to >>= shift_bits;
			if (++from != data_.rend())
			{
				*to |= (*from << remainder_bits);
			}
		}

		for (; to != data_.rend(); ++to)
		{
			*to = size_type(0);
		}
	}
	return *this;
}

template<unsigned N> bitset<N>  bitset<N>::operator << (size_type t) const
{
	bitset<N> ret(*this);
	ret <<= t;
	return ret;
}

template<unsigned N> bitset<N>  bitset<N>::operator >> (size_type t) const
{
	bitset<N> ret(*this);
	ret >>= t;
	return ret;
}

template<unsigned N> bitset<N>& bitset<N>::set()
{
	const size_type remainder = bitsize_ % bits_per_size_type;

	vector_type::iterator iter = data_.begin();
	const vector_type::iterator end = iter + (bitsize_ / bits_per_size_type);
	while (iter != end)
	{
		*iter = size_type(-1);
		++iter;
	}

	if (remainder)
	{
		*iter = ((size_type(1) << remainder) - 1) << (bits_per_size_type - remainder);
	}

	return *this;
}

template<unsigned N> bitset<N>& bitset<N>::flip()
{
}

template<unsigned N> bitset<N> bitset<N>::operator ~ () const
{
	bitset<N> copy(*this);
	copy.flip();
	return copy;
}

template<unsigned N> bitset<N>& bitset<N>::reset()
{
}


template<unsigned N> void bitset<N>::ensure(size_type n)
{
	if (bitsize_ < n)
	{
		THOR_ASSERT(THOR_SUPPRESS_WARNING(bitsize == 0)); // Only dynamic bitsets can be resized
		const size_type newsize = (n + (bits_per_size_type - 1)) / bits_per_size_type;
		data_.reserve(newsize);
		data_.resize(newsize);
		bitsize_ = n;
	}
}

}

#endif