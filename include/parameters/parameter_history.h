/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_HISTORY_H_
#define _LIB_PARAMS_HISTORY_H_

#include <cstdint>
#include <memory>

namespace parameters {

	class Param;
	class ParamsVector;

	// History
	//
	// Param value history is a stack of recorded Param values, (obviously) starting with the *default value*
	// and ending with the *current value*.
	//
	// You can *push* and *pop* historic events, where push records the current value and pop restores the
	// latest historic value back into the current value.
	//
	// Incidentally, statistics are tracked per historic period, i.e. *push* will record a copy of the current
	// access statistics, while *pop* will discard the latest, current access statistics by restoring the
	// statistics as they were recorded for the popped historic value.
	//
	// Example Use:
	// 
	// This facilitates "experimental use" of Params which is not counted in the grand theme of things by
	// first setting up the Params as you'ld want for regular operations. Then, when you start an
	// "experimental episode", e.g. trying a few Param values and benchmarking them (using MCMC or other
	// mechanisms), you *push* a historic event: the Param value and statistics are copied (pushed)
	// onto the history stack and you are free to do with and *to* the Param value whatever you like during
	// the experiment.
	// Then, once the experiment has completed, you may with to KEEP or DISCARD the current Param value
	// (which possibly represents the "best" Param value coming out of this experiment!) by keeping the
	// historic record as-is or by *popping* the history stack, restoring the Param value from before
	// the start of the statistics.
	//
	// To further facilitate experiments and other usage, we support nested historic episodes, i.e.
	// you can *pop* a single historic event or *rewind* to a known older historic state (which is equivalent
	// to popping one or more historic events recorded in the history stack).
	// This is why the *push* operation returns an integer index into the history stack: this may be
	// recorded by the caller and used later on for rewinding to the Param state as it was just before the
	// *push* action.
	//

	// virtual base base serving as the base to derive from in any derived parameter type.
	// Used for storing/recovering any parameter's actual and default values, as they were at the time of
	// the snapshot...
	class HistoryRecordValueSnapshotBase {
	public:
		HistoryRecordValueSnapshotBase() = default;
		virtual ~HistoryRecordValueSnapshotBase() = default;

	protected:
		// actual_value
	};

	class ParamValueSnapshotStore {
		// This is the bit that's highly dependent on the actual parameter TYPE: each type will have its own
		// value size & storage requirements.
		//
		// The extra indirection through the std::unique_ptr adds a run-time costs to accessing those stored values,
		// but also, **and more importantly**, allows us to collect these HistoryRecordBase instances in any
		// std::vector, std::stack or similar collector serving as the history stack/storage du jour!
		// 
		// This is why we defined a HistoryRecordValueSnapshotBase virtual base class above: every parameter
		// type will have derive its own dedicated subclass and fill/restore from it by way of the virtual
		// methods provided further below.
		//
		// EDIT: there's some additional Smart Alec-ing going on here, and it goes something like this:
		// 1. the overhead cost of the std::unique_ptr + virtual class is at least 2 pointers: 1 unique_ptr + 1 virtual_table (vfptr)
		// 2. what about those parame types that don't consume a lot for their own internal type?
		//    Can't those be 'fit' into the spot otherwise taken up by the std::unqiue_ptr in here
		//    and spare us the hassle of the additional indirect at the same time? --> YES.
		// 3. Oh-kay... given the virtualbase-ness of HistoryRecordValueSnapshotBase, it means we can
		//    safely assume that class instance will always be pointer-aligned, i.e. 64-bit aligned!
		//    This hands us the LSBits to fiddle with, so we don't need a 'small-numbers' boolean
		//    taking up extra space to always be able to decode what's going on in here.
		// 
		// Ergo: the base union wrapper below! (It is sufficient, together with the special destructor
		// bit fiddling sauce plus value-setting interface, to alwyas know what we're storing in here,
		// at no extra storage cost!
	public:
		~ParamValueSnapshotStore() {
			uint64_t v = (intptr_t)_value.bare_int_value;
			if (v & 0x0001 == 0) {
				_value.snapshot_ref.reset(nullptr);
			}
		}
	private:
		union ValueSnapshotVar {
			uint64_t bare_int_value;
			std::unique_ptr<HistoryRecordValueSnapshotBase> snapshot_ref;
		} _value;
	protected:
		friend class Param;		// only Param and derivs may write-access this data, so they're friends!

		template <typename T>
			requires requires(T x) {
			new int[(int)sizeof(std::unique_ptr<char>) - 1 - (int)sizeof(T)];	// fails for any type that costs the same or more than a std::unique pointer
		}
		void set_value(const T val) {
			uint64_t v = static_cast<uint64_t>(val);
			v <<= 1;
			v |= 0x0001;
			_value.bare_int_value = v;
		}
		void set_value(HistoryRecordValueSnapshotBase *val) {
			uint64_t v = (intptr_t)val;
			assert((v & 0x0001) == 0);
			_value.snapshot_ref.reset(val);
		}

		template <typename T>
			requires requires(T x) {
			new int[(int)sizeof(std::unique_ptr<char>) - 1 - (int)sizeof(T)];	// fails for any type that costs the same or more than a std::unique pointer
		}
		T value(void) const {
			uint64_t v = _value.bare_int_value;
			assert(v & 0x0001);
			v >>= 1;
			return static_cast<T>(v);
		}
		HistoryRecordValueSnapshotBase &value(void) const {
			return *(_value.snapshot_ref.get());
		}
	};

	void set_snapshot_value(bool v)

	class HistoryRecord;

	using HistoryRecordPtr = HistoryRecord *;

	class HistoryRecord final {
	private:
		using cstring = internal::cstring;

