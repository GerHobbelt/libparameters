
#include <parameters/parameters.h>
#include <parameters/helpers.h>

#include "internal_helpers.hpp"

// an example only...

using namespace parameters;

namespace {

	//
	// STAGE #1
	// 
	// DECLARE the custom parameter type (and it dummy fundamental referenced object + assistant object)
	//

	struct SampleObjType {
		int a;
		int b;

#if 01
		bool operator != (const SampleObjType & alt) const noexcept {
			// dummy code
			return a != alt.a;
		}
		bool operator == (const SampleObjType & alt) const noexcept {
			// dummy code
			return a == alt.a;
		}
#endif

		bool is_not_equal(const SampleObjType & alt) const noexcept {
			// dummy code
			return a != alt.a;
		}
	};

	static bool equal_to(const SampleObjType &&alt1, const SampleObjType &&alt2) noexcept {
		// dummy code
		return alt1.a == alt2.a;
	}


	struct SampleObjAssistantType {
		void *x;
		void *y;
	};

	// plus the parameter type template instantiation itself: very handy using `using`:

	using SampleObjSetParam = VectorTypedParam<SampleObjType, SampleObjAssistantType, ParamType(ParamType::CUSTOM_SET_PARAM_1 + 1) /* fix error C2440: 'specialization': cannot convert from 'int' to 'parameters::ParamType' */>;

	// helper type

#if 01
	using SampleObjVecType = std::vector<SampleObjType>;
#else
	using SampleObjVecType = SampleObjSetParam::ValueType;
#endif

	////////////////////////////////////////////////////////////////////////////////////////////////

	//
	// STAGE #2
	// 
	// DEFINE the essential callback functions (on_modify, on_validate, on_parse, on_format handlers)
	//

	void SampleObj_ParamOnModifyFunction(SampleObjSetParam &target, const SampleObjVecType &old_value, SampleObjVecType &new_value, const SampleObjVecType &default_value) {
		// dummy
	}

	void SampleObj_ParamOnValidateFunction(SampleObjSetParam &target, const SampleObjVecType &old_value, SampleObjVecType &new_value, const SampleObjVecType &default_value) {
		// dummy
	}

	void SampleObj_ParamOnParseFunction(SampleObjSetParam &target, SampleObjVecType &new_value, const std::string &source_value_str, unsigned int &pos) {
		// dummy
	}

	std::string SampleObj_ParamOnFormatFunction(const SampleObjSetParam &source, const SampleObjVecType &value, const SampleObjVecType& default_value, ValueFetchPurpose purpose) {
		return "dummy";
	}

	// plus a little hacky 'me iz empty/zero value' for use in the constructors below:
	static const SampleObjVecType nil{};

}  // namespace



//
// WARNING
//
// MSVC barfs a hairball when we try to define this class (= template instantion) in the anonymous namespace, so we temporarily turn on the original namespace for this:
//


namespace parameters {

	////////////////////////////////////////////////////////////////////////////////////////////////

	//
	// STAGE #3
	// 
	// DEFINE all methods + constructors as part of the template instantiation
	//

