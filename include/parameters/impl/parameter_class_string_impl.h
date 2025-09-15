
#include <parameters/helpers.h>
#include <parameters/impl/internal_helpers.h>

#include <cassert>

#include <parameters/sourceref_defstart.h>

namespace parameters {

#define TEMPLATE_PRELUDE											\
	template <class T, class Assistant, ParamType ClassTypeId>

#define TEMPLATE_CLASS     StringTypedParam<T, Assistant, ClassTypeId>

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::StringTypedParam(const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS), ParamType type):
		Param(name, comment, owner, state, type),
		event_(remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{}

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::StringTypedParam(const T &value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS)) :
		TEMPLATE_CLASS::StringTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		value_ = value;
		default_ = value;
	}

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::StringTypedParam(const T *value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS)) :
		TEMPLATE_CLASS::StringTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		T v = (value == nullptr ? "" : *value);
		value_ = v;
		default_ = std::move(v);
	}

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::StringTypedParam(const char *value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS)) :
		TEMPLATE_CLASS::StringTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		T v(value == nullptr ? "" : value);
		value_ = v;
		default_ = std::move(v);
	}

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::operator const T &() const noexcept {
		return value();
	}

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::operator const T *() const noexcept {
		return &value();
	}

	TEMPLATE_PRELUDE
	std::string TEMPLATE_CLASS::str() const {
		return value();
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::empty() const noexcept {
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

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::contains(char ch) const noexcept {
		return value().contains(ch);
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::contains(const char *s) const noexcept {
		return value().contains(s);
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::contains(const std::string &s) const noexcept {
		return value().contains(s);
	}

#else

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::contains(char ch) const noexcept {
		auto v = value();
		auto f = v.find(ch);
		return f != std::string::npos;
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::contains(const char *s) const noexcept {
		auto v = value();
		auto f = v.find(s);
		return f != std::string::npos;
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::contains(const std::string &s) const noexcept {
		auto v = value();
		auto f = v.find(s);
		return f != std::string::npos;
	}

#endif

	TEMPLATE_PRELUDE
	void TEMPLATE_CLASS::operator=(const T &value) {
		set_raw_value(value, Utilities::get_current_application_default_param_source_type(), nullptr);
	}

	TEMPLATE_PRELUDE
	void TEMPLATE_CLASS::operator=(const T *value) {
		set_raw_value((value == nullptr ? T("") : *value), Utilities::get_current_application_default_param_source_type(), nullptr);
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::set_value(const char *v, ParamSetBySourceType source_type, ParamPtr source) {
		unsigned int pos = 0;
		std::string vs(v == nullptr ? "" : v);
		T vv;
		reset_fault();
		event_.on_parse_f(*this, vv, vs, pos, source_type); // minor(=recoverable) errors shall have signalled by calling fault()
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv, source_type, source);
		}
		return has_faulted();
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::set_raw_value(const T &val, ParamSetBySourceType source_type, ParamPtr source) {
		reset_fault();

		if (!can_update(source_type)) {
#if 0
			diagnostics_trace(std::format("Silently ignoring parameter {} write due to precedence: current level: {} vs. write attempt level: {} (present value: {}, skipped: {})\n",
				name_str(), set_mode(), source_type, formatted_value_str(), value));
#endif
			return false;
		}

		safe_inc(access_counts_.writing);
		// ^^^^^^^ --
		// Our 'writing' statistic counts write ATTEMPTS, in reality.
		// Any real change is tracked by the 'changing' statistic (see further below)!

		T value(val);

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
	const T &TEMPLATE_CLASS::value() const noexcept {
		safe_inc(access_counts_.reading);
		return value_;
	}

#if 0
	// Optionally the `source_vec` can be used to source the value to reset the parameter to.
	// When no source vector is specified, or when the source vector does not specify this
	// particular parameter, then our value is reset to the default value which was
	// specified earlier in our constructor.
	TEMPLATE_PRELUDE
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

	TEMPLATE_PRELUDE
	std::string TEMPLATE_CLASS::value_str(ValueFetchPurpose purpose) const {
		if (purpose == VALSTR_PURPOSE_DATA_4_USE)
			safe_inc(access_counts_.reading);
		return event_.on_format_f(*this, value_, default_, purpose);
	}

#include <parameters/impl/parameter_class_event_handlers_impl_genx.h>

#undef TEMPLATE_PRELUDE
#undef TEMPLATE_CLASS     

} // namespace tesseract

#include <parameters/sourceref_defend.h>

