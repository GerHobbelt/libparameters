
#include <parameters/parameters.h>

#include <parameters/impl/internal_helpers.h>

#include <cassert>

namespace parameters {

#include <parameters/sourceref_defstart.h>

	template<>
	IntParam::ValueTypedParam(const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(IntParam), ParamType type):
		Param(name, comment, owner, state, type),
		event_(remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{}

	template<>
	IntParam::ValueTypedParam(const int32_t value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(IntParam)) :
		IntParam::ValueTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		value_ = value;
		default_ = value;
	}

	template<>
	IntParam::operator int32_t() const noexcept {
		return value();
	}

	template<>
	void IntParam::operator=(const int32_t value) {
		set_raw_value(value, Utilities::get_current_application_default_param_source_type(), nullptr);
	}

	template<>
	bool IntParam::set_value(const char *v, ParamSetBySourceType source_type, ParamPtr source) {
		unsigned int pos = 0;
		std::string vs(v);
		int32_t vv;
		reset_fault();
		event_.on_parse_f(*this, vv, vs, pos, source_type); // minor(=recoverable) errors shall have signalled by calling fault()
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv, source_type, source);
		}
		return has_faulted();
	}

	template <>
	bool IntParam::set_raw_value(int32_t value, ParamSetBySourceType source_type, ParamPtr source) {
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
	int32_t IntParam::value() const noexcept {
		safe_inc(access_counts_.reading);
		return value_;
	}

	// Optionally the `source_vec` can be used to source the value to reset the parameter to.
	// When no source vector is specified, or when the source vector does not specify this
	// particular parameter, then our value is reset to the default value which was
	// specified earlier in our constructor.
	template<>
	void IntParam::ResetToDefault(const ParamsVectorSet *source_vec, ParamSetBySourceType source_type) {
		if (source_vec != nullptr) {
			IntParam *source = source_vec->find<IntParam>(name_str());
			if (source != nullptr) {
				set_raw_value(source->value(), PARAM_VALUE_IS_RESET, source);
				return;
			}
		}
		set_raw_value(default_, PARAM_VALUE_IS_RESET, nullptr);
	}

	template<>
	std::string IntParam::value_str(ValueFetchPurpose purpose) const {
		if (purpose == VALSTR_PURPOSE_DATA_4_USE)
			safe_inc(access_counts_.reading);
		return event_.on_format_f(*this, value_, default_, purpose);
	}

	template<>
	IntParam::ParamOnModifyFunction* IntParam::set_on_modify_handler(IntParam::ParamOnModifyFunction* on_modify_f) {
		IntParam::ParamOnModifyFunction* rv = event_.on_modify_f;
		if (!on_modify_f)
			on_modify_f = IntParam_ParamOnModifyFunction;
		event_.on_modify_f = on_modify_f;
		return rv;
	}
	template<>
	void IntParam::clear_on_modify_handler() {
		event_.on_modify_f = IntParam_ParamOnModifyFunction;
	}
	template<>
	IntParam::ParamOnValidateFunction* IntParam::set_on_validate_handler(IntParam::ParamOnValidateFunction* on_validate_f) {
		IntParam::ParamOnValidateFunction* rv = event_.on_validate_f;
		if (!on_validate_f)
			on_validate_f = IntParam_ParamOnValidateFunction;
		event_.on_validate_f = on_validate_f;
		return rv;
	}
	template<>
	void IntParam::clear_on_validate_handler() {
		event_.on_validate_f = IntParam_ParamOnValidateFunction;
	}
	template<>
	IntParam::ParamOnParseFunction* IntParam::set_on_parse_handler(IntParam::ParamOnParseFunction* on_parse_f) {
		IntParam::ParamOnParseFunction* rv = event_.on_parse_f;
		if (!on_parse_f)
			on_parse_f = IntParam_ParamOnParseFunction;
		event_.on_parse_f = on_parse_f;
		return rv;
	}
	template<>
	void IntParam::clear_on_parse_handler() {
		event_.on_parse_f = IntParam_ParamOnParseFunction;
	}
	template<>
	IntParam::ParamOnFormatFunction* IntParam::set_on_format_handler(IntParam::ParamOnFormatFunction* on_format_f) {
		IntParam::ParamOnFormatFunction* rv = event_.on_format_f;
		if (!on_format_f)
			on_format_f = IntParam_ParamOnFormatFunction;
		event_.on_format_f = on_format_f;
		return rv;
	}
	template<>
	void IntParam::clear_on_format_handler() {
		event_.on_format_f = IntParam_ParamOnFormatFunction;
	}

#if 0
	template<>
	bool IntParam::set_value(const char *v, ParamSetBySourceType source_type, ParamPtr source) {
		int32_t val = 0;
		return SafeAtoi(v, &val) && set_value(val, source_type, source);
	}
	template<>
	bool IntParam::set_value(bool v, ParamSetBySourceType source_type, ParamPtr source) {
		int32_t val = !!v;
		return set_value(val, source_type, source);
	}
	template<>
	bool IntParam::set_value(double v, ParamSetBySourceType source_type, ParamPtr source) {
		v = roundf(v);
		if (v < INT32_MIN || v > INT32_MAX)
			return false;

		int32_t val = v;
		return set_value(val, source_type, source);
	}
#endif



#include <parameters/sourceref_defend.h>

} // namespace tesseract
