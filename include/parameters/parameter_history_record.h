/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_HISTORY_H_
#define _LIB_PARAMS_HISTORY_H_

#include <parameters/dll_export_helper.h>
#include <parameters/parameter_class_fundamentals.h>
#include <parameters/parameter_access_metrics.h>

#include <cstdint>
#include <memory>
#include <concepts>
#include <any>

namespace parameters {

	class Param;
	class ParamsVector;

	// History
	//
	// Param value history is a stack of recorded Param values, (obviously) starting with the *default value*
	// and ending with the *current value*.
	//
	// You can *push* and *pop* historic events, where push records the current value and pop restores the
	// latest historic value back into the current value.
	//
	// Incidentally, statistics are tracked per historic period, i.e. *push* will record a copy of the current
	// access statistics, while *pop* will discard the latest, current access statistics by restoring the
	// statistics as they were recorded for the popped historic value.
	//
	// Example Use:
	// 
	// This facilitates "experimental use" of Params which is not counted in the grand theme of things by
	// first setting up the Params as you'ld want for regular operations. Then, when you start an
	// "experimental episode", e.g. trying a few Param values and benchmarking them (using MCMC or other
	// mechanisms), you *push* a historic event: the Param value and statistics are copied (pushed)
	// onto the history stack and you are free to do with and *to* the Param value whatever you like during
	// the experiment.
	// Then, once the experiment has completed, you may with to KEEP or DISCARD the current Param value
	// (which possibly represents the "best" Param value coming out of this experiment!) by keeping the
	// historic record as-is or by *popping* the history stack, restoring the Param value from before
	// the start of the statistics.
	//
	// To further facilitate experiments and other usage, we support nested historic episodes, i.e.
	// you can *pop* a single historic event or *rewind* to a known older historic state (which is equivalent
	// to popping one or more historic events recorded in the history stack).
	// This is why the *push* operation returns an integer index into the history stack: this may be
	// recorded by the caller and used later on for rewinding to the Param state as it was just before the
	// *push* action.
	//

	namespace internal {

		// virtual base base serving as the base to derive from in any derived parameter type.
		// Used for storing/recovering any parameter's actual and default values, as they were at the time of
		// the snapshot...
		class PARAMLIB_DLL_API HistoryRecordValueSnapshotBase {
		protected:
			friend class ::parameters::Param;

			HistoryRecordValueSnapshotBase() = default;
			//
			// THOUGHT: wwe don't really need the virtual destructor as the only one that's allowed to create
			// and *destroy* the HistoryRecordValueSnapshotBase / HistoryRecordValueSnapshot instance is
			// the Param that created that one!
			//
			// To help facilitate this design goal, this particular class is placed in the 'internal' namespace,
			// Param is declared a friend and all access is 'protected'.
			//
			// Oh, wait!! Won't we need it when we code this thing as a multi-purpose arbitrary type value store?
			// Nope, the argument stands: every user will know exactly what they put in here and will only ever
			// attempt to get the same thing out. So we can safely leave this to the befriended implementation. ;-)
			// Of course, pedantic language lawyers won't agree, but this is the absolute smallest memory
			// footprint we'll get, without any real loss of code quality IMO: we have a fully-protected class
			// that's tightly coupled to a single BFF: it's class Param-derived buddy parameter type.
			//
			// The trick here is that we will always only a 'small value instance' (iff `HistoryRecordValueSnapshot<T>`
			// happens to be small and suitable enough, *or* have the parameter allocate the snapshot copy
			// on the heap and merely store a pointer to it in here, while the friend's `Param::clear_history()` will
			// be responsible for taking care of proper cleanup, so there's no heap leakage for those
			// parameter types that have those bigger value demands.
			//
			/* virtual */ ~HistoryRecordValueSnapshotBase() = default;

			// Note that any HistoryRecordValueSnapshot is MOVABLE but NOT COPYABLE: we apply this restriction
			// to it to help support custom object type parameters, where *copying* the value might not
			// be desirable.
			// Meanwhile, the intended use (in the HistoryStack) should be perfectly fine and doable with
			// a move-only snapshot instance for every parameter, so this isn't a real limitation per se.
			HistoryRecordValueSnapshotBase(const HistoryRecordValueSnapshotBase &src) = delete;
			HistoryRecordValueSnapshotBase(HistoryRecordValueSnapshotBase &&src) noexcept = default;
			HistoryRecordValueSnapshotBase& operator =(const HistoryRecordValueSnapshotBase &src) = delete;
			HistoryRecordValueSnapshotBase& operator =(HistoryRecordValueSnapshotBase &&src) noexcept = default;

