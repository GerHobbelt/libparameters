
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

		constexpr bool empty() const noexcept {
			return false;
		}

		std::string to_string() const
		{
			return std::format("(a:{}, b:{})", a, b);
		}
	};


	static bool equal_to(SampleObjType &&alt1, SampleObjType &&alt2) noexcept {
		// dummy code
		return alt1.a == alt2.a;
	}

	static bool equal_to(const SampleObjType &alt1, const SampleObjType &alt2) noexcept {
		// dummy code
		return alt1.a == alt2.a;
	}


	struct SampleObjAssistantType {
		void *x;
		void *y;
	};

	// plus the parameter type template instantiation itself: very handy using `using`:

	using SampleObjParam = RefTypedParam<SampleObjType, SampleObjAssistantType, ::parameters::CustomParamTypeId(+1)>;



	////////////////////////////////////////////////////////////////////////////////////////////////

	//
	// STAGE #2
	// 
	// DEFINE the essential callback functions (on_modify, on_validate, on_parse, on_format handlers)
	//

	void SampleObj_ParamOnModifyFunction(SampleObjParam &target, const SampleObjType &old_value, SampleObjType &new_value, const SampleObjType &default_value) {
		// dummy
	}

	void SampleObj_ParamOnValidateFunction(SampleObjParam &target, const SampleObjType &old_value, SampleObjType &new_value, const SampleObjType &default_value) {
		// dummy
	}

	void SampleObj_ParamOnParseFunction(SampleObjParam &target, SampleObjType &new_value, const std::string &source_value_str, unsigned int &pos) {
		// dummy
	}

	std::string SampleObj_ParamOnFormatFunction(const SampleObjParam &source, const SampleObjType &value, const SampleObjType& default_value, ValueFetchPurpose purpose) {
		return "dummy";
	}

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
	const SampleObjParam::TheEventHandlers SampleObjParam::getTheDefaultEventHandlers() {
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
	SampleObjAssistantType &SampleObjParam::get_assistant() {
		return smpobj_assistant;
	}

	template <>
	const SampleObjAssistantType &SampleObjParam::cget_assistant() {
		return smpobj_assistant;
	}

	// ----------------------------------------------------------------------------------

	template <>
	int SampleObjParam::push_historic_event(const std::string &title) {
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
	int SampleObjParam::push_historic_event_if_not_yet_current(const std::string &title) {
		// TODO
		return 0;
	}

	// Pop one historic event. When the history stack is empty, the operation is a no-op.
	//
	// When the `event` parameter is used, this call is equivalent to `rewind_history_to(event)`.
	template <>
	void SampleObjParam::pop_historic_event(int event) {
		// TODO
	}

	template <>
	int SampleObjParam::get_current_historic_event_index() const noexcept {
		// TODO
		return 0;
	}

	template <>
	const SampleObjParam::HistoryRecordBase & SampleObjParam::get_current_basic_historic_event(int event) {
		// TODO
		return get_current_historic_event(event);
	}

	template <>
	const SampleObjParam::HistoryRecord & SampleObjParam::get_current_historic_event(unsigned int event) {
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
	std::vector<SampleObjParam::HistoryRecordBase> SampleObjParam::get_basic_historic_statistics(int start_index, int end_index) {
		// TODO
		get_historic_statistics(start_index, end_index);
		return {};
	}

	template <>
	std::vector<SampleObjParam::HistoryRecord> SampleObjParam::get_historic_statistics(int start_index, int end_index) {
		// TODO
		return {};
	}

	template <>
	void SampleObjParam::clear_history() {
		// TODO
	}

	// ===========================================================================================

	template <>
	Param::string_buffer_view SampleObjParam::value_str(Param::string_buffer_view dst, ValueFetchPurpose purpose) const {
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
	bool SampleObjParam::parse_value(Param::string_buffer_view v) {
		// TODO
		return false;
	}

	template <>
	bool SampleObjParam::parse_value(std::string_view v) {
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
	SampleObjParam bugger1(SampleObjType{}, "bugger_it_millenium_hand_and_shrimp", "bla bla bla bla", GlobalParams());
	SampleObjParam bugger2(SampleObjType{}, "zero_man", "yak yak yak", GlobalParams());

	void using_it() {
		SampleObjType dddemo;
		dddemo.a = 42;

		bugger1 = dddemo;		// set parameter; *implicit* copy of the object.

		dddemo.a = 666;
		bool is_eq = equal_to(dddemo, bugger1);
		LIBASSERT_ASSERT(is_eq == false);

		dddemo = bugger1;
		LIBASSERT_ASSERT(dddemo.a == 42);

#if 0
		SampleObjType &ref = bugger2;     // -- you cannot modify the parameterized object without the Param class being involved!
		ref.a = 13;
		dddemo.a = 13;
		is_eq = dddemo.is_equal(bugger2);
#else
		SampleObjType copy = bugger2;
		copy.a = 13;
		bugger2 = copy;
		dddemo.a = 13;
		is_eq = equal_to(dddemo, bugger2);
#endif
		LIBASSERT_ASSERT(is_eq == true);
	}


} // namespace 
