
#include <parameters/parameter_class_fundamentals.h>
#include <parameters/parameter_class_base.h>
#include <parameters/parameter_globals.h>
#include <parameters/fmt-support.h>
#include <cstdint>
#include <string>
#include <vector>
#include <functional>
#include <any>
#include <span>

#include <parameters/helpers.h>
#include <parameters/impl/internal_helpers.h>

#include <cassert>

#include <parameters/sourceref_defstart.h>

namespace parameters {

#define TEMPLATE_CLASS     VectorTypedParam<T, Assistant, ClassTypeId>
#define VecT(T)            std::vector<T>

	template <class T, class Assistant, ParamType ClassTypeId>
	TEMPLATE_CLASS::VectorTypedParam(const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS), ParamType type) :
		Param(name, comment, owner, state, type),
		event_(remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{}

	template <class T, class Assistant, ParamType ClassTypeId>
	TEMPLATE_CLASS::VectorTypedParam(const VecT(T) &value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS)) :
		TEMPLATE_CLASS::VectorTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		value_ = value;
		default_ = value;
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	/* explicit */ TEMPLATE_CLASS::VectorTypedParam(const VecT(T) *value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS)):
		TEMPLATE_CLASS::VectorTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		if (value != nullptr) {
			value_ = *value;
			default_ = *value;
		}
		else {
			value_ = {};
			default_ = {};
		}
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	TEMPLATE_CLASS::VectorTypedParam(const std::initializer_list<T> &value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS)):
		TEMPLATE_CLASS::VectorTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		value_ = VecT(T)(value);
		default_ = value_;
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	TEMPLATE_CLASS::VectorTypedParam(const char *value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS)):
		TEMPLATE_CLASS::VectorTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		value_ = {};
		default_ = {};
		
		unsigned int pos = 0;
		std::string vs(value == nullptr ? "" : value);
		VecT(T) vv;
		reset_fault();
		on_parse_f_(*this, vv, vs, pos, PARAM_VALUE_IS_DEFAULT); // minor(=recoverable) errors shall have signalled by calling fault()
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			// set_value(vv, PARAM_VALUE_IS_DEFAULT, nullptr);
			value_ = vv;
			default_ = vv;
		}
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	TEMPLATE_CLASS::operator const VecT(T) &() const noexcept {
		return value();
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	TEMPLATE_CLASS::operator const VecT(T) *() const noexcept {
		return &value();
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	bool TEMPLATE_CLASS::empty() const noexcept {
		return value().empty();
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	void TEMPLATE_CLASS::operator=(const VecT(T) &value) {
		set_raw_value(value, Utilities::get_current_application_default_param_source_type(), nullptr);
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	void TEMPLATE_CLASS::operator=(const VecT(T) *value) {
		set_raw_value((value == nullptr ? VecT(T)() : *value), Utilities::get_current_application_default_param_source_type(), nullptr);
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	bool TEMPLATE_CLASS::set_value(const char *v, ParamSetBySourceType source_type, ParamPtr source) {
		unsigned int pos = 0;
		std::string vs(v == nullptr ? "" : v);
		VecT(T) vv;
		reset_fault();
		event_.on_parse_f(*this, vv, vs, pos, source_type); // minor(=recoverable) errors shall have signalled by calling fault()
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv, source_type, source);
		}
		return has_faulted();
	}

	template <class T, class Assistant, ParamType ClassTypeId>
	bool TEMPLATE_CLASS::set_raw_value(const VecT(T) &val, ParamSetBySourceType source_type, ParamPtr source) {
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

		VecT(T) value(val);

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
	const VecT(T) &TEMPLATE_CLASS::value() const noexcept {
		safe_inc(access_counts_.reading);
		return value_;
	}

#if 0
	// Optionally the `source_vec` can be used to source the value to reset the parameter to.
	// When no source vector is specified, or when the source vector does not specify this
	// particular parameter, then our value is reset to the default value which was
	// specified earlier in our constructor.
	template <class T, class Assistant, ParamType ClassTypeId>
	void TEMPLATE_CLASS::ResetToDefault(const ParamsVectorSet *source_vec, ParamSetBySourceType source_type) {
		if (source_vec != nullptr) {
			TEMPLATE_CLASS *source = source_vec->find<TEMPLATE_CLASS>(name_str());
			if (source != nullptr) {
				set_raw_value(source->value(), PARAM_VALUE_IS_RESET, source);
				return;
			}
		}
		set_raw_value(default_, PARAM_VALUE_IS_RESET, nullptr);
	}
#endif

	template <class T, class Assistant, ParamType ClassTypeId>
	std::string TEMPLATE_CLASS::value_str(ValueFetchPurpose purpose) const {
		if (purpose == VALSTR_PURPOSE_DATA_4_USE)
			safe_inc(access_counts_.reading);
		return event_.on_format_f(*this, value_, default_, purpose);
	}

#define TEMPLATE_PRELUDE											\
	template <class T, class Assistant, ParamType ClassTypeId>

#include <parameters/impl/parameter_class_event_handlers_impl_genx.h>

#undef TEMPLATE_PRELUDE

#if 0
	std::string TEMPLATE_CLASS::formatted_value_str() const {
		std::string rv = "\u00AB";
		rv += value_;
		rv += "\u00BB";
		return std::move(rv);
	}
#endif

#undef TEMPLATE_CLASS     

} // namespace tesseract

#include <parameters/sourceref_defend.h>
