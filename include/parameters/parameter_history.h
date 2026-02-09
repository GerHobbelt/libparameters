/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_HISTORY_H_
#define _LIB_PARAMS_HISTORY_H_

#include <parameters/parameter_class_fundamentals.h>

#include <cstdint>
#include <memory>
#include <concepts>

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

	// declared and defined elsewhere:
	//
	// DESIGN TODO: move this into the Param derivatives: each type should provide its own snapshot derivative!
	// --> Param<T>::HistoryRecordValueSnapshot
#if 01
	template<typename T>
	class HistoryRecordValueSnapshot: public HistoryRecordValueSnapshotBase {
	public:
		using ValueType = T;

		HistoryRecordValueSnapshot(const T &v): value(v) {}
		// ...
		T value;
	};
#else
	template<typename T>
	class HistoryRecordValueSnapshot;
#endif

	// This base class provides all the interfacing you need, using function templates, etc.
	// We use template specializations of the derived type (TypedParamValueSnapshotStore) to
	// provide a type-restricted, limited implementation per type.
	// 
	// All the bit-fiddling nastiness for 'minimal storage cost' is hence kept in this base class
	// and made avalailable to all.
	//
	// KEY OBSERVATION: the derived type specializations MUST NOT add storage cost to the base class:
	// our 'history stack' uses a std::vector of these ParamValueSnapshotStore buggers and reckons
	// there's only some run-time indirection cost for larger/non-native types which do not match
	// the is_smaller_than_C_pointer_type<T> concept!
	//
	class ParamValueSnapshotStore {
		//
		// This is the bit that's highly dependent on the actual parameter TYPE: each type will have its own
		// value size & storage requirements.
		//
		// The extra indirection through the deref=pointer adds a run-time costs to accessing those stored values,
		// but also, **and more importantly**, allows us to collect these HistoryRecordBase instances in any
		// std::vector, std::stack or similar collector serving as the history stack/storage du jour!
		// 
		// This is why we defined a HistoryRecordValueSnapshotBase virtual base class above: every parameter
		// type will have derive its own dedicated subclass and fill/restore from it by way of the virtual
		// methods provided further below.
		//
		// EDIT: there's some additional Smart Alec-ing going on here, and it goes something like this:
		// 1. the overhead cost of the deref=pointer + virtual class is at least 2 pointers: 1 unique_ptr + 1 virtual_table (vfptr)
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
		ParamValueSnapshotStore() {
			_value.bare_int_value = 0x0001;
		}
		template <typename T>
			requires is_smaller_than_C_pointer_type<T>
		ParamValueSnapshotStore(const T val) {
			set_value<T>(val);
		}

		ParamValueSnapshotStore(const HistoryRecordValueSnapshotBase *val) {
			set_value(val);
		}

		~ParamValueSnapshotStore() {
			uint64_t v = (intptr_t)_value.bare_int_value;
			if ((v & 0x0001) == 0) {
				delete _value.snapshot_ref;
				_value.bare_int_value = 0x0001;
			}
		}
	protected:
		// storage cost: never more than a single pointer.
		union ValueSnapshotVar {
			uint64_t bare_int_value;
			const HistoryRecordValueSnapshotBase* snapshot_ref;		// can't use std::unique_ptr here, so a raw direct reference it is...
		} _value;
	protected:
	public:
		friend class Param;		// only Param and derivs may write-access this data, so they're friends!

		// for bool, small integers and float:
		template <typename T>
			requires (is_smaller_than_C_pointer_type<T> && !std::floating_point<T>)
		void set_value(const T val) {
			uint64_t v = static_cast<uint64_t>(val);
			v <<= 1;
			v |= 0x0001;
			_value.bare_int_value = v;
		}
		template <typename T>
			requires (is_smaller_than_C_pointer_type<T> && std::floating_point<T>)
		void set_value(const T val) {
			union {
				float f;
				uint32_t i;
			} t;
			t.f = val;
			uint64_t v = t.i;
			v <<= 1;
			v |= 0x0001;
			_value.bare_int_value = v;
		}

		void set_value(const HistoryRecordValueSnapshotBase *val) {
			uint64_t v = (intptr_t)val;
			assert((v & 0x0001) == 0);
			_value.snapshot_ref = val;
		}
		template<typename T>
			requires (!is_smaller_than_C_pointer_type<T>)
		void set_value(const HistoryRecordValueSnapshot<T> *val) {
			set_value(reinterpret_cast<const HistoryRecordValueSnapshotBase *>(val));
		}

		template <typename T>
			requires (is_smaller_than_C_pointer_type<T> && !std::is_same_v<T, float>)
		T value(void) const {
			uint64_t v = _value.bare_int_value;
			assert(v & 0x0001);
			v >>= 1;
			return static_cast<T>(v);
		}
		template <typename T>
			requires (is_smaller_than_C_pointer_type<T> && std::is_same_v<T, float>)
		T value(void) const {
			uint64_t v = _value.bare_int_value;
			assert(v & 0x0001);
			v >>= 1;
			union {
				float f;
				uint32_t i;
			} t;
			t.i = v;
			return t.f;
		}

		const HistoryRecordValueSnapshotBase &value(void) const {
			return *_value.snapshot_ref;
		}
		template<typename T>
			requires (!is_smaller_than_C_pointer_type<T>)
		const HistoryRecordValueSnapshot<T> *value(void) const {
#if LIBPARAM_RTTI_ENABLED
			return dynamic_cast<const HistoryRecordValueSnapshot<T> *>(_value.snapshot_ref);
#else
			return (const HistoryRecordValueSnapshot<T> *)(_value.snapshot_ref);
#endif
		}

	public:
		// copying this instance is not safe; moving however is A-okay.
		//ParamValueSnapshotStore(const ParamValueSnapshotStore &src) = delete;
		ParamValueSnapshotStore& operator =(const ParamValueSnapshotStore &src) = delete;
	};



	// primary template
	template<typename T>
	class TypedParamValueSnapshotStore // : public ParamValueSnapshotStore {}
		;
	// ^^^^^ done as a forward declaration here as all we want to see are specializations, so any code that
	// resolves down to this one should, at the very least, b0rk at linker time!
	//
	// NOTES: without this one, the next two buggers are NOT recognized as template specializations,
	// so we **need** this one too!
	//
	// - https://www.reddit.com/r/cpp_questions/comments/q52pvj/partial_template_specialization_for_all_primitive/#t1_nn49b39-comment-rtjson-content
	// - https://en.cppreference.com/w/cpp/language/partial_specialization.html
	// - https://en.cppreference.com/w/cpp/language/template_specialization.html
	//

	// specialization for all small native types
	template<typename T>
		requires is_smaller_than_C_pointer_type<T>
	class TypedParamValueSnapshotStore<T>: public ParamValueSnapshotStore {
	public:
		TypedParamValueSnapshotStore(): ParamValueSnapshotStore() {}
		TypedParamValueSnapshotStore(const T val): ParamValueSnapshotStore(val) {}

	public:
		void set_value(const T val) {
			ParamValueSnapshotStore::set_value<T>(val);
		}
		T value(void) const {
			return ParamValueSnapshotStore::value<T>();
		};
	};

	// specialization for all the other (larger, non-native) types
	template<typename T>
		requires (!is_smaller_than_C_pointer_type<T>)
	class TypedParamValueSnapshotStore<T>: public ParamValueSnapshotStore {
	public:
		TypedParamValueSnapshotStore(): ParamValueSnapshotStore() {}
		TypedParamValueSnapshotStore(const HistoryRecordValueSnapshot<T> *val): ParamValueSnapshotStore(val) {}

	public:
		void set_value(const HistoryRecordValueSnapshot<T> *val) {
			ParamValueSnapshotStore::set_value<T>(val);
		}
		const HistoryRecordValueSnapshot<T> *value(void) const {
			return ParamValueSnapshotStore::value<T>();
		};
	};



	class HistoryRecord;
	using HistoryRecordPtr = HistoryRecord *;

	class HistoryRecord final {
	protected:
		using cstring = internal::cstring;

		// `title` is an optional bit of info: when no title (or empty title) was provided when the historic snapshot
		// was created, then that implies we DO NOT have a specific title in mind and merely wish to refer to the
		// historic snapshot by way of its associated numeric index value.
		cstring _title{};

	public:
		HistoryRecord() = default;
		HistoryRecord(std::string_view title_arg, access_counts_t access_counts_arg, const ParamValueSnapshotStore &value_arg)
			: _title(title_arg), access_counts(access_counts_arg), value(value_arg)
		{}
		HistoryRecord(const char *title_arg, access_counts_t access_counts_arg, const ParamValueSnapshotStore &value_arg)
			: _title(title_arg), access_counts(access_counts_arg), value(value_arg)
		{}

		std::string_view title(void) const noexcept {
			return _title.view();
		}

		access_counts_t access_counts{};

		// This is the bit that's highly dependent on the actual parameter TYPE: each type will have its own
		// value size & storage requirements.
		//
		// The extra indirection through the deref=pointer adds a run-time costs to accessing those stored values,
		// but also, **and more importantly**, allows us to collect these HistoryRecordBase instances in any
		// std::vector, std::stack or similar collector serving as the history stack/storage du jour!
		// 
		// This is why we defined a HistoryRecordValueSnapshotBase virtual base class above: every parameter
		// type will have derive its own dedicated subclass and fill/restore from it by way of the virtual
		// methods provided further below.
		//
		// EDIT: there's some additional Smart Alec-ing going on here, see ParamValueSnapshotStore
		// for more info.
		ParamValueSnapshotStore value{};
	};

	// This one helps to manage/rewind the history stack to the indicated slot: once you PUSH an event onto
	// the history stack, you will obtain one ParameterHistoryStackMarker instance, which identifies the
	// history state *as it was just before you pushed the event*.
	//
	// This class "owns" that history state and will REWIND to it once it goes out of scope: this is akin to
	// deref=pointer for pointer management and has the same intent: even when exceptions are used and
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
		int index_{-1};				// any NEGATIVE index signals "do not rewind!", akin to any nullptr for deref=pointer.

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

	// -----------------------------------------------------------------------------------------

} // namespace 

#endif
