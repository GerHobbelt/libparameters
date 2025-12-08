
#ifdef PARAM_TEMPLATES_IMPLEMENTATION

#include <parameters/sourceref_defstart.h>

namespace parameters {

#define TEMPLATE_PRELUDE											\
	template <class T, class Assistant, ParamType ClassTypeId>

#define TEMPLATE_CLASS     VectorTypedParam<T, Assistant, ClassTypeId>
#define VecT(T)            std::vector<T>

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::VectorTypedParam(const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS), ParamType type) :
		Param(name, comment, owner, state, type),
		event_(remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{}

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::VectorTypedParam(const VecT(T) &value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS)) :
		TEMPLATE_CLASS::VectorTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		value_ = value;
		default_ = value;
	}

#if 0
	TEMPLATE_PRELUDE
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
#endif

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::VectorTypedParam(const std::initializer_list<T> &value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS)):
		TEMPLATE_CLASS::VectorTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		value_ = VecT(T)(value);
		default_ = value_;
	}

#if 0
	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::VectorTypedParam(const char *value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO_4_IMPL(TEMPLATE_CLASS)):
		TEMPLATE_CLASS::VectorTypedParam(name, comment, owner, state, remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
	{
		value_ = {};
		default_ = {};
		
		unsigned int pos = 0;
		std::string vs(value == nullptr ? "" : value);
		VecT(T) vv;
		reset_fault();
		on_parse_f_(*this, vv, vs, pos); // minor(=recoverable) errors shall have signalled by calling fault()
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			// set_value(vv, PARAM_VALUE_IS_DEFAULT, nullptr);
			value_ = vv;
			default_ = vv;
		}
	}
