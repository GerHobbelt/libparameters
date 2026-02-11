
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

#if 0

	historic_snapshot_index_t Param::push_historic_event(std::string_view title) {
		// TODO
		return 0;
	}

	void Param::pop_historic_event(historic_snapshot_index_t event) {
		// TODO
	}

	historic_snapshot_index_t Param::get_current_historic_event_index(void) const noexcept {
		// TODO
		return 0;
	}

	const HistoryRecord &Param::get_historic_event(historic_snapshot_index_t event) const {
		// TODO
		static HistoryRecord rec{};
		return rec;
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
	std::vector<HistoryRecordPtr> Param::get_historic_statistics(historic_snapshot_index_t start_index, historic_snapshot_index_t end_index) {
		// TODO
		return {};
	}

	void Param::clear_history(void) {
		// TODO
	}

#endif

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