		protected:
			// actual_value
		};

		// each Param type provides its own snapshot derivative --> Param<T>::HistoryRecordValueSnapshot
		template<typename T>
		class HistoryRecordValueSnapshot: public HistoryRecordValueSnapshotBase {
		protected:
			friend class ::parameters::Param;
		public: // ^^^^ In the words of the standard: "Friendship is neither inherited nor transitive." See n4659, the last draft of the C++17 standard, Chapter 14.3 "Friends", paragraph 10.

			using ValueType = T;

			HistoryRecordValueSnapshot(const T &v): value(v) {}
			/* virtual */ ~HistoryRecordValueSnapshot() = default;

			HistoryRecordValueSnapshot(const HistoryRecordValueSnapshot &src) = delete;
			HistoryRecordValueSnapshot(HistoryRecordValueSnapshot &&src) noexcept = default;
			HistoryRecordValueSnapshot& operator =(const HistoryRecordValueSnapshot &src) = delete;
			HistoryRecordValueSnapshot& operator =(HistoryRecordValueSnapshot &&src) noexcept = default;

			T value;	// a fresh copy of the parameter value, to be kept in the HistoryStack.
		};

	} // namespace: internal


	// The HistoryRecord is the representation of each Param's snapshot that's suitable for general use.
	//
	// It stores one HistoryRecordValueSnapshot value/instance in a type-agnostic way, plus a few other
	// bits as is deemed necessary by libparameters.
	//
	// DESIGN DETAIL:
	// Aye, at some point we were using [`std::any`](https://en.cppreference.com/w/cpp/utility/any.html)
	// for storing that parameter-type-specific value, but it turns out that while `std::any` is nice,
	// it adds a metric shit-ton of metadata storage cost, including a SBO feature that *we* don't need:
	// we can roll our own, without even the need to keep type info: our friend Param(derivative) will
	// take care of it all: see get_snapshot() / destroy_snapshot() virtual methods in Param et al.
	//

	//
	// KEY OBSERVATION: the derived type specializations SHOULD NOT add storage cost to the base class:
	// our 'history stack' uses a std::vector of these ParamValueSnapshotStore buggers and reckons
	// there's only some run-time indirection cost for larger/non-native types which do not match
	// the is_smaller_than_C_pointer_type<T> concept!
	//
	// The reason why everyone in the Param hierarchy has this somewhat convoluted shapshot record store
	// mechanism is because so can have a generic API in the Param base class: *that* necessitates
	// a one-size-fits-all approach... unless we turn the entire API into a `virtual` things, PLUS
	// having the advanced API bits which make HistoryRecords directly visible to the outside world
	// moved into each Param derivative itself as a parameter-type bespoke API thing... which
	// moves the complexity of dealing with snapshot *content* reporting/display/diagnostics to
	// the management layer a.k.a. *userland*. Not the nicest way of going about it, but I'd
	// rather like this convoluted snapshot storage code *gone*!
	//

	class HistoryRecord;
	using HistoryRecordPtr = HistoryRecord *;

	class PARAMLIB_DLL_API HistoryRecord final {
	public:
		HistoryRecord() = default;

