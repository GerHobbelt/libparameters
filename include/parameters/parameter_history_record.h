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
	class ParamValueSnapshotStore;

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

	// virtual base base serving as the base to derive from in any derived parameter type.
	// Used for storing/recovering any parameter's actual and default values, as they were at the time of
	// the snapshot...
	class HistoryRecordValueSnapshotBase {
	public:
		HistoryRecordValueSnapshotBase() = default;
		virtual ~HistoryRecordValueSnapshotBase() = default;

	protected:
		// actual_value
	};

	// declared and defined elsewhere:
	//
	// DESIGN TODO: move this into the Param derivatives: each type should provide its own snapshot derivative!
	// --> Param<T>::HistoryRecordValueSnapshot
#if 01
	template<typename T>
	class HistoryRecordValueSnapshot: public HistoryRecordValueSnapshotBase {
	public:
		using ValueType = T;

		HistoryRecordValueSnapshot(const T &v): value(v) {}
		// ...
		T value;
	};
#else
	template<typename T>
	class HistoryRecordValueSnapshot;
#endif



	class HistoryRecord;
	using HistoryRecordPtr = HistoryRecord *;

	class HistoryRecord final {
	protected:
		using cstring = internal::cstring;

		// `title` is an optional bit of info: when no title (or empty title) was provided when the historic snapshot
		// was created, then that implies we DO NOT have a specific title in mind and merely wish to refer to the
		// historic snapshot by way of its associated numeric index value.
		cstring _title{};

	public:
		HistoryRecord() = default;
		HistoryRecord(std::string_view title_arg, access_counts_t access_counts_arg, const std::any &value_arg)
			: _title(title_arg), access_counts(access_counts_arg), value(value_arg)
		{}
		HistoryRecord(const char *title_arg, access_counts_t access_counts_arg, const std::any &value_arg)
			: _title(title_arg), access_counts(access_counts_arg), value(value_arg)
		{}

		std::string_view title(void) const noexcept {
			return _title.view();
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
#if 0
		ParamValueSnapshotStore value{};
#else
		std::any value{};
#endif
	};

	// -----------------------------------------------------------------------------------------

} // namespace 

#endif
