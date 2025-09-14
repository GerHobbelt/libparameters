
#include <parameters/parameters.h>

#include <parameters/helpers.h>
#include <parameters/impl/internal_helpers.h>

#include <cassert>

#include <parameters/sourceref_defstart.h>

namespace parameters {

#define TEMPLATE_CLASS     ValueTypedParam<T, Assistant, ClassTypeId>

	template <class T, class Assistant, ParamType ClassTypeId>
	TEMPLATE_CLASS::ValueTypedParam(const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS), ParamType type) :
		Param(name, comment, owner, state, type),
		event_(remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{}

	template <class T, class Assistant, ParamType ClassTypeId>
	StringSetParam::VectorTypedParam(const std::vector<std::string> &value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_IMPL(StringSetParam))
		: Param(name, comment, owner, init)
	{
		value_ = value;
		default_ = value;
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	StringSetParam::VectorTypedParam(const char *value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_IMPL(StringSetParam))
		: BasicVectorTypedParam(std::vector<std::string>(), assistant, name, comment, owner, init, on_modify_f, on_validate_f, on_parse_f, on_format_f)
	{
		unsigned int pos = 0;
		std::string vs(value == nullptr ? "" : value);
		std::vector<std::string> vv;
		reset_fault();
		on_parse_f_(*this, vv, vs, pos, PARAM_VALUE_IS_DEFAULT); // minor(=recoverable) errors shall have signalled by calling fault()
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			// set_value(vv, PARAM_VALUE_IS_DEFAULT, nullptr);
			value_ = vv;
		}
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	StringSetParam::operator const std::vector<std::string> &() const {
		return value();
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	StringSetParam::operator const std::vector<std::string> *() const {
		return &value();
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	const char *StringSetParam::c_str() const {
		return value_str(VALSTR_PURPOSE_DATA_4_USE).c_str();
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	bool StringSetParam::empty() const noexcept {
		return value().empty();
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	void StringSetParam::operator=(const std::vector<std::string> &value) {
		set_value(value, Utilities::get_current_application_default_param_source_type(), nullptr);
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	void StringSetParam::set_value(const char *v, ParamSetBySourceType source_type, ParamPtr source) {
		unsigned int pos = 0;
		std::string vs(v == nullptr ? "" : v);
		std::vector<std::string> vv;
		reset_fault();
		on_parse_f_(*this, vv, vs, pos, source_type); // minor(=recoverable) errors shall have signalled by calling fault()
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			set_value(vv, source_type, source);
		}
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	void StringSetParam::set_value(const std::vector<std::string> &val, ParamSetBySourceType source_type, ParamPtr source) {
		reset_fault();

		if (!can_update(source_type)) {
			PARAM_TRACE("Silently ignoring parameter {} write due to precedence: current level: {} vs. write attempt level: {} (present value: {}, skipped: {})\n",
				name_str(), set_mode(), source_type, formatted_value_str(), value);
			return false;
		}

		safe_inc(access_counts_.writing);
		// ^^^^^^^ --
		// Our 'writing' statistic counts write ATTEMPTS, in reality.
		// Any real change is tracked by the 'changing' statistic (see further below)!

		std::vector<std::string> value(val);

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

	template <class T, class Assistant, ParamType ClassTypeId>
	const std::vector<std::string> &StringSetParam::value() const noexcept {
		safe_inc(access_counts_.reading);
		return value_;
	}

	// Optionally the `source_vec` can be used to source the value to reset the parameter to.
	// When no source vector is specified, or when the source vector does not specify this
	// particular parameter, then our value is reset to the default value which was
	// specified earlier in our constructor.
	template <class T, class Assistant, ParamType ClassTypeId>
	void StringSetParam::ResetToDefault(const ParamsVectorSet *source_vec, ParamSetBySourceType source_type) {
		if (source_vec != nullptr) {
			StringSetParam *source = source_vec->find<StringSetParam>(name_str());
			if (source != nullptr) {
				set_raw_value(source->value(), PARAM_VALUE_IS_RESET, source);
				return;
			}
		}
		set_raw_value(default_, PARAM_VALUE_IS_RESET, nullptr);
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	std::string StringSetParam::value_str(ValueFetchPurpose purpose) const {
		if (purpose == VALSTR_PURPOSE_DATA_4_USE)
			safe_inc(access_counts_.reading);
		return on_format_f_(*this, value_, default_, purpose);
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	TEMPLATE_CLASS::ParamOnModifyFunction* TEMPLATE_CLASS::set_on_modify_handler(TEMPLATE_CLASS::ParamOnModifyFunction* on_modify_f) {
		TEMPLATE_CLASS::ParamOnModifyFunction* rv = event_.on_modify_f;
		if (!on_modify_f)
			on_modify_f = getTheDefaultEventHandlers().on_modify_f;
		event_.on_modify_f = on_modify_f;
		return rv;
	}
	template <class T, class Assistant, ParamType ClassTypeId>
	void TEMPLATE_CLASS::clear_on_modify_handler() {
		event_.on_modify_f = getTheDefaultEventHandlers().on_modify_f;
	}
	template <class T, class Assistant, ParamType ClassTypeId>
	TEMPLATE_CLASS::ParamOnValidateFunction* TEMPLATE_CLASS::set_on_validate_handler(TEMPLATE_CLASS::ParamOnValidateFunction* on_validate_f) {
		TEMPLATE_CLASS::ParamOnValidateFunction* rv = event_.on_validate_f;
		if (!on_validate_f)
			on_validate_f = getTheDefaultEventHandlers().on_validate_f;
		event_.on_validate_f = on_validate_f;
		return rv;
	}
	template <class T, class Assistant, ParamType ClassTypeId>
	void TEMPLATE_CLASS::clear_on_validate_handler() {
		event_.on_validate_f = getTheDefaultEventHandlers().on_validate_f;
	}
	template <class T, class Assistant, ParamType ClassTypeId>
	TEMPLATE_CLASS::ParamOnParseFunction* TEMPLATE_CLASS::set_on_parse_handler(TEMPLATE_CLASS::ParamOnParseFunction* on_parse_f) {
		TEMPLATE_CLASS::ParamOnParseFunction* rv = event_.on_parse_f;
		if (!on_parse_f)
			on_parse_f = getTheDefaultEventHandlers().on_parse_f;
		event_.on_parse_f = on_parse_f;
		return rv;
	}
	template <class T, class Assistant, ParamType ClassTypeId>
	void TEMPLATE_CLASS::clear_on_parse_handler() {
		event_.on_parse_f = getTheDefaultEventHandlers().on_parse_f;
	}
	template <class T, class Assistant, ParamType ClassTypeId>
	TEMPLATE_CLASS::ParamOnFormatFunction* TEMPLATE_CLASS::set_on_format_handler(TEMPLATE_CLASS::ParamOnFormatFunction* on_format_f) {
		TEMPLATE_CLASS::ParamOnFormatFunction* rv = event_.on_format_f;
		if (!on_format_f)
			on_format_f = getTheDefaultEventHandlers().on_format_f;
		event_.on_format_f = on_format_f;
		return rv;
	}
	template <class T, class Assistant, ParamType ClassTypeId>
	void TEMPLATE_CLASS::clear_on_format_handler() {
		event_.on_format_f = getTheDefaultEventHandlers().on_format_f;
	}

#if 0
	std::string StringSetParam::formatted_value_str() const {
		std::string rv = "\u00AB";
		rv += value_;
		rv += "\u00BB";
		return std::move(rv);
	}
#endif

#undef TEMPLATE_CLASS     

} // namespace tesseract

#include <parameters/sourceref_defend.h>

