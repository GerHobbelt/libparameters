
#include <parameters/parameters.h>

#include <parameters/helpers.h>
#include <parameters/impl/internal_helpers.h>

#include <cassert>

namespace parameters {

#include <parameters/sourceref_defstart.h>

	template<>
	BoolParam::SmallValueTypedParam(const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(BoolParam), ParamType type):
		Param(name, comment, owner, state, type),
		event_(remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{}

	template<>
	BoolParam::SmallValueTypedParam(bool value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(BoolParam)) :
		BoolParam::SmallValueTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		b_value_ = value;
		b_default_ = value;
	}

	template<>
	BoolParam::operator bool() const noexcept {
		return value();
	}

	template<>
	void BoolParam::operator=(const bool value) {
		set_raw_value(value, Utilities::get_current_application_default_param_source_type(), nullptr);
	}

	template<>
	bool BoolParam::set_value(const char *v, ParamSetBySourceType source_type, ParamPtr source) {
		unsigned int pos = 0;
		std::string vs(v);
		bool vv;
		reset_fault();
		event_.on_parse_f(*this, vv, vs, pos, source_type); // minor(=recoverable) errors shall have signalled by calling fault()
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv, source_type, source);
		}
		return has_faulted();
	}

	template <>
	bool BoolParam::set_raw_value(bool value, ParamSetBySourceType source_type, ParamPtr source) {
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
		event_.on_validate_f(*this, bool(b_value_), value, bool(b_default_), source_type);
		if (!has_faulted()) {
			// however, when we failed the validation only in the sense of the value being adjusted/restricted by the validator,
			// then we must set the value as set by the validator anyway, so nothing changes in our workflow here.
			if (value != bool(b_value_)) {
				event_.on_modify_f(*this, bool(b_value_), value, bool(b_default_), source_type);
				if (!has_faulted()) {
					if (value != bool(b_value_)) {
						safe_inc(access_counts_.changing);
						b_value_ = value;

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
	bool BoolParam::value() const noexcept {
		safe_inc(access_counts_.reading);
		return bool(b_value_);
	}

	// Optionally the `source_vec` can be used to source the value to reset the parameter to.
	// When no source vector is specified, or when the source vector does not specify this
	// particular parameter, then our value is reset to the default value which was
	// specified earlier in our constructor.
	template<>
	void BoolParam::ResetToDefault(const ParamsVectorSet *source_vec, ParamSetBySourceType source_type) {
		if (source_vec != nullptr) {
			BoolParam *source = source_vec->find<BoolParam>(name_str());
			if (source != nullptr) {
				set_raw_value(source->value(), PARAM_VALUE_IS_RESET, source);
				return;
			}
		}
		set_raw_value(bool(b_default_), PARAM_VALUE_IS_RESET, nullptr);
	}

	template<>
	std::string BoolParam::value_str(ValueFetchPurpose purpose) const {
		if (purpose == VALSTR_PURPOSE_DATA_4_USE)
			safe_inc(access_counts_.reading);
		return event_.on_format_f(*this, bool(b_value_), bool(b_default_), purpose);
	}

	template<>
	BoolParam::ParamOnModifyFunction* BoolParam::set_on_modify_handler(BoolParam::ParamOnModifyFunction* on_modify_f) {
		BoolParam::ParamOnModifyFunction* rv = event_.on_modify_f;
		if (!on_modify_f)
			on_modify_f = BoolParam_ParamOnModifyFunction;
		event_.on_modify_f = on_modify_f;
		return rv;
	}
	template<>
	void BoolParam::clear_on_modify_handler() {
		event_.on_modify_f = BoolParam_ParamOnModifyFunction;
	}
	template<>
	BoolParam::ParamOnValidateFunction* BoolParam::set_on_validate_handler(BoolParam::ParamOnValidateFunction* on_validate_f) {
		BoolParam::ParamOnValidateFunction* rv = event_.on_validate_f;
		if (!on_validate_f)
			on_validate_f = BoolParam_ParamOnValidateFunction;
		event_.on_validate_f = on_validate_f;
		return rv;
	}
	template<>
	void BoolParam::clear_on_validate_handler() {
		event_.on_validate_f = BoolParam_ParamOnValidateFunction;
	}
	template<>
	BoolParam::ParamOnParseFunction* BoolParam::set_on_parse_handler(BoolParam::ParamOnParseFunction* on_parse_f) {
		BoolParam::ParamOnParseFunction* rv = event_.on_parse_f;
		if (!on_parse_f)
			on_parse_f = BoolParam_ParamOnParseFunction;
		event_.on_parse_f = on_parse_f;
		return rv;
	}
	template<>
	void BoolParam::clear_on_parse_handler() {
		event_.on_parse_f = BoolParam_ParamOnParseFunction;
	}
	template<>
	BoolParam::ParamOnFormatFunction* BoolParam::set_on_format_handler(BoolParam::ParamOnFormatFunction* on_format_f) {
		BoolParam::ParamOnFormatFunction* rv = event_.on_format_f;
		if (!on_format_f)
			on_format_f = BoolParam_ParamOnFormatFunction;
		event_.on_format_f = on_format_f;
		return rv;
	}
	template<>
	void BoolParam::clear_on_format_handler() {
		event_.on_format_f = BoolParam_ParamOnFormatFunction;
	}

#if 0
	template<>
	bool BoolParam::set_value(bool v, ParamSetBySourceType source_type, ParamPtr source) {
		bool val = (v != false);
		return set_value(val, source_type, source);
	}

	// based on https://stackoverflow.com/questions/13698927/compare-double-to-zero-using-epsilon
#define inline_constexpr   inline
	static inline_constexpr double epsilon_plus()
	{
		const double a = 0.0;
		return std::nextafter(a, std::numeric_limits<double>::max());
	}
	static inline_constexpr double epsilon_minus()
	{
		const double a = 0.0;
		return std::nextafter(a, std::numeric_limits<double>::lowest());
	}
	static bool is_zero(const double b)
	{
		return epsilon_minus() <= b
			&& epsilon_plus() >= b;
	}

	template<>
	bool BoolParam::set_value(double v, ParamSetBySourceType source_type, ParamPtr source) {
		bool zero = is_zero(v);

		return set_value(!zero, source_type, source);
	}
#endif



#include <parameters/sourceref_defend.h>

} // namespace tesseract
