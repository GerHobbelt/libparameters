
#include <parameters/parameters.h>

#include <parameters/helpers.h>
#include <parameters/impl/internal_helpers.h>

#include <cassert>

namespace parameters {

#include <parameters/sourceref_defstart.h>

	template<>
	DoubleParam::ValueTypedParam(const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(DoubleParam), ParamType type):
		Param(name, comment, owner, state, type),
		event_(remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{}

	template<>
	DoubleParam::ValueTypedParam(const double value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(DoubleParam)) :
		DoubleParam::ValueTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		value_ = value;
		default_ = value;
	}

	template<>
	DoubleParam::operator double() const noexcept {
		return value();
	}

	template<>
	void DoubleParam::operator=(const double value) {
		set_raw_value(value, Utilities::get_current_application_default_param_source_type(), nullptr);
	}

	template<>
	bool DoubleParam::set_value(const char *v, ParamSetBySourceType source_type, ParamPtr source) {
		unsigned int pos = 0;
		std::string vs(v);
		double vv;
		reset_fault();
		event_.on_parse_f(*this, vv, vs, pos, source_type); // minor(=recoverable) errors shall have signalled by calling fault()
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv, source_type, source);
		}
		return has_faulted();
	}

	template <>
	bool DoubleParam::set_raw_value(double value, ParamSetBySourceType source_type, ParamPtr source) {
		reset_fault();

		if (!can_update(source_type)) {
			diagnostics_trace(std::format("Silently ignoring parameter {} write due to precedence: current level: {} vs. write attempt level: {} (present value: {}, skipped: {})\n",
				name_str(), set_mode(), source_type, formatted_value_str(), value));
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
	double DoubleParam::value() const noexcept {
		safe_inc(access_counts_.reading);
		return value_;
	}

	// Optionally the `source_vec` can be used to source the value to reset the parameter to.
	// When no source vector is specified, or when the source vector does not specify this
	// particular parameter, then our value is reset to the default value which was
	// specified earlier in our constructor.
	template<>
	void DoubleParam::ResetToDefault(const ParamsVectorSet *source_vec, ParamSetBySourceType source_type) {
		if (source_vec != nullptr) {
			DoubleParam *source = source_vec->find<DoubleParam>(name_str());
			if (source != nullptr) {
				set_raw_value(source->value(), PARAM_VALUE_IS_RESET, source);
				return;
			}
		}
		set_raw_value(default_, PARAM_VALUE_IS_RESET, nullptr);
	}

	template<>
	std::string DoubleParam::value_str(ValueFetchPurpose purpose) const {
		if (purpose == VALSTR_PURPOSE_DATA_4_USE)
			safe_inc(access_counts_.reading);
		return event_.on_format_f(*this, value_, default_, purpose);
	}

	template<>
	DoubleParam::ParamOnModifyFunction* DoubleParam::set_on_modify_handler(DoubleParam::ParamOnModifyFunction* on_modify_f) {
		DoubleParam::ParamOnModifyFunction* rv = event_.on_modify_f;
		if (!on_modify_f)
			on_modify_f = DoubleParam_ParamOnModifyFunction;
		event_.on_modify_f = on_modify_f;
		return rv;
	}
	template<>
	void DoubleParam::clear_on_modify_handler() {
		event_.on_modify_f = DoubleParam_ParamOnModifyFunction;
	}
	template<>
	DoubleParam::ParamOnValidateFunction* DoubleParam::set_on_validate_handler(DoubleParam::ParamOnValidateFunction* on_validate_f) {
		DoubleParam::ParamOnValidateFunction* rv = event_.on_validate_f;
		if (!on_validate_f)
			on_validate_f = DoubleParam_ParamOnValidateFunction;
		event_.on_validate_f = on_validate_f;
		return rv;
	}
	template<>
	void DoubleParam::clear_on_validate_handler() {
		event_.on_validate_f = DoubleParam_ParamOnValidateFunction;
	}
	template<>
	DoubleParam::ParamOnParseFunction* DoubleParam::set_on_parse_handler(DoubleParam::ParamOnParseFunction* on_parse_f) {
		DoubleParam::ParamOnParseFunction* rv = event_.on_parse_f;
		if (!on_parse_f)
			on_parse_f = DoubleParam_ParamOnParseFunction;
		event_.on_parse_f = on_parse_f;
		return rv;
	}
	template<>
	void DoubleParam::clear_on_parse_handler() {
		event_.on_parse_f = DoubleParam_ParamOnParseFunction;
	}
	template<>
	DoubleParam::ParamOnFormatFunction* DoubleParam::set_on_format_handler(DoubleParam::ParamOnFormatFunction* on_format_f) {
		DoubleParam::ParamOnFormatFunction* rv = on_format_f;
		if (!on_format_f)
			on_format_f = DoubleParam_ParamOnFormatFunction;
		event_.on_format_f = on_format_f;
		return rv;
	}
	template<>
	void DoubleParam::clear_on_format_handler() {
		event_.on_format_f = DoubleParam_ParamOnFormatFunction;
	}



#include <parameters/sourceref_defend.h>

} // namespace tesseract
