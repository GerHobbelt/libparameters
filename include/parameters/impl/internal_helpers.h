
#ifndef _LIB_PARAMS_IMPL_HELPERS_H_
#define _LIB_PARAMS_IMPL_HELPERS_H_

#include <parameters/dll_export_helper.h>

#include <type_traits>

#include <cassert>
#include <cstdint>
#include <string>

namespace parameters {

	template <class T, class V>
	concept same_value_type_without_implicit_conversion = requires (T c, V v) {
		//requires std::is_nothrow_convertible< std::decay_t<V>, T >::value;

		// related: https://stackoverflow.com/questions/58509147/why-does-same-as-concept-check-type-equality-twice
		//
		// Here I first had coded this using
		//     std::is_same_v<T, V>
		// which turns out to pass everything through, so WTF?!?! --> only std::same_as
		// seems to do the job. Probably for this reason, but then it's still WTF anyhow...
		//
		requires std::same_as<std::decay_t<T>, std::decay_t<V>>;
		requires std::same_as<T, V>;

		requires !std::is_null_pointer_v< std::decay_t<V> >;
		true;
	};


	// https://en.cppreference.com/w/cpp/types/decay.html
	template<typename T, typename U>
	constexpr bool is_decay_equ = std::is_same_v<std::decay_t<T>, U>;

	template <typename T>
	concept is_bool_type = requires(T x) {
		requires is_decay_equ<T, bool>;
		requires true;
	};

	// Check if type T is a 'simple type which fits in the same space as a C data pointer', i.e.
	// - is type T nothrow_copyable & constructable? (all of bool, char, int, float, double, enum are!)
	// - does the type fit in the same space as a `void *` pointer?

	template<typename T>
	concept is_simple_value_type = requires(T x) {
		requires std::is_trivially_constructible_v<T>;
		requires std::is_trivially_copy_constructible_v<T>;
		requires std::is_trivially_move_constructible_v<T>;
		//requires std::is_trivially_assignable_v<T, T>;
		requires std::is_trivially_copy_assignable_v<T>;
		requires std::is_trivially_move_assignable_v<T>;
		requires std::is_trivially_destructible_v<T>;
		requires std::is_trivially_copyable_v<T>;
		requires !std::is_void_v<T>;
		requires !std::is_null_pointer_v<T>;
		requires sizeof(T) <= sizeof(void *);
	};


	// -- local helper functions --

	// increment value, prevent overflow, a.k.a. wrap-around, i.e. clip to maximum value
	template <class T>
	requires requires(T x) {
		requires std::is_unsigned<T>::value;
		x++;
		x--;
	}
	static inline void safe_inc(T& sum) {
		sum++;
		// did a wrap-around just occur? if so, compensate by rewinding to max value.
		if (sum == T(0))
			sum--;
	}

	// calculate delta of two unsigned values, prevent overflow, a.k.a. wrap-around, i.e. clip sum to lowest/highest delta value.
	// 
	// safe_diff(v1, v2) --> (v2 - v1)
	//
	template <class T, class S = std::make_signed_t<T> >
	requires requires(T x, T y, S z) {
		requires std::is_unsigned<T>::value;
		requires std::is_signed< std::make_signed_t<T> >::value;
		requires std::is_signed< S >::value;
		requires std::numeric_limits<S>::lowest;
		requires std::numeric_limits<S>::max;
		y - x;
		x - y;
		x += z;
	}
	static inline S safe_diff(const T v1, const T v2) {
		// conditional check is shaped to work in overflow conditions
		
		//using S = std::make_signed_t<T>;
		constexpr S dmax = std::numeric_limits<S>::max;
		constexpr S dmin = std::numeric_limits<S>::lowest;
		// when does overflow occur?
		// - when the absolute distance between v1 and v2 is larger than dmax.
		// 
		// meanwhile remember:
		//     abs(dmin) > dmax
		if (v2 >= v1) {
			T delta = v2 - v1;
			if (delta > dmax)
				delta = dmax;
			S d = S(delta);		// no loss of information as we prevented overflow to occur in here.
			return d;
		}
		else {
			// v2 < v1   ==>   v1 > v2
			T delta = v1 - v2;
			if (delta > dmax)
				delta = dmax;
			S d = S(delta);		// no loss of information as we prevented overflow to occur in here.
			return -d;
		}
	}

	// add value to sum, prevent overflow, a.k.a. wrap-around, i.e. clip sum to maximum value
	template <class SumT, class ValT>
	requires requires(SumT s, ValT v) {
		requires std::is_unsigned<SumT>::value;
		requires std::is_unsigned<ValT>::value;
		requires std::numeric_limits<SumT>::max;
		s += v;
	}
	static inline void safe_add(SumT &sum, const ValT value) {
		// conditional check is shaped to work in overflow conditions
		//
		// Since the ADD operation is unsigned, it can only produce a LARGER value.
		// wrap-around i.e. overflow has occurred when the result is SMALLER than the original.
		SumT t = sum + value;
		if (t < sum) 
			sum = std::numeric_limits<SumT>::max;
		else
			sum = t;
	}

	template<class TheEventHandlers>
	static inline TheEventHandlers remixTheEventHandlers(const TheEventHandlers &src, const TheEventHandlers &dflt) {
		return {
				.on_modify_f = (src.on_modify_f ? src.on_modify_f : dflt.on_modify_f),
				.on_parse_f = (src.on_parse_f ? src.on_parse_f : dflt.on_parse_f),
				.on_format_f = (src.on_format_f ? src.on_format_f : dflt.on_format_f)
		};
	}

	template<class TheEventHandlers>
	static inline TheEventHandlers remixTheVectorEventHandlers(const TheEventHandlers &src, const TheEventHandlers &dflt) {
		return {
				.on_modify_f = (src.on_modify_f ? src.on_modify_f : dflt.on_modify_f),
				.on_parse_f = (src.on_parse_f ? src.on_parse_f : dflt.on_parse_f),
				.on_vec_parse_f = (src.on_vec_parse_f ? src.on_vec_parse_f : dflt.on_vec_parse_f),
				.on_format_f = (src.on_format_f ? src.on_format_f : dflt.on_format_f)
		};
	}

	// --- end of helper functions set ---

}   // namespace

#endif