		// `title` is an optional bit of info: when no title (or empty title) was provided when the historic snapshot
		// was created, then that implies we DO NOT have a specific title in mind and merely wish to refer to the
		// historic snapshot by way of its associated numeric index value.
		cstring _title;

	public:
		std::string_view title(void) const noexcept {
			return _title.view();
		}

		access_counts_t access_counts;

		// This is the bit that's highly dependent on the actual parameter TYPE: each type will have its own
		// value size & storage requirements.
		//
		// The extra indirection through the std::unique_ptr adds a run-time costs to accessing those stored values,
		// but also, **and more importantly**, allows us to collect these HistoryRecordBase instances in any
		// std::vector, std::stack or similar collector serving as the history stack/storage du jour!
		// 
		// This is why we defined a HistoryRecordValueSnapshotBase virtual base class above: every parameter
		// type will have derive its own dedicated subclass and fill/restore from it by way of the virtual
		// methods provided further below.
		//
		// EDIT: there's some additional Smart Alec-ing going on here, and it goes something like this:
		// 1. the overhead cost of the std::unique_ptr + virtual class is at least 2 pointers: 1 unique_ptr + 1 virtual_table (vfptr)
		// 2. what about those parame types that don't consume a lot for their own internal type?
		//    Can't those be 'fit' into the spot otherwise taken up by the std::unqiue_ptr in here
		//    and spare us the hassle of the additional indirect at the same time? --> YES.
		// 3. Oh-kay... given the virtualbase-ness of HistoryRecordValueSnapshotBase, it means we can
		//    safely assume that class instance will always be pointer-aligned, i.e. 64-bit aligned!
		//    This hands us the LSBits to fiddle with, so we don't need a 'small-numbers' boolean
		//    taking up extra space to always be able to decode what's going on in here.
		// 
		// Ergo: the base union wrapper below! (It is sufficient, together with the special destructor
		// bit fiddling sauce plus value-setting interface, to alwyas know what we're storing in here,
		// at no extra storage cost!
		ParamValueSnapshotStore value;
	};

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
	class ParameterHistoryStackMarker final {
		Param *param_{nullptr};
		int index_{-1};				// any NEGATIVE index signals "do not rewind!", akin to any nullptr for std::unique_ptr.

	public:
		ParameterHistoryStackMarker()
		{
		}
		ParameterHistoryStackMarker(Param &stack, int index): param_(&stack), index_(index)
		{
		}

		~ParameterHistoryStackMarker()
		{
			unwind();
		}

		// copying a marker is prohibited for reasons of single ownership of the marker/index:
		ParameterHistoryStackMarker &operator =(const ParameterHistoryStackMarker &t) = delete;
		ParameterHistoryStackMarker &operator =(ParameterHistoryStackMarker &t) = delete;
		ParameterHistoryStackMarker(const ParameterHistoryStackMarker &t) = delete;
		ParameterHistoryStackMarker(ParameterHistoryStackMarker &t) = delete;

		// MOVING a marker is allowed and signifies transfer of single ownership of the marker/index:
		ParameterHistoryStackMarker &operator =(ParameterHistoryStackMarker &&t)
		{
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
		ParameterHistoryStackMarker(ParameterHistoryStackMarker &&t)
		{
			assert(param_ == nullptr);
			assert(index_ < 0);
			param_ = t.param_;
			index_ = t.index_;
			t.param_ = nullptr;
			t.index_ = -1;
		}

		int get_index() const noexcept
		{
			return index_;
		}

		Param &get_param() const
		{
			assert(param_ != nullptr);
			return *param_;
		}

		template <class T>
		auto get_param() const
			// class T MUST have member functions type() and is_type_of(), or it'll be rejected.
			// 
			// SFINAE as per https://stackoverflow.com/questions/257288/how-can-you-check-whether-a-templated-class-has-a-member-function
			// https://www.geeksforgeeks.org/cpp/check-if-template-class-has-given-member-function-in-cpp/
			// and https://en.cppreference.com/w/cpp/language/decltype.html
			-> std::optional<decltype(T().type(), T().is_type_of(T().type()), void(), T()) &>
		{
			assert(param_ != nullptr);
			Param &p = get_param();
			if (!param_->is_type_of(T().type())) {
				// we choose NOT to throw an exception when the cast fails at run-time.
				// This (1) forces us to return a `T*` instead of a `T&` (using a std::optional<T&>
				// would be a modern option... *consider it done*)
				return std::nullopt;
			}
			auto* t = *reinterpret_cast<T*>(param_);
			return *t;
		}

		bool is_param_type(ParamType t) const noexcept
		{
			if (param_ != nullptr) {
				return param_->type() == t;
			}
			return false; // ParamType::UNKNOWN_PARAM won't even match itself if passed as an argument (t).;
		}
		ParamType get_param_type() const noexcept
		{
			if (param_ != nullptr) {
				return param_->type();
			}
			return ParamType::UNKNOWN_PARAM;
		}

		void reset()
		{
			param_ = nullptr;
			index_ = -1;
		}

		void unwind()
		{
			get_param().rewind_history_to(index_);
			reset();
		}
	};

	// Push `title` event onto the history stack.
	// 
	// Return the index to the previous state, as it was before the *push*,
	// which MAY be passed to `pop_historic_event()` at the end of the event's codde chunk.
	int push_historic_event(const std::string &title);

	// Pop one historic event. When the history stack is empty, the operation is a no-op.
	//
	// When the `event` parameter is used, this call is equivalent to `rewind_history_to(event)`.
	void pop_historic_event(int event = -1);

	void rewind_history_to(int event) {
		pop_historic_event(event);
	}

	// -----------------------------------------------------------------------------------------

} // namespace 

#endif
