
#include <parameters/parameters.h>

#include <parameters/impl/internal_helpers.h>

#include <cassert>

#include "os_platform_helpers.hpp"

#include <parameters/sourceref_defstart.h>

namespace parameters {

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	// IntParam
	//
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	void IntParam_ParamOnModifyFunction(IntParam &target, const int32_t old_value, int32_t &new_value, const int32_t default_value, ParamSetBySourceType source_type) {
		// nothing to do
		return;
	}

	void IntParam_ParamOnValidateFunction(IntParam &target, const int32_t old_value, int32_t &new_value, const int32_t default_value, ParamSetBySourceType source_type) {
		// nothing to do
		return;
	}

	void IntParam_ParamOnParseFunction(IntParam &target, int32_t &new_value, const std::string &source_value_str, unsigned int &pos, ParamSetBySourceType source_type) {
		const char *vs = source_value_str.c_str();
		char *endptr = nullptr;
		// https://stackoverflow.com/questions/25315191/need-to-clean-up-errno-before-calling-function-then-checking-errno?rq=3
		clear_errno();
		auto parsed_value = strtol(vs, &endptr, 10);
		auto ec = errno;
		int32_t val = int32_t(parsed_value);
		bool good = (endptr != nullptr && ec == E_OK);
		std::string errmsg;
		if (good) {
			// check to make sure the tail is legal: whitespace only.
			// This also takes care of utter parse failure (when not already signaled via `errno`) when strtol() returns 0 and sets `endptr == vs`.
			while (isspace(*endptr))
				endptr++;
			good = (*endptr == '\0');

			// check if our parsed value is out of legal range: we check the type conversion as that is faster than checking against [INT32_MIN, INT32_MAX].
			if (val != parsed_value && ec == E_OK) {
				good = false;
				ec = ERANGE;
			}
		} else {
			// failed to parse value.
			if (!endptr)
				endptr = (char *)vs;
		}

		if (!good) {
			target.fault();
			if (ec != E_OK) {
				if (ec == ERANGE) {
					errmsg = fmt::format("the parser stopped and reported an integer value overflow (ERANGE); we accept decimal values between {} and {}.", std::numeric_limits<int32_t>::min(), std::numeric_limits<int32_t>::max());
				} else {
					errmsg = fmt::format("the parser stopped and reported \"{}\" (errno: {})", strerror(ec), ec);
				}
			} else if (endptr > vs) {
				errmsg = fmt::format("the parser stopped early: the tail end (\"{}\") of the value string remains", endptr);
			} else {
				errmsg = "the parser was unable to parse anything at all";
			}
			diagnostics_error(std::format("ERROR: error parsing {} parameter '{}' value (\"{}\") to {}; {}. The parameter value will not be adjusted: the preset value ({}) will be used instead.\n", ParamUtils::GetApplicationName(), target.name_str(), source_value_str, target.value_type_str(), errmsg, target.formatted_value_str()));

			// This value parse handler thus decides to NOT have a value written; we therefore signal a fault state right now: these are (non-fatal) non-silent errors.
			//
			// CODING TIP:
			// 
			// When writing your own parse handlers, when you encounter truly very minor recoverable mistakes, you may opt to have such very minor mistakes be *slient*
			// by writing a WARNING message instead of an ERROR-level one and *not* invoking fault() -- such *silent mistakes* will consequently also not be counted
			// in the parameter fault statistics!
			// 
			// IFF you want such minor mistakes to be counted anyway, we suggest to invoke `fault(); reset_fault();` which has the side-effect of incrementing the
			// error statistic without having ending up with a signaled fault state for the given parameter.
			// Here, today, however, we want the parse error to be non-silent and follow the behaviour as stated in the error message above: by signaling the fault state
			// before we leave, the remainder of this parameter write attempt will be aborted/skipped, as stated above.
			target.fault();
			// target.reset_fault();    -- commented out; here only as part of the CODING TIP above.

			// Finally, we should set the "parsed value" (`new_value`) to a sane value, despite our failure to parse the incoming number.
			// Hence we produce the previously value as that is the best sane value we currently know; the default value being the other option for this choice.
			new_value = target.value();
		} else {
			new_value = val;
		}
		pos = endptr - vs;
	}

	std::string IntParam_ParamOnFormatFunction(const IntParam &source, const int32_t value, const int32_t default_value, ValueFetchPurpose purpose) {
		switch (purpose) {
			// Fetches the (raw, parseble for re-use via set_value()) value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_RAW_DATA_4_INSPECT:
			// Fetches the (formatted for print/display) value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY:
			// Fetches the (raw, parseble for re-use via set_value() or storing to serialized text data format files) value of the param as a string.
			// 
			// NOTE: The part where the documentation says this variant MUST update the parameter usage statistics is
			// handled by the Param class code itself; no need for this callback to handle that part of the deal.
		case ValueFetchPurpose::VALSTR_PURPOSE_DATA_4_USE:
			return std::to_string(value);

			// Fetches the (raw, parseble for re-use via set_value()) default value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_RAW_DEFAULT_DATA_4_INSPECT:
			// Fetches the (formatted for print/display) default value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_DEFAULT_DATA_FORMATTED_4_DISPLAY:
			return std::to_string(default_value);

			// Return string representing the type of the parameter value, e.g. "integer".
		case ValueFetchPurpose::VALSTR_PURPOSE_TYPE_INFO_4_INSPECT:
			return "int32_t";

		case ValueFetchPurpose::VALSTR_PURPOSE_TYPE_INFO_4_DISPLAY:
			return "integer";

		default:
			assert(0);
			return {};
		}
	}

	template<>
	const IntParam::TheEventHandlers IntParam::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = IntParam_ParamOnModifyFunction,
				.on_validate_f = IntParam_ParamOnValidateFunction,
				.on_parse_f = IntParam_ParamOnParseFunction,
				.on_format_f = IntParam_ParamOnFormatFunction
		};
	}

} // namespace tesseract

#include <parameters/sourceref_defend.h>

