/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_HISTORY_STORE_H_
#define _LIB_PARAMS_HISTORY_STORE_H_

#include <parameters/parameter_class_fundamentals.h>
#include <parameters/parameter_history_record.h>
#include <parameters/parameter_access_metrics.h>
#include <parameters/parameter_class_base.h>

#include <cstdint>
#include <memory>
#include <concepts>
#include <any>

namespace parameters {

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



		// Push event onto the history stack.
		// 
		// Return the index to the previous state, as it was before the *push*,
		// which MAY be passed to `pop_historic_event()` at the end of the event's code chunk.
		//
		// > NOTE that the returned event index is always larger than zero: a 'zero' history index signifies
		// > "no history snapshot available" in our API.
		//
		// This allows one to code simple push/pop sequences like these:
		// 
		//     ... // []
		//     int a = push_historic_event();
		//     ... // [a]
		//     int b = push_historic_event();
		//     ... // [a, b]
		//     pop_historic_event(b);  // pops the 'b' event, eqv. to `pop_historic_event();` at this moment in run-time.
		//     ... // [a]
		//     pop_historic_event(a);  // pops the 'a' event, eqv. to `pop_historic_event();` at this moment in run-time.
		//     ... // []
		//     
	virtual historic_snapshot_index_t push_historic_event(void) = 0;

	// Pop one historic event. When the history stack is empty, the operation is a no-op.
	//
	// When the `event` parameter is used, this call is equivalent to `rewind_history_to(event)`.
	virtual void pop_historic_event(historic_snapshot_index_t event = 0) = 0;

	void rewind_history_to(historic_snapshot_index_t event) {
		pop_historic_event(event);
	}

	// NOTE: produces the index of the last available historic snapshot.
	// Returns 0 when there's no history available.
	virtual historic_snapshot_index_t get_current_historic_event_index(void) const noexcept = 0;

#if 0
	const HistoryRecord &get_historic_event(historic_snapshot_index_t event) const;
#endif

	// Produce the individual statistics of the history states in the given range.
	// 
	// This is a useful utility when you wish to know/report the usage statistics of the historic events
	// you're about to pop:
	//
	//     auto records = get_historic_statistics(index);
	//     rewind_history_to(index);
	//     report_on_experiment_XYZ(records, ...);
	//
	// The `end_index` historic event is excluded for the reported range: this is congruent with
	// usual range specs as done elsewhere: *inclusive* start marker, *exclusive* end marker.
	//
	// Out of range historic event indexes are clipped to the available range.
	std::vector<HistoryRecordPtr> get_historic_statistics(historic_snapshot_index_t start_index = 1, historic_snapshot_index_t end_index = std::numeric_limits<historic_snapshot_index_t>::max()) {
		if (start_index == 0)
			start_index = 1;
		if (end_index == 0) {
			throw std::invalid_argument("end_index must be 1 or greater; history snapshot indexes are 1-based and you cannot specify a *negative* amount of history to fetch!");
		}
		if (history_) {
			// note: specified indexes are 1-based, hence we need to correct for that in the code below.
			std::vector<HistoryRecord> &h = *history_;
			assert(history_->size() + 1 <= std::numeric_limits<historic_snapshot_index_t>::max());
			historic_snapshot_index_t endidx = std::min(end_index, historic_snapshot_index_t(history_->size() + 1));
			endidx--;
			start_index--;
			auto len = endidx - start_index;
			std::vector<HistoryRecordPtr> rv{};
			rv.reserve(len);
			for (historic_snapshot_index_t idx = start_index; idx < endidx; len++) {
				rv.push_back(&h[idx]);
			}
			return rv;
		}
		// otherwise: empty result :: NIL
		return {};
	}

	void clear_history(void) {
		if (history_) {
			for (HistoryRecord& elem : *history_) {
				destroy_snapshot(elem);
			}
			delete history_;
			history_ = nullptr;
		}
	}

	// -----------------------------------------------------------------------------------------

	virtual HistoryRecord get_snapshot(void) const = 0;
	virtual bool reset_to_snapshot(const HistoryRecord &data) = 0;
#if 0
	virtual void destroy_snapshot(const HistoryRecord* &ref) = 0;   // unfortunetaly: not so easy to code clear_history() then...
#else
	virtual void destroy_snapshot(HistoryRecord &ref) = 0;
#endif







	// -----------------------------------------------------------------------------------------

} // namespace 

#endif
