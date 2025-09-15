
#include <parameters/sourceref_defstart.h>

namespace parameters {

#define TEMPLATE_PRELUDE											\
	template <class T, class Assistant, ParamType ClassTypeId>

#define TEMPLATE_CLASS     ValueTypedParam<T, Assistant, ClassTypeId>

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::ValueTypedParam(const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS), ParamType type) :
		Param(name, comment, owner, state, type),
		event_(remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{}

	TEMPLATE_PRELUDE
	StringSetParam::VectorTypedParam(const std::vector<std::string> &value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_IMPL(StringSetParam))
		: Param(name, comment, owner, init)
	{
		value_ = value;
		default_ = value;
	}

	TEMPLATE_PRELUDE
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

	TEMPLATE_PRELUDE
	StringSetParam::operator const std::vector<std::string> &() const {
		return value();
	}

	TEMPLATE_PRELUDE
	StringSetParam::operator const std::vector<std::string> *() const {
		return &value();
	}

	TEMPLATE_PRELUDE
	const char *StringSetParam::c_str() const {
		return value_str(VALSTR_PURPOSE_DATA_4_USE).c_str();
	}

	TEMPLATE_PRELUDE
	bool StringSetParam::empty() const noexcept {
		return value().empty();
	}

	TEMPLATE_PRELUDE
	void StringSetParam::operator=(const std::vector<std::string> &value) {
		set_value(value, Utilities::get_current_application_default_param_source_type(), nullptr);
	}

	TEMPLATE_PRELUDE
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

	TEMPLATE_PRELUDE
	void StringSetParam::set_value(const std::vector<std::string> &val, ParamSetBySourceType source_type, ParamPtr source) {
		reset_fault();

		if (!can_update(source_type)) {
			diagnostics_trace(std::format("Silently ignoring parameter {} write due to precedence: current level: {} vs. write attempt level: {} (present value: {}, skipped: {})\n",
				name_str(), set_mode(), source_type, formatted_value_str(), value));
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

	TEMPLATE_PRELUDE
	const std::vector<std::string> &StringSetParam::value() const noexcept {
		safe_inc(access_counts_.reading);
		return value_;
	}

#if 0
	// Optionally the `source_vec` can be used to source the value to reset the parameter to.
	// When no source vector is specified, or when the source vector does not specify this
	// particular parameter, then our value is reset to the default value which was
	// specified earlier in our constructor.
	TEMPLATE_PRELUDE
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
#endif

	TEMPLATE_PRELUDE
	std::string StringSetParam::value_str(ValueFetchPurpose purpose) const {
		if (purpose == VALSTR_PURPOSE_DATA_4_USE)
			safe_inc(access_counts_.reading);
		return on_format_f_(*this, value_, default_, purpose);
	}

#include <parameters/impl/parameter_class_event_handlers_impl_genx.h>

#if 0
	TEMPLATE_PRELUDE
	std::string StringSetParam::formatted_value_str() const {
		std::string rv = "\u00AB";
		rv += value_;
		rv += "\u00BB";
		return std::move(rv);
	}
#endif

#undef TEMPLATE_CLASS     
#undef TEMPLATE_PRELUDE

} // namespace tesseract

#include <parameters/sourceref_defend.h>

