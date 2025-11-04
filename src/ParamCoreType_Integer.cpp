
#include <parameters/parameters.h>

#include <parameters/impl/internal_helpers.h>

#include <cassert>
#include <type_traits>
#include <cinttypes>

#include "os_platform_helpers.hpp"

#include <parameters/sourceref_defstart.h>

namespace parameters {

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	// IntParam (8/16/32/64)
	//
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	template <typename T,
		typename VT = T::ValueType,
		typename = std::enable_if_t<std::is_base_of<Param, T>::value>,
		typename = std::enable_if_t<std::is_integral_v<VT>>
	>
	void IntParam_ParamOnModifyFunction(T &target, const VT old_value, VT &new_value, const VT default_value) {
		// nothing to do
		return;
	}

	template <typename T,
		typename VT = T::ValueType,
		typename = std::enable_if_t<std::is_base_of<Param, T>::value>,
		typename = std::enable_if_t<std::is_integral_v<VT>>
	>
	void IntParam_ParamOnValidateFunction(T &target, const VT old_value, VT &new_value, const VT default_value) {
		// nothing to do
		return;
	}

	template <typename T,
		typename VT = T::ValueType,
		typename = std::enable_if_t<std::is_base_of<Param, T>::value>,
		typename = std::enable_if_t<std::is_integral_v<VT>>
	>
	void IntParam_ParamOnParseFunction(T &target, VT &new_value, const std::string &source_value_str, unsigned int &pos) {
		const char *vs = source_value_str.c_str();
		char *endptr = nullptr;
		// https://stackoverflow.com/questions/25315191/need-to-clean-up-errno-before-calling-function-then-checking-errno?rq=3
		clear_errno();
		VT val;
		bool good;
		int ec;
		if constexpr (std::is_signed_v<VT>) {
			auto parsed_value = strtoimax(vs, &endptr, 10);
			ec = errno;
			val = VT(parsed_value);
			// check for errors and integer (type) overflow, both!
			good = (endptr != nullptr && ec == E_OK);
			if (good) {
				// check if our parsed value is out of legal range: we check the type conversion as that is faster than checking against [INT<n>_MIN, INT<n>_MAX].
				if (val != parsed_value) {
					good = false;
					ec = ERANGE;
				}
			}
		}
		else {
			auto parsed_value = strtoumax(vs, &endptr, 10);
			ec = errno;
			val = VT(parsed_value);
			// check for errors and integer (type) overflow, both!
			good = (endptr != nullptr && ec == E_OK);
			if (good) {
				// check if our parsed value is out of legal range: we check the type conversion as that is faster than checking against [INT<n>_MIN, INT<n>_MAX].
				if (val != parsed_value) {
					good = false;
					ec = ERANGE;
				}
			}
		}
		std::string errmsg;
		if (good) {
			// check to make sure the tail is legal: whitespace only.
			// This also takes care of utter parse failure (when not already signaled via `errno`) when strtol() returns 0 and sets `endptr == vs`.
			while (isspace(*endptr))
				endptr++;
			good = (*endptr == '\0');
		} else {
			// failed to parse value.
			if (!endptr)
				endptr = (char *)vs;
		}

		if (!good) {
			target.fault();
			if (ec != E_OK) {
				if (ec == ERANGE) {
					errmsg = fmt::format("the parser stopped and reported an integer value overflow (ERANGE); we accept decimal values between {} and {}.", std::numeric_limits<VT>::min(), std::numeric_limits<VT>::max());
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
		typename = std::enable_if_t<std::is_integral_v<VT>>
	>
	std::string IntParam_ParamOnFormatFunction(const T &source, const VT value, const VT default_value, ValueFetchPurpose purpose) {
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
			if constexpr (std::is_signed_v<VT>) {
				if constexpr (sizeof(VT) == 1) {
					return "int8_t";
				} else if constexpr (sizeof(VT) == 2) {
					return "int16_t";
				} else if constexpr (sizeof(VT) == 4) {
					return "int32_t";
				} else if constexpr (sizeof(VT) == 8) {
					return "int64_t";
				} else {
					return "int";
				}
			} else {
				if constexpr (sizeof(VT) == 1) {
					return "uint8_t";
				} else if constexpr (sizeof(VT) == 2) {
					return "uint16_t";
				} else if constexpr (sizeof(VT) == 4) {
					return "uint32_t";
				} else if constexpr (sizeof(VT) == 8) {
					return "uint64_t";
				} else {
					return "uint";
				}
			}

		case ValueFetchPurpose::VALSTR_PURPOSE_TYPE_INFO_4_DISPLAY:
			if constexpr (std::is_signed_v<VT>) {
				if constexpr (sizeof(VT) == 1) {
					return "8-bit integer";
				} else if constexpr (sizeof(VT) == 2) {
					return "16-bit integer";
				} else if constexpr (sizeof(VT) == 4) {
					return "32-bit integer";
				} else if constexpr (sizeof(VT) == 8) {
					return "64-bit integer";
				} else {
					return "integer";
				}
			} else {
				if constexpr (sizeof(VT) == 1) {
					return "unsigned 8-bit integer";
				} else if constexpr (sizeof(VT) == 2) {
					return "unsigned 16-bit integer";
				} else if constexpr (sizeof(VT) == 4) {
					return "unsigned 32-bit integer";
				} else if constexpr (sizeof(VT) == 8) {
					return "unsigned 64-bit integer";
				} else {
					return "unsigned integer";
				}
			}

		default:
			assert(0);
			return {};
		}
	}

	template<>
	const IntParam::TheEventHandlers IntParam::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = IntParam_ParamOnModifyFunction<IntParam>,
				.on_validate_f = IntParam_ParamOnValidateFunction<IntParam>,
				.on_parse_f = IntParam_ParamOnParseFunction<IntParam>,
				.on_format_f = IntParam_ParamOnFormatFunction<IntParam>
		};
	}

	template<>
	const Int8Param::TheEventHandlers Int8Param::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = IntParam_ParamOnModifyFunction<Int8Param>,
				.on_validate_f = IntParam_ParamOnValidateFunction<Int8Param>,
				.on_parse_f = IntParam_ParamOnParseFunction<Int8Param>,
				.on_format_f = IntParam_ParamOnFormatFunction<Int8Param>
		};
	}

	template<>
	const Int16Param::TheEventHandlers Int16Param::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = IntParam_ParamOnModifyFunction<Int16Param>,
				.on_validate_f = IntParam_ParamOnValidateFunction<Int16Param>,
				.on_parse_f = IntParam_ParamOnParseFunction<Int16Param>,
				.on_format_f = IntParam_ParamOnFormatFunction<Int16Param>
		};
	}

	template<>
	const Int32Param::TheEventHandlers Int32Param::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = IntParam_ParamOnModifyFunction<Int32Param>,
				.on_validate_f = IntParam_ParamOnValidateFunction<Int32Param>,
				.on_parse_f = IntParam_ParamOnParseFunction<Int32Param>,
				.on_format_f = IntParam_ParamOnFormatFunction<Int32Param>
		};
	}

	template<>
	const Int64Param::TheEventHandlers Int64Param::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = IntParam_ParamOnModifyFunction<Int64Param>,
				.on_validate_f = IntParam_ParamOnValidateFunction<Int64Param>,
				.on_parse_f = IntParam_ParamOnParseFunction<Int64Param>,
				.on_format_f = IntParam_ParamOnFormatFunction<Int64Param>
		};
	}

	template<>
	const UInt8Param::TheEventHandlers UInt8Param::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = IntParam_ParamOnModifyFunction<UInt8Param>,
				.on_validate_f = IntParam_ParamOnValidateFunction<UInt8Param>,
				.on_parse_f = IntParam_ParamOnParseFunction<UInt8Param>,
				.on_format_f = IntParam_ParamOnFormatFunction<UInt8Param>
		};
	}

	template<>
	const UInt16Param::TheEventHandlers UInt16Param::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = IntParam_ParamOnModifyFunction<UInt16Param>,
				.on_validate_f = IntParam_ParamOnValidateFunction<UInt16Param>,
				.on_parse_f = IntParam_ParamOnParseFunction<UInt16Param>,
				.on_format_f = IntParam_ParamOnFormatFunction<UInt16Param>
		};
	}

	template<>
	const UInt32Param::TheEventHandlers UInt32Param::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = IntParam_ParamOnModifyFunction<UInt32Param>,
				.on_validate_f = IntParam_ParamOnValidateFunction<UInt32Param>,
				.on_parse_f = IntParam_ParamOnParseFunction<UInt32Param>,
				.on_format_f = IntParam_ParamOnFormatFunction<UInt32Param>
		};
	}

	template<>
	const UInt64Param::TheEventHandlers UInt64Param::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = IntParam_ParamOnModifyFunction<UInt64Param>,
				.on_validate_f = IntParam_ParamOnValidateFunction<UInt64Param>,
				.on_parse_f = IntParam_ParamOnParseFunction<UInt64Param>,
				.on_format_f = IntParam_ParamOnFormatFunction<UInt64Param>
		};
	}

} // namespace tesseract

#include <parameters/sourceref_defend.h>

