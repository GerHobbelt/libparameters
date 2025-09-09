/*
 * Class definition of the history stack type: the Param value+statistics history stack is implemented as a small vector type.
 *
 * Here "small vector" is NOT meant in the way it usually is elsewhere, where "small vector" classes generally are specializations 
 * for small-size arrays that may grow dynamically.
 * *Here* we instead define a vector-style class template which has a **small footprint** and does not allocate *any* members
 * up front, i.e. the initial vector size and capacity are ZERO(0).
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#pragma once

#ifndef _LIB_PARAMS_HISTORY_STACK_H_
#define _LIB_PARAMS_HISTORY_STACK_H_

#include <type_traits>
#include <initializer_list>
#include <iterator>
#include <limits>
#include <cstdint>
#include <stdexcept>
#include <cassert>

namespace parameters {

// std::vector-like class for small size arrays with maximum capacity of 65535 slots.
// This allows us to produce a vector class instance with the smallest possible footprint.
//
// SPDX-License-Identifier: MIT
//


#define SMALL_VECTOR_BOUNDS_CHECK(i) assert((i) < this->size())


template<typename T>
struct small_vector
{
public:
    using size_type = uint16_t;
    using difference_type = int;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = typename T*;

	using init_list_type = std::initializer_list<T>;

    using iterator = pointer;
    using const_iterator = const_pointer;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    small_vector()
        : m_capacity(0)
		, m_count(0)
		, m_data(nullptr)
    {
    }

    explicit small_vector(size_t count)
        : small_vector()
    {
        resize(count);
    }

    small_vector(init_list_type l)
        : small_vector()
    {
        assign_impl(l);
    }

	small_vector(const small_vector& v);

    small_vector(small_vector&& v) noexcept
        : m_capacity(v.m_capacity)
        , m_count(v.m_count)
        , m_data(v.m_data)
    {
        v.m_capacity = 0;
        v.m_data = nullptr;
        v.m_count = 0;
    }

	~small_vector();

	small_vector& operator=(const small_vector& v);

	small_vector& operator=(small_vector&& v) noexcept;

	void assign(size_type count, const T& value);

	void assign(init_list_type l);

    const_reference at(size_type i) const
    {
        SMALL_VECTOR_BOUNDS_CHECK(i);
        return *(m_data + i);
    }

    reference at(size_type i)
    {
        SMALL_VECTOR_BOUNDS_CHECK(i);
        return *(m_data + i);
    }

    const_reference operator[](size_type i) const
    {
        return at(i);
    }

    reference operator[](size_type i)
    {
        return at(i);
    }

    const_reference front() const
    {
        return at(0);
    }

    reference front()
    {
        return at(0);
    }

    const_reference back() const
    {
		assert(m_count >= 1);
		return *(m_data + m_count - 1);
    }

    reference back()
    {
		assert(m_count >= 1);
		return *(m_data + m_count - 1);
    }

    const_pointer data() const noexcept
    {
        return m_data;
    }

    pointer data() noexcept
    {
        return m_data;
    }

    // iterators
    iterator begin() noexcept
    {
        return m_data;
    }

    const_iterator begin() const noexcept
    {
        return m_data;
    }

    const_iterator cbegin() const noexcept
    {
        return m_data;
    }

    iterator end() noexcept
    {
        return m_data + m_count;
    }

    const_iterator end() const noexcept
    {
        return m_data + m_count;
    }

    const_iterator cend() const noexcept
    {
        return m_data + m_count;
    }

    reverse_iterator rbegin() noexcept
    {
        return reverse_iterator(end());
    }

    const_reverse_iterator rbegin() const noexcept
    {
        return const_reverse_iterator(end());
    }

    const_reverse_iterator crbegin() const noexcept
    {
        return const_reverse_iterator(end());
    }

    reverse_iterator rend() noexcept
    {
        return reverse_iterator(begin());
    }

    const_reverse_iterator rend() const noexcept
    {
        return const_reverse_iterator(begin());
    }

    const_reverse_iterator crend() const noexcept
    {
        return const_reverse_iterator(begin());
    }

    // capacity
    bool empty() const noexcept
    {
		return m_count == 0;
    }

    size_t size() const noexcept
    {
        return m_count;
    }

    size_t max_size() const noexcept
    {
        return std::numeric_limits<size_type>::max();
    }

	void reserve(size_type new_cap);

	size_t capacity() const noexcept
    {
        return m_capacity;
    }

	void shrink_to_fit();

    // modifiers
	void clear() noexcept;

	iterator insert(const_iterator position, const T& val);

	iterator insert(const_iterator position, T&& val);

	iterator insert(const_iterator position, size_type count, const T& val);

	iterator insert(const_iterator position, init_list_type l);

	iterator erase(const_iterator position);

	iterator erase(const_iterator first, const_iterator last);

	void push_back(const_reference val);

	void push_back(T&& val);

	void pop_back();

	void resize(size_type n, const T& v);

	void resize(size_type n);

private:
	void assign_impl(size_type count, const T& value);

	void assign_impl(init_list_type l);

	T* m_data;
	size_type m_capacity;
	size_type m_count;
};

template<typename T>
bool operator==(const small_vector<T>& a, const small_vector<T>& b)
{
    if (a.size() != b.size())
    {
        return false;
    }

    for (size_t i = 0; i < a.size(); ++i)
    {
        if (!(a[i] == b[i]))
            return false;
    }

    return true;
}

template<typename T>
bool operator!=(const small_vector<T>& a, const small_vector<T>& b)
{
    return !operator==(a, b);
}

} // namespace 

#endif
