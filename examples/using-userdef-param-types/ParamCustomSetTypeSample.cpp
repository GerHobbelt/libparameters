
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

#if 0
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

	template<>
	HistoryRecord SampleObjSetParam::get_snapshot(void) const {
		return {};
	}

	template<>
	bool SampleObjSetParam::reset_to_snapshot(const HistoryRecord &data) {
		return false;
	}

	// ===========================================================================================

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