#endif

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::~VectorTypedParam()
	{
	}

	TEMPLATE_PRELUDE
	/* static */ constexpr ParamType TEMPLATE_CLASS::type() noexcept {
		return ClassTypeId;
	}

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::operator const VecT(T) &() const noexcept {
		return value();
	}

	TEMPLATE_PRELUDE
	TEMPLATE_CLASS::operator const VecT(T) *() const noexcept {
		return &value();
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::empty() const noexcept {
		return value().empty();
	}

	TEMPLATE_PRELUDE
	void TEMPLATE_CLASS::operator=(const VecT(T) &value) {
		set_raw_value(value);
	}

	TEMPLATE_PRELUDE
	void TEMPLATE_CLASS::operator=(const VecT(T) *value) {
		set_raw_value(value == nullptr ? VecT(T)() : *value);
	}

	TEMPLATE_PRELUDE
	void TEMPLATE_CLASS::operator=(const TEMPLATE_CLASS::initializer_list &value) {
		set_raw_value(value);
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::set_value(const char *v) {
		unsigned int pos = 0;
		std::string vs(v == nullptr ? "" : v);
		VecT(T) vv;
		reset_fault();
		event_.on_parse_f(*this, vv, vs, pos); // minor(=recoverable) errors shall have signalled by calling fault()
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv);
		}
		return has_faulted();
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::set_value(const std::vector<const char *> &va) {
		VecT(T) vv;
		reset_fault();
		for (unsigned int pos = 0, len = va.size(); pos < len; pos++) {
			auto v = va[pos];
			std::string vs(v == nullptr ? "" : v);
			event_.on_parse_f(*this, vv, vs, pos); // minor(=recoverable) errors shall have signalled by calling fault()
		}
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv);
		}
		return has_faulted();
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::set_value(const std::vector<std::string_view> &va) {
		VecT(T) vv;
		reset_fault();
		for (unsigned int pos = 0, len = va.size(); pos < len; pos++) {
			auto v = va[pos];
			std::string vs(v.data() == nullptr ? "" : v);
			event_.on_parse_f(*this, vv, vs, pos); // minor(=recoverable) errors shall have signalled by calling fault()
		}
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv);
		}
		return has_faulted();
	}


	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::set_value(const std::vector<std::string> &va) {
		VecT(T) vv;
		reset_fault();
		for (unsigned int pos = 0, len = va.size(); pos < len; pos++) {
			std::string vs = va[pos];
			event_.on_parse_f(*this, vv, vs, pos); // minor(=recoverable) errors shall have signalled by calling fault()
		}
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv);
		}
		return has_faulted();
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::set_value(std::initializer_list<const char *> va) {
		VecT(T) vv;
		reset_fault();
		unsigned int pos = 0;
		for (const char * v : va) {
			std::string vs(v == nullptr ? "" : v);
			event_.on_parse_f(*this, vv, vs, pos); // minor(=recoverable) errors shall have signalled by calling fault()
			pos++;
		}
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv);
		}
		return has_faulted();
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::set_value(std::initializer_list<std::string_view> va) {
		VecT(T) vv;
		reset_fault();
		unsigned int pos = 0;
		for (std::string_view v : va) {
			std::string vs(v.data() == nullptr ? "" : v);
			event_.on_parse_f(*this, vv, vs, pos); // minor(=recoverable) errors shall have signalled by calling fault()
			pos++;
		}
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv);
		}
		return has_faulted();
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::set_value(std::initializer_list<std::string> va) {
		VecT(T) vv;
		reset_fault();
		unsigned int pos = 0;
		for (std::string vs : va) {
			event_.on_parse_f(*this, vv, vs, pos); // minor(=recoverable) errors shall have signalled by calling fault()
			pos++;
		}
		// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
		if (!has_faulted()) {
			return set_raw_value(vv);
		}
		return has_faulted();
	}


	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::set_raw_value(const VecT(T) &val) {
		reset_fault();

		safe_inc(access_counts_.writing);
		// ^^^^^^^ --
		// Our 'writing' statistic counts write ATTEMPTS, in reality.
		// Any real change is tracked by the 'changing' statistic (see further below)!

		VecT(T) value(val);

		// when we fail the validation horribly, the validator will throw an exception and thus abort the (write) action.
		// non-fatal errors may be signaled, in which case the write operation is aborted/skipped, or not signaled (a.k.a. 'silent')
		// in which case the write operation proceeds as if nothing untoward happened inside on_validate_f.
		event_.on_validate_f(*this, value_, value, default_);
		if (!has_faulted()) {
			// however, when we failed the validation only in the sense of the value being adjusted/restricted by the validator,
			// then we must set the value as set by the validator anyway, so nothing changes in our workflow here.
			if (value != value_) {
				event_.on_modify_f(*this, value_, value, default_);
				if (!has_faulted()) {
					if (value != value_) {
						safe_inc(access_counts_.changing);
						value_ = value;

						state_.set_to_non_default_value = (value != default_);
					}

					state_.set = true;
				}
			}
		}
		// any signaled fault will be visible outside...
		return has_faulted();
	}

	TEMPLATE_PRELUDE
	bool TEMPLATE_CLASS::set_raw_value(const TEMPLATE_CLASS::initializer_list &val) {
		reset_fault();

		safe_inc(access_counts_.writing);
		// ^^^^^^^ --
		// Our 'writing' statistic counts write ATTEMPTS, in reality.
		// Any real change is tracked by the 'changing' statistic (see further below)!

		VecT(T) value(val);

		// when we fail the validation horribly, the validator will throw an exception and thus abort the (write) action.
		// non-fatal errors may be signaled, in which case the write operation is aborted/skipped, or not signaled (a.k.a. 'silent')
		// in which case the write operation proceeds as if nothing untoward happened inside on_validate_f.
		event_.on_validate_f(*this, value_, value, default_);
		if (!has_faulted()) {
			// however, when we failed the validation only in the sense of the value being adjusted/restricted by the validator,
			// then we must set the value as set by the validator anyway, so nothing changes in our workflow here.
			if (value != value_) {
				event_.on_modify_f(*this, value_, value, default_);
				if (!has_faulted()) {
					if (value != value_) {
						safe_inc(access_counts_.changing);
						value_ = value;

						state_.set_to_non_default_value = (value != default_);
					}

					state_.set = true;
				}
			}
		}
		// any signaled fault will be visible outside...
		return has_faulted();
	}

	TEMPLATE_PRELUDE
	const VecT(T) &TEMPLATE_CLASS::value() const noexcept {
		safe_inc(access_counts_.reading);
		return value_;
	}

#if 0
	// Optionally the `source_vec` can be used to source the value to reset the parameter to.
	// When no source vector is specified, or when the source vector does not specify this
	// particular parameter, then our value is reset to the default value which was
	// specified earlier in our constructor.
	TEMPLATE_PRELUDE
	void TEMPLATE_CLASS::ResetToDefault(const ParamsVectorSet *source_vec) {
		if (source_vec != nullptr) {
			TEMPLATE_CLASS *source = source_vec->find<TEMPLATE_CLASS>(name_str());
			if (source != nullptr) {
				set_raw_value(source->value());
				return;
			}
		}
		set_raw_value(default_);
	}
#endif

	TEMPLATE_PRELUDE
	std::string TEMPLATE_CLASS::value_str(ValueFetchPurpose purpose) const {
		if (purpose == VALSTR_PURPOSE_DATA_4_USE)
			safe_inc(access_counts_.reading);
		return event_.on_format_f(*this, value_, default_, purpose);
	}

#if 0
	TEMPLATE_PRELUDE
	std::string TEMPLATE_CLASS::formatted_value_str() const {
		std::string rv = "\u00AB";
		rv += value_;
		rv += "\u00BB";
		return std::move(rv);
	}
#endif

#undef TEMPLATE_PRELUDE
#undef TEMPLATE_CLASS

} // namespace tesseract

#include <parameters/sourceref_defend.h>

#endif