		template <typename T>
			requires is_bool_type<T>
		HistoryRecord(access_counts_t access_counts_arg, const T value_arg)
			: access_counts(access_counts_arg) /* , value(value_arg) */
		{
			static_assert(std::same_as<T, bool>);
			value.b = value_arg;
		}
		template <typename T>
			requires std::is_enum_v<T>
		HistoryRecord(access_counts_t access_counts_arg, const T value_arg)
			: access_counts(access_counts_arg) /* , value(value_arg) */
		{
			// cast any enum to int64_t:
			//
			// error C2440: 'reinterpret_cast': cannot convert from 'const int64_t' to 'tesseract::PageSegMode'
			//              Conversion to enumeration type requires an explicit cast (static_cast, C-style cast or parenthesized function-style cast)
#if 0
			value.i = reinterpret_cast<int64_t>(value_arg);
#else
			value.i = static_cast<int64_t>(value_arg);
#endif
		}
		template <typename T>
			requires requires {
				requires std::is_floating_point_v<T>;
				requires std::same_as<T, float>;
			}
		HistoryRecord(access_counts_t access_counts_arg, const T value_arg)
			: access_counts(access_counts_arg) /* , value(value_arg) */
		{
			value.f = value_arg;
		}
		template <typename T>
			requires requires {
				requires std::is_floating_point_v<T>;
				requires !std::same_as<T, float>;
			}
		HistoryRecord(access_counts_t access_counts_arg, const T value_arg)
			: access_counts(access_counts_arg) /* , value(value_arg) */
		{
			value.d = static_cast<double>(value_arg);
		}
		template <typename T>
			requires requires {
				requires std::is_integral_v<T>;
				requires std::is_unsigned_v<T>;
				requires !is_bool_type<T>;
			}
		HistoryRecord(access_counts_t access_counts_arg, const T value_arg)
			: access_counts(access_counts_arg) /* , value(value_arg) */
		{
			static_assert(std::is_nothrow_convertible_v<T, uint64_t>);
			value.u = static_cast<uint64_t>(value_arg);
		}
		template <typename T>
			requires requires {
				requires std::is_integral_v<T>;
				requires std::is_signed_v<T>;
				requires !is_bool_type<T>;
			}
		HistoryRecord(access_counts_t access_counts_arg, const T value_arg)
			: access_counts(access_counts_arg) /* , value(value_arg) */
		{
			static_assert(std::is_nothrow_convertible_v<T, int64_t>);
			value.i = static_cast<int64_t>(value_arg);
		}
		template <typename T>
		requires requires {
			requires !std::is_arithmetic_v<T>;
			requires !std::is_enum_v<T>;
		}
		HistoryRecord(access_counts_t access_counts_arg, const T *value_arg)
			: access_counts(access_counts_arg) /* , value(value_arg) */
		{
			value.ref = static_cast<const void *>(value_arg);
		}
#if 0
		HistoryRecord(access_counts_t access_counts_arg, const std::any &value_arg)
			: access_counts(access_counts_arg) /* , value(value_arg) */
		{}
#endif

		// and the corresponding fetch operation, for the value component:

		template <typename T>
			requires is_bool_type<T>
		T get_value(void) const {
			return value.b;
		}
		template <typename T>
			requires std::is_enum_v<T>
		T get_value(void) const {
			// cast any enum to int64_t:
			//
			// error C2440: 'reinterpret_cast': cannot convert from 'const int64_t' to 'tesseract::PageSegMode'
			//              Conversion to enumeration type requires an explicit cast (static_cast, C-style cast or parenthesized function-style cast)
#if 0
			return reinterpret_cast<T>(value.i);
#else
			return static_cast<T>(value.i);
#endif
		}
		template <typename T>
			requires requires {
				requires std::is_floating_point_v<T>;
				requires std::same_as<T, float>;
			}
		T get_value(void) const {
			return value.f;
		}
		template <typename T>
			requires requires {
				requires std::is_floating_point_v<T>;
				requires !std::same_as<T, float>;
			}
		T get_value(void) const {
			return value.d;
		}
		template <typename T>
			requires requires {
				requires std::is_integral_v<T>;
				requires std::is_unsigned_v<T>;
				requires !is_bool_type<T>;
			}
		T get_value(void) const {
			return static_cast<T>(value.u);
		}
		template <typename T>
			requires requires {
				requires std::is_integral_v<T>;
				requires std::is_signed_v<T>;
				requires !is_bool_type<T>;
			}
		T get_value(void) const {
			return static_cast<T>(value.i);
		}
		template <typename T>
		requires requires {
			requires !std::is_arithmetic_v<T>;
			requires !std::is_enum_v<T>;
		}
		const T* get_value(void) const {
			return reinterpret_cast<const T *>(value.ref);
		}

		access_counts_t access_counts{};

		// This is the bit that's highly dependent on the actual parameter TYPE: each type will have its own
		// value size & storage requirements.
		//
		// The extra indirection through the deref=pointer adds a run-time costs to accessing those stored values,
		// but also, **and more importantly**, allows us to collect these HistoryRecordBase instances in any
		// std::vector, std::stack or similar collector serving as the history stack/storage du jour!
		// 
		// This is why we defined a HistoryRecordValueSnapshotBase virtual base class above: every parameter
		// type will have derive its own dedicated subclass and fill/restore from it by way of the virtual
		// methods provided further below.
		//
		// EDIT: there's some additional Smart Alec-ing going on here, see ParamValueSnapshotStore
		// for more info.
#if 01
		// Small Value Optimization, specifically geared towards our particular use. See the design notes
		// above at the ParamValueSnapshotStoreBase + ParamValueSnapshotStore definition.
		union {
			bool b;
			uint64_t u;
			int64_t i;
			float f;
			double d;
			const void *ref;
		} value{};
#else
		std::any value{};
#endif
	};

	// -----------------------------------------------------------------------------------------

} // namespace 

#endif
