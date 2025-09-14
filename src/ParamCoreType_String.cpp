
#include <parameters/parameters.h>

#include "internal_helpers.hpp"
#include "logchannel_helpers.hpp"
#include "os_platform_helpers.hpp"


namespace parameters {

#include <parameters/sourceref_defstart.h>

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	// StringParam
	//
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	void StringParam_ParamOnModifyFunction(StringParam &target, const std::string &old_value, std::string &new_value, const std::string &default_value, ParamSetBySourceType source_type) {
		// nothing to do
		return;
	}

	void StringParam_ParamOnValidateFunction(StringParam &target, const std::string &old_value, std::string &new_value, const std::string &default_value, ParamSetBySourceType source_type) {
		// nothing to do
		return;
	}

	void StringParam_ParamOnParseFunction(StringParam &target, std::string &new_value, const std::string &source_value_str, unsigned int &pos, ParamSetBySourceType source_type) {
		// we accept anything for a string parameter!
		new_value = source_value_str;
		pos = source_value_str.size();
	}

	std::string StringParam_ParamOnFormatFunction(const StringParam &source, const std::string &value, const std::string &default_value, ValueFetchPurpose purpose) {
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
			return value;

			// Fetches the (raw, parseble for re-use via set_value()) default value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_RAW_DEFAULT_DATA_4_INSPECT:
			// Fetches the (formatted for print/display) default value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_DEFAULT_DATA_FORMATTED_4_DISPLAY:
			return default_value;

			// Return string representing the type of the parameter value, e.g. "integer".
		case ValueFetchPurpose::VALSTR_PURPOSE_TYPE_INFO_4_INSPECT:
		case ValueFetchPurpose::VALSTR_PURPOSE_TYPE_INFO_4_DISPLAY:
			return "string";

		default:
			assert(0);
			return {};
		}
	}

	template<>
	const StringParam::TheEventHandlers StringParam::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = StringParam_ParamOnModifyFunction,
				.on_validate_f = StringParam_ParamOnValidateFunction,
				.on_parse_f = StringParam_ParamOnParseFunction,
				.on_format_f = StringParam_ParamOnFormatFunction
		};
	}

	template<class TheEventHandlers>
	static inline TheEventHandlers remixTheEventHandlers(const TheEventHandlers &src, const TheEventHandlers &dflt) {
		return {
				.on_modify_f = (src.on_modify_f ? src.on_modify_f : dflt.on_modify_f),
				.on_validate_f = (src.on_validate_f ? src.on_validate_f : dflt.on_validate_f),
				.on_parse_f = (src.on_parse_f ? src.on_parse_f : dflt.on_parse_f),
				.on_format_f = (src.on_format_f ? src.on_format_f : dflt.on_format_f)
		};
	}

	template<>
	StringParam::StringTypedParam(const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(StringParam), ParamType type):
		Param(name, comment, owner, state, type),
		event_(remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{}

	template<>
	StringParam::StringTypedParam(const std::string &value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(StringParam)) :
		StringParam::StringTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		value_ = value;
		default_ = value;
	}

	template<>
	StringParam::StringTypedParam(const std::string *value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(StringParam)) :
		StringParam::StringTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		std::string v = (value == nullptr ? "" : *value);
		value_ = v;
		default_ = std::move(v);
	}

	template<>
	StringParam::StringTypedParam(const char *value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(StringParam)) :
		StringParam::StringTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		std::string v(value == nullptr ? "" : value);
		value_ = v;
		default_ = std::move(v);
	}

#if 0
	template<>
	StringParam::operator const std::string &() const {
		return value();
	}

	template<>
	StringParam::operator const std::string *() const {
		return &value();
	}
#endif

	template<>
	std::string StringParam::str() const {
		return value();
	}

	template<>
	bool StringParam::empty() const noexcept {
		return value().empty();
	}

	// https://en.cppreference.com/w/cpp/feature_test#cpp_lib_string_contains
	//
	// Augmented for other compilers than just GCC:
#if defined(__has_cpp_attribute) && defined(__GNUG__)
# define HAS_COMPILER_ATTRIBUTE(name)  __has_cpp_attribute(name)
#else
# define HAS_COMPILER_ATTRIBUTE(name)  (name > 0)
#endif

#if defined(__has_cpp_attribute) && defined(__cpp_lib_string_contains) && HAS_COMPILER_ATTRIBUTE(__cpp_lib_string_contains)  // C++23

	template<>
	bool StringParam::contains(char ch) const noexcept {
		return value().contains(ch);
	}

	template<>
	bool StringParam::contains(const char *s) const noexcept {
		return value().contains(s);
	}

	template<>
	bool StringParam::contains(const std::string &s) const noexcept {
		return value().contains(s);
	}

#else

	template<>
	bool StringParam::contains(char ch) const noexcept {
		auto v = value();
		auto f = v.find(ch);
		return f != std::string::npos;
	}

	template<>
	bool StringParam::contains(const char *s) const noexcept {
		auto v = value();
		auto f = v.find(s);
		return f != std::string::npos;
	}

	template<>
	bool StringParam::contains(const std::string &s) const noexcept {
		auto v = value();
		auto f = v.find(s);
		return f != std::string::npos;
	}

