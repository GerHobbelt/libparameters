
#ifdef PARAM_TEMPLATES_IMPLEMENTATION

#include <parameters/sourceref_defstart.h>

namespace parameters {

// ------------------------------------------------------------------------------
// nothing implemented here as this is a straight C++ class,
// which is implemented in a separate C++ source file in the
// libparameters library.
// ------------------------------------------------------------------------------


	// This one helps to manage/rewind the history stack to the indicated slot: once you PUSH an event onto
	// the history stack, you will obtain one ParameterHistoryStackMarker instance, which identifies the
	// history state *as it was just before you pushed the event*.
	//
	// This class "owns" that history state and will REWIND to it once it goes out of scope: this is akin to
	// std::unique_ptr for pointer management and has the same intent: even when exceptions are used and
	// thrown, the C++ stack unwinding mechanism, combined with the proper use of your ParameterHistoryStackMarker
	// instances, will ensure that the parameter history stack is properly managed and unwound in all
	// run-time circumstances, whether exceptions were involved or not.
	//
	// NOTE: since the scope where a parameter history event was PUSHED is not *necessarily* the same scope
	// where said event will have ultimately *completed* later on, we MUST and DO provide (move-operator based)
	// means of transferring ownership of the given parameter stack index/marker and its rewind responsibilty.
	//
	// Consquently, special care has been taken to provide move operator and ~ constructor implementations,
	// but this is known as a tough part of C++ programming, so dedicated *copy* operator and ~ constructor
	// implementations have been provided alongside to prevent all-too-probable programmer mistakes!

	ParameterHistoryStackMarker::ParameterHistoryStackMarker() {}
	ParameterHistoryStackMarker::ParameterHistoryStackMarker(Param &stack, int index): param_(&stack), index_(index) {}

	ParameterHistoryStackMarker::~ParameterHistoryStackMarker() {
		unwind();
	}

	// MOVING a marker is allowed and signifies transfer of single ownership of the marker/index:
	ParameterHistoryStackMarker &ParameterHistoryStackMarker::operator =(ParameterHistoryStackMarker &&t) {
		if (this != &t) {
			assert(param_ == nullptr);
			assert(index_ < 0);
			param_ = t.param_;
			index_ = t.index_;
			t.param_ = nullptr;
			t.index_ = -1;
		}
		return *this;
	}
	ParameterHistoryStackMarker::ParameterHistoryStackMarker(ParameterHistoryStackMarker &&t) {
		assert(param_ == nullptr);
		assert(index_ < 0);
		param_ = t.param_;
		index_ = t.index_;
		t.param_ = nullptr;
		t.index_ = -1;
	}

	int ParameterHistoryStackMarker::get_index() const noexcept {
		return index_;
	}

	Param &ParameterHistoryStackMarker::get_param() const {
		assert(param_ != nullptr);
		return *param_;
	}
	ParamType ParameterHistoryStackMarker::get_param_type() const noexcept {
		if (param_ != nullptr) {
			return param_->type();
		}
		return ParamType::UNKNOWN_PARAM;
	}

	template <class T>
	auto ParameterHistoryStackMarker::get_param() const
		// class T MUST have member functions type() and is_type_of(), or it'll be rejected.
		// 
		// SFINAE as per https://stackoverflow.com/questions/257288/how-can-you-check-whether-a-templated-class-has-a-member-function
		// https://www.geeksforgeeks.org/cpp/check-if-template-class-has-given-member-function-in-cpp/
		// and https://en.cppreference.com/w/cpp/language/decltype.html
		-> decltype(T().type(), T().is_type_of(T().type()), void(), T()) &
	{
		assert(param_ != nullptr);
		if (!param_->is_type_of(T().type())) {
			throw std::invalid_argument("parameter reference is nullptr");
		}
		auto* t = *reinterpret_cast<T*>(param_);
		return *t;
	}

	void ParameterHistoryStackMarker::reset() {
		param_ = nullptr;
		index_ = -1;
	}

	void ParameterHistoryStackMarker::unwind() {
		get_param().rewind_history_to(index_);
		reset();
	}

	// -------------------------------------------------------------------

	constexpr ParamType Param::type() const noexcept {
		return type_;
	}
	constexpr bool Param::is_type_of(const ParamType t) const noexcept {
		return type_ == t;
	}

} // namespace tesseract

#include <parameters/sourceref_defend.h>

#endif