	template <>
	const SampleObjSetParam::TheEventHandlers SampleObjSetParam::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = SampleObj_ParamOnModifyFunction,
				.on_validate_f = SampleObj_ParamOnValidateFunction,
				.on_parse_f = SampleObj_ParamOnParseFunction,
				.on_format_f = SampleObj_ParamOnFormatFunction
		};
	}

	// the global 'Param<T>::Assistant' instance provider
	static SampleObjAssistantType smpobj_assistant{};

	template <>
	SampleObjAssistantType &SampleObjSetParam::get_assistant() {
		return smpobj_assistant;
	}

	template <>
	const SampleObjAssistantType &SampleObjSetParam::cget_assistant() {
		return smpobj_assistant;
	}

	// ----------------------------------------------------------------------------------

	template <>
	int SampleObjSetParam::push_historic_event(const std::string &title) {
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
	template <>
	int SampleObjSetParam::push_historic_event_if_not_yet_current(const std::string &title) {
		// TODO
		return 0;
	}

	// Pop one historic event. When the history stack is empty, the operation is a no-op.
	//
	// When the `event` parameter is used, this call is equivalent to `rewind_history_to(event)`.
	template <>
	void SampleObjSetParam::pop_historic_event(int event) {
		// TODO
	}

	template <>
	int SampleObjSetParam::get_current_historic_event_index() const noexcept {
		// TODO
		return 0;
	}

	template <>
	const SampleObjSetParam::HistoryRecordBase & SampleObjSetParam::get_current_basic_historic_event(int event) {
		// TODO
		return get_current_historic_event(event);
	}

	template <>
	const SampleObjSetParam::HistoryRecord & SampleObjSetParam::get_current_historic_event(unsigned int event) {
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
	template <>
	std::vector<SampleObjSetParam::HistoryRecordBase> SampleObjSetParam::get_basic_historic_statistics(int start_index, int end_index) {
		// TODO
		get_historic_statistics(start_index, end_index);
		return {};
	}

	template <>
	std::vector<SampleObjSetParam::HistoryRecord> SampleObjSetParam::get_historic_statistics(int start_index, int end_index) {
		// TODO
		return {};
	}

	template <>
	void SampleObjSetParam::clear_history() {
		// TODO
	}

	// ===========================================================================================

	template <>
	Param::string_buffer_view SampleObjSetParam::value_str(Param::string_buffer_view dst, ValueFetchPurpose purpose) const {
		// TODO
		switch (purpose) {
			case VALSTR_PURPOSE_DATA_4_USE:
				value_str(VALSTR_PURPOSE_DATA_4_USE);

			case VALSTR_PURPOSE_RAW_DATA_4_INSPECT:
				raw_value_str();

			case VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY:
				formatted_value_str();

			case VALSTR_PURPOSE_RAW_DEFAULT_DATA_4_INSPECT:
				// TODO

			case VALSTR_PURPOSE_DEFAULT_DATA_FORMATTED_4_DISPLAY:
				formatted_default_value_str();

			case VALSTR_PURPOSE_TYPE_INFO_4_INSPECT:
				raw_value_type_str();

			case VALSTR_PURPOSE_TYPE_INFO_4_DISPLAY:
				value_type_str();

			default:
				assert(!"Should never get here!");
		}
		return {};
	}

	template <>
	bool SampleObjSetParam::parse_value(Param::string_buffer_view v) {
		// TODO
		return false;
	}

	template <>
	bool SampleObjSetParam::parse_value(std::string_view v) {
		// TODO
		return false;
	}

}  // namespace parameters


////////////////////////////////////////////////////////////////////////////////////////////////

//
// STAGE #4
// 
// back in our own anonymous namespace, *use* this new parameter type...
//

namespace {

	// declare a parameter instance (variable) and hook it up to the global set:
	SampleObjSetParam bugger1({}, "bugger_it_millenium_hand_and_shrimp", "bla bla bla bla", GlobalParams());
	SampleObjSetParam bugger2({}, "zero_man", "yak yak yak", GlobalParams());

	void using_it() {
		SampleObjVecType dddemo;
		dddemo[0].a = 42;

		bugger1 = dddemo;		// set parameter; *implicit* copy of the object.

#ifdef __TODO__
		dddemo[0].a = 666;
		bool is_neq = dddemo.is_not_equal(bugger1);
		LIBASSERT_ASSERT(is_neq == true);

		dddemo = bugger1;
		LIBASSERT_ASSERT(dddemo[0].a == 42);

#if 0
		SampleObjVecType &ref = bugger2;     // -- you cannot modify the parameterized object without the Param class being involved!
		ref.a = 13;
		dddemo.a = 13;
		is_neq = dddemo.is_not_equal(bugger2);
#else
		SampleObjVecType copy = bugger2;
		copy[0].a = 13;
		bugger2 = copy;
		dddemo[0].a = 13;
		is_neq = dddemo.is_not_equal(bugger2);
#endif
		LIBASSERT_ASSERT(is_neq == false);
#endif
	}


} // namespace 
