
#include <parameters/parameters.h>

#include <parameters/helpers.h>
#include <parameters/impl/internal_helpers.h>

#include <cassert>
#include <type_traits>

#include "os_platform_helpers.hpp"

#include <parameters/sourceref_defstart.h>

namespace parameters {

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	// DoubleParam
	//
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	template <typename T,
		typename VT = T::ValueType,
		typename = std::enable_if_t<std::is_base_of<Param, T>::value>,
		typename = std::enable_if_t<std::is_floating_point_v<VT>>
	>
	void DoubleParam_ParamOnModifyFunction(T &target, const VT old_value, VT &new_value, const VT default_value) {
		// nothing to do
		return;
	}

	template <typename T,
		typename VT = T::ValueType,
		typename = std::enable_if_t<std::is_base_of<Param, T>::value>,
		typename = std::enable_if_t<std::is_floating_point_v<VT>>
	>
	void DoubleParam_ParamOnValidateFunction(T &target, const VT old_value, VT &new_value, const VT default_value) {
		// nothing to do
		return;
	}

	template <typename T,
		typename VT = T::ValueType,
		typename = std::enable_if_t<std::is_base_of<Param, T>::value>,
		typename = std::enable_if_t<std::is_floating_point_v<VT>>
	>
	void DoubleParam_ParamOnParseFunction(T &target, VT &new_value, const std::string &source_value_str, unsigned int &pos) {
		const char *vs = source_value_str.c_str();
		char *endptr = nullptr;
		// https://stackoverflow.com/questions/25315191/need-to-clean-up-errno-before-calling-function-then-checking-errno?rq=3
		clear_errno();
#if 0
		VT val = NAN;
		std::istringstream stream(source_value_str);
		// Use "C" locale for reading double value.
		stream.imbue(std::locale::classic());
		stream >> val;
		auto ec = errno;
		auto spos = stream.tellg();
		endptr = (char *)vs + spos;
		bool good = (endptr != vs && ec == E_OK);
#else
		auto parsed_val = strtod(vs, &endptr);
		auto ec = errno;
		bool good = (endptr != nullptr && ec == E_OK);
		VT val = VT(parsed_val);
#endif
		std::string errmsg;
		if (good) {
			// check to make sure the tail is legal: whitespace only.
			// This also takes care of utter parse failure (when not already signaled via `errno`) when strtol() returns 0 and sets `endptr == vs`.
			while (isspace(*endptr))
				endptr++;
			good = (*endptr == '\0');

			// check if our parsed value is out of legal range: we check the type conversion as that is faster than checking against [FLOAT_MIN, FLOAT_MAX].
			if (ec == E_OK && !is_legal_fpval(parsed_val) && !is_legal_fpval(val)) {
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
					errmsg = fmt::format("the parser stopped and reported an floating point value overflow (ERANGE); we accept floating point values between {} and {}.", std::numeric_limits<VT>::min(), std::numeric_limits<VT>::max());
				} else {
					errmsg = fmt::format("the parser stopped and reported \"{}\" (errno: {})", strerror(ec), ec);
				}
			} else if (endptr > vs) {
				errmsg = fmt::format("the parser stopped early: the tail end (\"{}\") of the value string remains", endptr);
			} else {
				errmsg = "the parser was unable to parse anything at all";
			}
			diagnostics_error(std::format("ERROR: error parsing {} parameter '{}' value (\"{}\") to {}; {}. The parameter value will not be adjusted: the preset value ({}) will be used instead.\n", Utilities::GetApplicationName(), target.name_str(), source_value_str, target.value_type_str(), errmsg, target.formatted_value_str()));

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

	template <typename T,
		typename VT = T::ValueType,
		typename = std::enable_if_t<std::is_base_of<Param, T>::value>,
		typename = std::enable_if_t<std::is_floating_point_v<VT>>
	>
	std::string DoubleParam_ParamOnFormatFunction(const T &source, const VT value, const VT default_value, ValueFetchPurpose purpose) {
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
#if 0
			return std::to_string(value);   // always outputs %.6f format style values
#else
			char sbuf[40];
			snprintf(sbuf, sizeof(sbuf), "%1.f", value);
			sbuf[39] = 0;
			return sbuf;
#endif

			// Fetches the (raw, parseble for re-use via set_value()) default value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_RAW_DEFAULT_DATA_4_INSPECT:
			// Fetches the (formatted for print/display) default value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_DEFAULT_DATA_FORMATTED_4_DISPLAY:
#if 0
			return std::to_string(default_value);   // always outputs %.6f format style values
#else
			char sdbuf[40];
			snprintf(sdbuf, sizeof(sdbuf), "%1.f", default_value);
			sdbuf[39] = 0;
			return sdbuf;
#endif

			// Return string representing the type of the parameter value, e.g. "integer".
		case ValueFetchPurpose::VALSTR_PURPOSE_TYPE_INFO_4_INSPECT:
			if constexpr (sizeof(VT) == 4) {
				return "float";
			}
			else if constexpr (sizeof(VT) == 8) {
				return "double";
			}
			else {
				return "float";
			}

		case ValueFetchPurpose::VALSTR_PURPOSE_TYPE_INFO_4_DISPLAY:
			if constexpr (sizeof(VT) == 4) {
				return "32-bit floating point";
			} else if constexpr (sizeof(VT) == 8) {
				return "64-bit floating point";
			} else {
				return "floating point";
			}

		default:
			assert(0);
			return {};
		}
	}

	template<>
	const FloatParam::TheEventHandlers FloatParam::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = DoubleParam_ParamOnModifyFunction<FloatParam>,
				.on_validate_f = DoubleParam_ParamOnValidateFunction<FloatParam>,
				.on_parse_f = DoubleParam_ParamOnParseFunction<FloatParam>,
				.on_format_f = DoubleParam_ParamOnFormatFunction<FloatParam>
		};
	}

	template<>
	const DoubleParam::TheEventHandlers DoubleParam::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = DoubleParam_ParamOnModifyFunction<DoubleParam>,
				.on_validate_f = DoubleParam_ParamOnValidateFunction<DoubleParam>,
				.on_parse_f = DoubleParam_ParamOnParseFunction<DoubleParam>,
				.on_format_f = DoubleParam_ParamOnFormatFunction<DoubleParam>
		};
	}

} // namespace tesseract

#include <parameters/sourceref_defend.h>
