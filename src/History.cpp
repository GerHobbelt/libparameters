
#include <parameters/parameters.h>

#include "internal_helpers.hpp"


namespace parameters {

	/*
	
	DECL_FMT_FORMAT_PARAMOBJTYPE(Param);

	DECL_FMT_FORMAT_PARAMOBJTYPE(Int8Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(Int16Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(Int32Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(Int64Param);

	DECL_FMT_FORMAT_PARAMOBJTYPE(UInt8Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(UInt16Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(UInt32Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(UInt64Param);

	DECL_FMT_FORMAT_PARAMOBJTYPE(FloatParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(DoubleParam);

	DECL_FMT_FORMAT_PARAMOBJTYPE(BoolParam);

	DECL_FMT_FORMAT_PARAMOBJTYPE(StringParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(WStringParam);

	DECL_FMT_FORMAT_PARAMOBJTYPE(StringSetParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(BoolSetParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(IntSetParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(FloatSetParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(DoubleSetParam);

	*/


	// ----------------------------------------------------------------------------------

	int Param::push_historic_event(const std::string &title) {
		// TODO
		return 0;
	}

	// Push `title` event onto the history stack, if `title` is not already the currently active event.
	// 
	// Return the index to the previous state, as it was before the *push*. This allows one to
	// code simple push_if/pop sequences like these:
	// 
	//     ... // []
	//     int a = push_historic_event("a");
	//     ... // [a]
	//     int b = push_historic_event_if_not_yet_current("b");
	//     ... // [a, b]
	//     int b2 = push_historic_event_if_not_yet_current("b"); // will not push another 'b' event!
	//     assert(b2 == b + 1);
	//     ... // [a, b]
	//     pop_historic_event(b2); // does not pop an event as we are already/still at level b2.
	//     ... // [a, b]
	//     pop_historic_event(b);  // pops the 'b' event, eqv. to `pop_historic_event();` at this moment in run-time.
	//     ... // [a]
	//     pop_historic_event(a);  // pops the 'a' event, eqv. to `pop_historic_event();` at this moment in run-time.
	//     ... // []
	//     
	int Param::push_historic_event_if_not_yet_current(const std::string &title) {
		// TODO
		return 0;
	}

	// Pop one historic event. When the history stack is empty, the operation is a no-op.
	//
	// When the `event` parameter is used, this call is equivalent to `rewind_history_to(event)`.
	void Param::pop_historic_event(int event) {
		// TODO
	}

	int Param::get_current_historic_event_index() const noexcept {
		// TODO
		return 0;
	}

	const Param::HistoryRecordBase & Param::get_current_basic_historic_event(int event) {
		// TODO
		return get_current_historic_event(event);
	}

	const Param::HistoryRecord & Param::get_current_historic_event(unsigned int event) {
		// TODO
		return {};
	}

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
	std::vector<Param::HistoryRecordBase> Param::get_basic_historic_statistics(int start_index, int end_index) {
		// TODO
		get_historic_statistics(start_index, end_index);
		return {};
	}

	std::vector<Param::HistoryRecord> Param::get_historic_statistics(int start_index, int end_index) {
		// TODO
		return {};
	}

	void Param::clear_history() {
		// TODO
	}

	// ===========================================================================================




} // namespace tesseract


/*
TODO:

========== Build completed at 22:38 and took 15.629 seconds ==========



plus double definitions thanks to amalgamate and friends:



Build started at 02:13...
1>------ Build started: Project: libparameters, Configuration: Debug x64 ------
1>History.cpp
1>libparameters.vcxproj -> Z:\lib\tooling\qiqqa\MuPDF\platform\win32\bin\Debug-Unicode-64bit-x64\libparameters.lib
1>Done building project "libparameters.vcxproj".



*/