#endif

	template<>
	void StringParam::operator=(const std::string &value) {
		set_value(value, ParamUtils::get_current_application_default_param_source_type(), nullptr);
	}

	template<>
	void StringParam::operator=(const std::string *value) {
		set_value((value == nullptr ? "" : *value), ParamUtils::get_current_application_default_param_source_type(), nullptr);
	}

	template<>
	bool StringParam::set_value(const char *v, ParamSetBySourceType source_type, ParamPtr source) {
		unsigned int pos = 0;
		std::string vs(v == nullptr ? "" : v);
		std::string vv;
		reset_fault();
		event_.on_parse_f(*this, vv, vs, pos, source_type); // minor(=recoverable) errors shall have signalled by calling fault()
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv, source_type, source);
		}
		return has_faulted();
	}

	template <>
	bool StringParam::set_raw_value(const std::string &val, ParamSetBySourceType source_type, ParamPtr source) {
		reset_fault();

		if (!can_update(source_type)) {
			PARAM_TRACE("Silently ignoring parameter {} write due to precedence: current level: {} vs. write attempt level: {} (present value: {}, skipped: {})\n",
				name_str(), set_mode(), source_type, formatted_value_str(), value);
			return false;
		}

		safe_inc(access_counts_.writing);
		// ^^^^^^^ --
		// Our 'writing' statistic counts write ATTEMPTS, in reailty.
		// Any real change is tracked by the 'changing' statistic (see further below)!

		std::string value(val);

		// when we fail the validation horribly, the validator will throw an exception and thus abort the (write) action.
		// non-fatal errors may be signaled, in which case the write operation is aborted/skipped, or not signaled (a.k.a. 'silent')
		// in which case the write operation proceeds as if nothing untoward happened inside on_validate_f.
		event_.on_validate_f(*this, value_, value, default_, source_type);
		if (!has_faulted()) {
			// however, when we failed the validation only in the sense of the value being adjusted/restricted by the validator,
			// then we must set the value as set by the validator anyway, so nothing changes in our workflow here.
			if (value != value_) {
				event_.on_modify_f(*this, value_, value, default_, source_type);
				if (!has_faulted()) {
					if (value != value_) {
						safe_inc(access_counts_.changing);
						value_ = value;

						state_.set_to_non_default_value = (value != default_);
					}

					state_.set_mode = source_type;
					//setter_ = source;
					state_.set = (source_type > PARAM_VALUE_IS_RESET);
				}
			}
		}
		// any signaled fault will be visible outside...
		return has_faulted();
	}

	template <>
	const std::string &StringParam::value() const noexcept {
		safe_inc(access_counts_.reading);
		return value_;
	}

	// Optionally the `source_vec` can be used to source the value to reset the parameter to.
	// When no source vector is specified, or when the source vector does not specify this
	// particular parameter, then our value is reset to the default value which was
	// specified earlier in our constructor.
	template<>
	void StringParam::ResetToDefault(const ParamsVectorSet *source_vec, ParamSetBySourceType source_type) {
		if (source_vec != nullptr) {
			StringParam *source = source_vec->find<StringParam>(name_str());
			if (source != nullptr) {
				set_raw_value(source->value(), PARAM_VALUE_IS_RESET, source);
				return;
			}
		}
		set_raw_value(default_, PARAM_VALUE_IS_RESET, nullptr);
	}

	template<>
	std::string StringParam::value_str(ValueFetchPurpose purpose) const {
		if (purpose == VALSTR_PURPOSE_DATA_4_USE)
			safe_inc(access_counts_.reading);
		return event_.on_format_f(*this, value_, default_, purpose);
	}

	template<>
	StringParam::ParamOnModifyFunction* StringParam::set_on_modify_handler(StringParam::ParamOnModifyFunction* on_modify_f) {
		StringParam::ParamOnModifyFunction* rv = event_.on_modify_f;
		if (!on_modify_f)
			on_modify_f = StringParam_ParamOnModifyFunction;
		event_.on_modify_f = on_modify_f;
		return rv;
	}
	template<>
	void StringParam::clear_on_modify_handler() {
		event_.on_modify_f = StringParam_ParamOnModifyFunction;
	}
	template<>
	StringParam::ParamOnValidateFunction* StringParam::set_on_validate_handler(StringParam::ParamOnValidateFunction* on_validate_f) {
		StringParam::ParamOnValidateFunction* rv = event_.on_validate_f;
		if (!on_validate_f)
			on_validate_f = StringParam_ParamOnValidateFunction;
		event_.on_validate_f = on_validate_f;
		return rv;
	}
	template<>
	void StringParam::clear_on_validate_handler() {
		event_.on_validate_f = StringParam_ParamOnValidateFunction;
	}
	template<>
	StringParam::ParamOnParseFunction* StringParam::set_on_parse_handler(StringParam::ParamOnParseFunction* on_parse_f) {
		StringParam::ParamOnParseFunction* rv = event_.on_parse_f;
		if (!on_parse_f)
			on_parse_f = StringParam_ParamOnParseFunction;
		event_.on_parse_f = on_parse_f;
		return rv;
	}
	template<>
	void StringParam::clear_on_parse_handler() {
		event_.on_parse_f = StringParam_ParamOnParseFunction;
	}
	template<>
	StringParam::ParamOnFormatFunction* StringParam::set_on_format_handler(StringParam::ParamOnFormatFunction* on_format_f) {
		StringParam::ParamOnFormatFunction* rv = event_.on_format_f;
		if (!on_format_f)
			on_format_f = StringParam_ParamOnFormatFunction;
		event_.on_format_f = on_format_f;
		return rv;
	}
	template<>
	void StringParam::clear_on_format_handler() {
		event_.on_format_f = StringParam_ParamOnFormatFunction;
	}

#include <parameters/sourceref_defend.h>

} // namespace tesseract
