/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_HISTORY_H_
#define _LIB_PARAMS_HISTORY_H_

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



	// The HistoryRecord is the representation of each Param's snapshot that's suitable for general use.
	//
	// It stores one snapshot value/instance in a type-bespoke way, plus a few other
	// bits as is deemed necessary by libparameters.
	//

	//
	// Having a type-bespoke HistoryRecord like this implies the advanced APIs in Param which attempt
	// to make the HistoryRecord content available for outside inspection and reporting just got more
	// complicated, or rather: the using layer has more work to do to consolidate the various types'
	// values during rapportage production. Alas, the benefit of this change is our core code just got
	// a whole lot simpler. C++/23 template concepts and constraints are cute, but no fun to get
	// perfect, either! ;-)
	// 

	template <typename V>
	class HistoryRecord final {
	public:
		HistoryRecord() = default;
		~HistoryRecord() = default;

		// Note that any HistoryRecord is MOVABLE but NOT COPYABLE: we apply this restriction
		// to it to help support custom object type parameters, where *copying* the value might not
		// be desirable.
		// Meanwhile, the intended use (in the HistoryStack) should be perfectly fine and doable with
		// a move-only snapshot instance for every parameter, so this isn't a real limitation per se.
		HistoryRecord(const HistoryRecord &src) = delete;
		HistoryRecord(HistoryRecord &&src) noexcept = default;
		HistoryRecord& operator =(const HistoryRecord &src) = delete;
		HistoryRecord& operator =(HistoryRecord &&src) noexcept = default;

		// ----------------------------------------------------------------------------------

		using ValueType = V;

		// make these templated constructors exist only for the applicable type:

		// suitable for ValueTypedParam & SmallValueTypedParam:
		template <typename T>
			requires requires {
				requires is_simple_value_type<T>;
				requires std::same_as<T, ValueType>;
			}
		HistoryRecord(access_counts_t access_counts_arg, const T value_arg)
			: access_counts(access_counts_arg), value(value_arg)
		{}
		// The other Param derivatives are assumed to be larger, non-native
		// value types, which should communicate their value *by reference*
		// rather than *by value*:
		template <typename T>
			requires requires {
				requires !is_simple_value_type<T>;
				requires std::same_as<T, ValueType>;
			}
		HistoryRecord(access_counts_t access_counts_arg, const T &value_arg)
			: access_counts(access_counts_arg), value(value_arg)
		{}

		// and the corresponding fetch operation, for the value component:

		template <typename T>
			requires requires {
				requires is_simple_value_type<T>;
				requires std::same_as<T, ValueType>;
			}
		T get_value(void) const {
			return value;
		}
		template <typename T>
			requires requires {
				requires !is_simple_value_type<T>;
				requires std::same_as<T, ValueType>;
			}
		const T& get_value(void) const {
			return value;
		}

		access_counts_t access_counts{};

		// This is the bit that's highly dependent on the actual parameter TYPE: each type will have its own
		// value size & storage requirements.
		ValueType value{};
	};

	// -----------------------------------------------------------------------------------------

} // namespace 

#endif
