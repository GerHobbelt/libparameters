
#include <parameters/parameters.h>

#include "internal_helpers.hpp"
#include "logchannel_helpers.hpp"
#include "os_platform_helpers.hpp"


namespace parameters {

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	// Param
	//
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	Param::Param(std::string_view name, std::string_view comment, ParamsVector &owner, ParamState state, ParamType type)
		: owner_(owner),
		name_(name),
		state_(state),
		type_(type),
		access_counts_({0, 0, 0, 0})
	{
		if (!state_.debug) {
			state_.debug = (strstr(name_.get(), "debug") != nullptr) || (strstr(name_.get(), "display") != nullptr);
		}

		owner.add_but_do_not_own(this);
	}

	extern ParamsVector dummy_imported_owner(internal::DummyForDllCrossBoundaryImport::PARAMLIB_DLL_IMPORTED);

	Param::Param(internal::DummyForDllCrossBoundaryImport dummy)
		: owner_(dummy_imported_owner),
		name_({}),
		state_({}),
		type_(UNKNOWN_PARAM),
		access_counts_({0, 0, 0, 0})
	{
		LIBPRMTR_DBG_HIT();
#if 0
		throw new std::exception("" __FUNCTION__ " dummy DLL boundary crossing import constructor should never execute...");
#endif
	}

	Param::~Param() {
		clear_history();
	}

	const char *Param::name_str() const noexcept {
		return name_.get();
	}
	const char *Param::info_str() const noexcept {
		return ""; // TODO
	}

	bool Param::is_set() const noexcept {
		return state_.set;
	}
	bool Param::is_set_to_non_default_value() const noexcept {
		return state_.set_to_non_default_value;
	}
	bool Param::is_locked() const noexcept {
		return state_.locked;
	}
	bool Param::has_faulted() const noexcept {
		return state_.error;
	}

	void Param::lock(bool locking) {
		state_.locked = locking;
	}
	void Param::fault() noexcept {
		safe_inc(access_counts_.faulting);
		state_.error = true;
	}

	void Param::reset_fault() noexcept {
		state_.error = false;
	}

	ParamsVector &Param::owner() const noexcept {
		return owner_;
	}

	void Param::release_from_owner() {
		// first signal that we are detached from our owner:
		owner_ = nullptr;
		// then remove the pending reference from the owner:
		// as we already signaled we are detached, the owner will NOT destroy our instance when it is told to 'remove' us!
		owner_.remove(this);
	}

	const access_counts_t &Param::access_counts() const noexcept {
		return access_counts_;
	}

	void Param::reset_access_counts() noexcept {
		access_counts_.reading = 0;
		access_counts_.writing = 0;
		access_counts_.changing = 0;
		access_counts_.faulting = 0;
	}

#if 0
	void Param::operator=(const char *value) {
		set_value(value);
	}
	void Param::operator=(const std::string &value) {
		set_value(value);
	}

	void Param::operator=(std::string_view value) {
		set_value(value);
	}
#endif

#if 0
	bool Param::set_value(const ParamValueContainer &v) {
		if (const int32_t* val = std::get_if<int32_t>(&v))
			return set_value(*val);
		else if (const bool* val = std::get_if<bool>(&v))
			return set_value(*val);
		else if (const double* val = std::get_if<double>(&v))
			return set_value(*val);
		else if (const std::string* val = std::get_if<std::string>(&v))
			return set_value(*val);
		else
			throw std::logic_error(fmt::format("{} param '{}' error: failed to get value from variant input arg", ParamUtils::GetApplicationName(), name_));
	}
#endif

} // namespace tesseract
