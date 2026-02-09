/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_CLASSES_BASE_H_
#define _LIB_PARAMS_CLASSES_BASE_H_

#include <parameters/impl/internal_dev_diagnostics.h>
#include <parameters/parameter_class_fundamentals.h>
#include <parameters/parameter_globals.h>
#include <parameters/helpers.h>
#include <parameters/impl/internal_helpers.h>
#include <parameters/impl/internal_cstring.h>
#include <parameters/fmt-support.h>
#include <cstdint>
#include <string>
#include <vector>
#include <functional>
#include <climits>
#include <any>
#include <span>
#include <cassert>
#include <stdexcept>

#include <parameters/sourceref_defstart.h>

namespace parameters {

	// --------------------------------------------------------------------------------------------------

	// Definition of various parameter types.

	// This is the base class, i.e. the common interface for all parameter types.
	// 
	// It defines the least common denominator of the API:
	// - parameter name
	// - how to get and set the parameter value using string values (used, f.e., when sourcing from JSON input)
	// - keeping track and reporting on the usage statistics of this particular parameter, i.e. when was it used and has its value been tweaked along the way?
	//
	// NOTE:
	// the new implementation does away with virtual functions, reducing the parameter class instance footprint,
	// by employing the CRTP technique (https://www.foonathan.net/2021/10/crtp-interface/ & https://en.wikipedia.org/wiki/Curiously_recurring_template_pattern).
	//
	class Param {
	protected:
		Param(const char *name, const char *comment, ParamsVector &owner, ParamState state = {}, ParamType type = UNKNOWN_PARAM);

		using cstring = internal::cstring;

	public:
		using ClassPtr = Param *;

		static constexpr const ParamType TypeId = UNKNOWN_PARAM;

		virtual ~Param();

		const char *name_str() const noexcept;
		const char *info_str() const noexcept;

		constexpr ParamType type() const noexcept
		{
			return type_;
		}
		constexpr bool is_type_of(const ParamType t) const noexcept
		{
			return type_ == t;
		}

		template <class T,
			std::enable_if_t<is_parameter_type<T, T>::value, bool> = true>
		T* as_ptr(void)
		{
			LIBPRMTR_DBG_HIT();
			if (!this->is_type_of(T::type())) {
				return nullptr;
			}
			else {
				T* p = reinterpret_cast<T*>(this);
				assert(p != nullptr);
				return p;
			}
		}

		template <class T,
			std::enable_if_t<is_parameter_type<T, T>::value, bool> = true>
		T& cast_as(void)
		{
			LIBPRMTR_DBG_HIT();
			T* p = this->as_ptr<T>();
			if (p == nullptr) {
				throw std::invalid_argument("parameter is not of required type");
			}
			return *p;
		}

		bool is_set() const noexcept;
		bool is_set_to_non_default_value() const noexcept;
		bool has_faulted() const noexcept;

		bool is_locked() const noexcept;
		void lock(bool locking = true);

		// Signal a (recoverable) fault; used, together with has_faulted() and reset_fault(), by the parameter classes' internals when,
		// f.e., a string value doesn't parse or fails to pass a parameter's validation checks.
		//
		// This signal remains signaled until the next call to reset_fault().
		// 
		// DO NOTE that any subsequent parameter value *write* operations for this parameter will internally *reset* the fault state,
		// thus using a clean slate against which the next parse+write (validation+modify checks) will be checked for (new) faults.
		//
		// DO NOTE that each call to `fault()` will bump the error signal count (statistics) for this parameter, hence any 
		// application-level reporting of parameter usage statistics will not miss to report these faults from having occurred.
		void fault() noexcept;

		// Reset the fault state of this parameter, so any subsequent write operation will not be aborted/skipped any more.
		// 
		// Is used to turn the fault signaled state OFF and parse+write a new incoming value.
		void reset_fault() noexcept;

		ParamsVector &owner() const noexcept;

		// Unregister this Param from the owner's list.
		// This breaks the reference cycle and is part of the Param cleanup phase when end-of-life has been reached.
		void release_from_owner();

		// We track Param/Variable setup/changes/usage through this administrative struct.
		// It helps us to diagnose and report which tesseract Params (Variables) are actually
		// USED in which program section and in the program as a whole, while we can also 
		// diagnose which variables have been set up during this session, and by *whom*, as
		// some Params will have been modified due to others having been set, e.g. `debug_all`.
		typedef struct access_counts {
			// the current section's counts
			statistics_uint_t reading{};
			statistics_uint_t writing{};   // counting the number of *write* actions, answering the question "did we assign a value to this one during this run?"
			statistics_uint_t changing{};  // counting the number of times a *write* action resulted in an actual *value change*, answering the question "did we use a non-default value for this one during this run?"
			statistics_uint_t faulting{};  // counting the number of times a *parse* action produced a *fault* instead of a legal value to be written into the parameter.
		} access_counts_t;

		const access_counts_t &access_counts() const noexcept;

		// Reset the access count statistics in preparation for the next run.
		// The current run's access count statistics will be lost, unless you have pushed a historic event before.
		void reset_access_counts() noexcept;

		// -----------------------------------------------------------------------------------------

		Param(const Param &o) = delete;
		Param(Param &&o) = delete;
		Param(const Param &&o) = delete;

		Param &operator=(const Param &other) = delete;
		Param &operator=(Param &&other) = delete;
		Param &operator=(const Param &&other) = delete;

		// -----------------------------------------------------------------------------------------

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
			// default_value
		};

		class HistoryRecord final {
		public:
			// `title` is an optional bit of info: when no title (or empty title) was provided when the historic snapshot
			// was created, then that implies we DO NOT have a specific title in mind and merely wish to refer to the
			// historic snapshot by way of its associated numeric index value.
			//
			// Wrapping it inside a std::unique_ptr communicates both the ownership of said string and its optionality:
			// a std::unique_ptr CAN be NULL! This takes much less storage than an std::optional at 48 bytes vs. 8 bytes
			// for the std::unique_ptr.
			std::unique_ptr<std::string> title;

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
			std::unique_ptr<HistoryRecordValueSnapshotBase> value_snapshot;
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
			{}
			ParameterHistoryStackMarker(Param &stack, int index) : param_(&stack), index_(index)
			{}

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

		// Push `title` event onto the history stack, if `title` is not already the currently active event.
		// 
		// Return the index to the previous state, as it was before the *push*. This allows one to
		// code simple push_if/pop sequences like these:
		// 
		//     ... // []
		//     int a = push_historic_event("a");
		//     ... // [a]
		//     int b = push_historic_event_if_not_yet_current("b");
		//     ... // [a, b]
		//     int b2 = push_historic_event_if_not_yet_current("b"); // will not push another 'b' event!
		//     assert(b2 == b + 1);
		//     ... // [a, b]
		//     pop_historic_event(b2); // does not pop an event as we are already/still at level b2.
		//     ... // [a, b]
		//     pop_historic_event(b);  // pops the 'b' event, eqv. to `pop_historic_event();` at this moment in run-time.
		//     ... // [a]
		//     pop_historic_event(a);  // pops the 'a' event, eqv. to `pop_historic_event();` at this moment in run-time.
		//     ... // []
		//     
		int push_historic_event_if_not_yet_current(const std::string &title);

		int push_historic_event_if_value_has_changed_since();

		// Pop one historic event. When the history stack is empty, the operation is a no-op.
		//
		// When the `event` parameter is used, this call is equivalent to `rewind_history_to(event)`.
		void pop_historic_event(int event = -1);

		void rewind_history_to(int event) {
			pop_historic_event(event);
		}

		int get_current_historic_event_index() const noexcept;

		const HistoryRecord &get_current_historic_event(int event = INT_MAX);

		virtual HistoryRecord get_snapshot(void) = 0;
		virtual bool reset_to_snapshot(const HistoryRecord &data) = 0;

		// Produce the individual statistics of the history states in the given range.
		// 
		// This is a useful utility when you wish to know/report the usage statistics of the historic events
		// you're about to pop:
		//
		//     auto records = get_historic_statistics(index);
		//     rewind_history_to(index);
		//     report_on_experiment_XYZ(records, ...);
		//
		// The `end_index` historic event is excluded for the reported range: this is congruent with
		// usual range specs as done elsewhere: *inclusive* start marker, *exclusive* end marker.
		//
		// Out of range historic event indexes are clipped to the available range.
		std::vector<HistoryRecord> get_historic_statistics(int start_index = 0, int end_index = INT_MAX);

protected:
		void clear_history();

public:
		// -----------------------------------------------------------------------------------------

		// `string_buffer_view` is intended for use with fast `Param` class methods which 'serialize'
		// the selected parameter data into a byte buffer as part of a larger operation (concatenation).
		//
		// It is NOT intended for use with Param class methods which are expected to use std::format
		// under the hood, such as human-readable 'printed' output, as those functions are std::string
		// based and are not available in an API form where they can write into a pre-existing buffer:
		// consequently those std::format-based methods will always incur std::string copying overhead,
		// while `string_buffer_view` is aimed at *minimal-or-zero-copying* cost member functions.
		//
		// Note that this is a `char` based type, rather than `char8_t` as one would theoretically
		// expect for a 'byte buffer' destination: `char` is ubiquitous out there, so the type and
		// interface should easily mesh with exisiting and new userland code, while I find `char8_t`
		// is cute but a type-conversion hassle in any old/new codebase. I know I should communicate
		// *intent* by making it `std::span<char8_t>` but that makes it pretty useless for code
		// cleanliness and readability out there, in my experience. So `std::span<char>` it is.
		//
		// EDIT: on second thought: f*ck it, let's make this `uint8_t` or `char8_t` based anyway!
		// We also want to communicate that we expect the output to be UTF8? Then it's `char8_t`;
		// when we intend to write *bytes*, it's gonna be `uint8_t`...
		//
		using string_buffer_view = std::span<uint8_t>;

		// Fetches the (possibly formatted) value of the param as a string; see the ValueFetchPurpose
		// enum documentation for detailed info which purposes are counted in the access statistics
		// and which aren't.
		virtual std::string value_str(ValueFetchPurpose purpose) const = 0;
		virtual string_buffer_view value_str(string_buffer_view dst, ValueFetchPurpose purpose) const = 0;

		// Fetches the (formatted for print/display) value of the param as a string and does not add
		// this access to the read counter tally. This is useful, f.e., when printing 'init'
		// (only-settable-before-first-use) parameters to config file or log file, independent
		// from the actual work process.
		//
		// We do not count this read access as this method is for *display* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		std::string formatted_value_str() const;
		string_buffer_view formatted_value_str(string_buffer_view dst) const;

		// Fetches the (raw, parseble for re-use via set_value() & for storing to serialized text data format files) value of the param as a string and DOES add
		// this access to the read counter tally. This is useful, f.e., when printing 'init'
		// (only-settable-before-first-use) parameters to config file, independent
		// from the actual work process.
		//
		// We do not count this read access as this method is for *validation/comparison* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		std::string raw_value_str() const;
		string_buffer_view raw_value_str(string_buffer_view dst) const;

		// Fetches the (formatted for print/display) default value of the param as a string and does not add
		// this access to the read counter tally. This is useful, f.e., when printing 'init'
		// (only-settable-before-first-use) parameters to config file or log file, independent
		// from the actual work process.
		//
		// We do not count this read access as this method is for *display* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		std::string formatted_default_value_str() const;
		string_buffer_view formatted_default_value_str(string_buffer_view dst) const;

		// Fetches the (raw, parseble for re-use via set_value()) default value of the param as a string and does not add
		// this access to the read counter tally. This is useful, f.e., when printing 'init'
		// (only-settable-before-first-use) parameters to config file or log file, independent
		// from the actual work process.
		//
		// We do not count this read access as this method is for *validation/comparison* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		std::string raw_default_value_str() const;
		string_buffer_view raw_default_value_str(string_buffer_view dst) const;

		// Return string representing the type of the parameter value, e.g. "integer"
		//
		// We do not count this read access as this method is for *display* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		std::string value_type_str() const;
		string_buffer_view value_type_str(string_buffer_view dst) const;

		// Return string representing the type of the parameter value, e.g. "integer"
		//
		// We do not count this read access as this method is for *print/write-to-file* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		std::string raw_value_type_str() const;
		string_buffer_view raw_value_type_str(string_buffer_view dst) const;

		// generic:
		virtual bool parse_value(const char *v) = 0;
		virtual bool parse_value(string_buffer_view v) = 0;
		virtual bool parse_value(std::string_view v) = 0;
		bool parse_value(const std::string &v)
		{
			LIBPRMTR_DBG_HIT();
			return parse_value(std::string_view{v});
		}

		// specific:
		// void set_value(const T& v);

		// return void instead of Param-based return type as we don't accept any copy/move constructors either!
#if 0  //-- disabled as they are easily confused with the derived classes' operator= ; use parse_value() instead.
		void operator=(const char *value)
		{
			LIBPRMTR_DBG_HIT();
			parse_value(value);
		}
		void operator=(const std::string &value)
		{
			LIBPRMTR_DBG_HIT();
			parse_value(value);
		}
		void operator=(string_buffer_view value)
		{
			LIBPRMTR_DBG_HIT();
			parse_value(value);
		}
		void operator=(std::string_view value)
		{
			LIBPRMTR_DBG_HIT();
			parse_value(value);
		}
#endif

		// catch-all for undesired V types, quite like https://stackoverflow.com/questions/12877546/how-do-i-avoid-implicit-conversions-on-non-constructing-functions
		template <class V>
		void operator=(const V value) = delete;

		const std::string operator + (void) const noexcept
		{
			LIBPRMTR_DBG_HIT();
			return value_str(ValueFetchPurpose::VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY);
		}

		// Optionally the `source_vec` can be used to source the value to reset the parameter to.
		// When no source vector is specified, or when the source vector does not specify this
		// particular parameter, then its value is reset to the default value which was
		// specified earlier in its constructor.
		virtual void ResetToDefault(const ParamsVectorSet *source_vec = nullptr) = 0;
		void ResetToDefault(const ParamsVectorSet &source_vec)
		{
			LIBPRMTR_DBG_HIT();
			ResetToDefault(&source_vec);
		}

	// -------------------------- dedicated constructors, copy, move constructors, operator= ---------------------------

	public:
		// operator T() const noexcept;
		// operator const T &() const noexcept;
		// operator const T *() const noexcept;
		 
		// void operator=(T value);
		// void operator=(const T &value);
		// void operator=(const T *value);

		//const TypedParamClass::ValueType& operator () (void) const noexcept;

#if defined(CLI11_VERSION)
		virtual CLI::callback_t as_CLI11_lambda() noexcept = 0;

		using CLI11_function = std::function<void (std::int64_t)>;

		virtual CLI11_function as_CLI11_func() = 0;

#if 0
		virtual CLI::Option as_CLI11_Option(CLI::App *parent) = 0;
#endif
#endif

		//virtual const char* c_str() const = 0;
		virtual std::string str() const = 0;

		virtual bool empty() const noexcept = 0;

		// the Param::set_value methods will not be considered by the compiler here, resulting in at least 1 compile error in params.cpp,
		// due to this nasty little blurb:
		//
		// > Member lookup rules are defined in Section 10.2/2
		// >
		// > The following steps define the result of name lookup in a class scope, C.
		// > First, every declaration for the name in the class and in each of its base class sub-objects is considered. A member name f
		// > in one sub-object B hides a member name f in a sub-object A if A is a base class sub-object of B. Any declarations that are
		// > so hidden are eliminated from consideration.          <-- !!!
		// > Each of these declarations that was introduced by a using-declaration is considered to be from each sub-object of C that is
		// > of the type containing the declara-tion designated by the using-declaration. If the resulting set of declarations are not
		// > all from sub-objects of the same type, or the set has a nonstatic member and includes members from distinct sub-objects,
		// > there is an ambiguity and the program is ill-formed. Otherwise that set is the result of the lookup.
		//
		// Found here: https://stackoverflow.com/questions/5368862/why-do-multiple-inherited-functions-with-same-name-but-different-signatures-not
		// which seems to be off-topic due to the mutiple-inheritance issues discussed there, but the phrasing of that little C++ standards blurb
		// is such that it applies to our situation as well, where we only replace/override a *subset* of the available set_value() methods from
		// the Params class. Half a year later and I stumble across that little paragraph; would never have thought to apply a `using` statement
		// here, but it works! !@#$%^&* C++!
		//
		// Incidentally, the fruity thing about it all is that it only errors out for StringParam in params.cpp, while a sane individual would've
		// reckoned it'd bother all four of them: IntParam, FloatParam, etc.

		//const TypedParamClass::ValueType &value() const noexcept;

#if 0
		TypedParamClass::ParamOnModifyFunction* set_on_modify_handler(TypedParamClass::ParamOnModifyFunction* on_modify_f);
		void clear_on_modify_handler();
		TypedParamClass::ParamOnValidateFunction* set_on_validate_handler(TypedParamClass::ParamOnValidateFunction* on_validate_f);
		void clear_on_validate_handler();
		TypedParamClass::ParamOnParseFunction* set_on_parse_handler(TypedParamClass::ParamOnParseFunction* on_parse_f);
		void clear_on_parse_handler();
		TypedParamClass::ParamOnFormatFunction* set_on_format_handler(TypedParamClass::ParamOnFormatFunction* on_format_f);
		void clear_on_format_handler();
#endif

#if 0
		template<std::output_iterator<char> It>
		It format_to(It out) const;
#endif

	protected:
		const char *name_{}; // name of this parameter
		const char *info_{}; // for menus

		ParamsVector &owner_;

#if 0
		ConcreteParamType::ParamValueContainer value_;
		ConcreteParamType::ParamValueContainer default_;

		std::vector<ConcreteParamType::ParamValueContainer> history_;
#endif

		mutable access_counts_t access_counts_;

		// Note: after inspecting the Param class layout using MSVC struct layout view, it turns out there's no benefit at all
		// to using bitfields for most of these, so we do without...

		ParamType type_;

		ParamState state_;

		uint8_t b_surplus_{0};

		// Extra trick for memory-compressed BoolParam/Int8Param/Int16Param: 
		// we include those specific values in here, so they get *packed* into the base class layout, 
		// which reduces the footprint for BoolParam type variables.
		//
		// This is a very cheap trick (in both senses ;-) ) and would not work for the other (larger) Param types as their
		// raw values take up more than 2 bytes each.
		uint16_t b_value_{0};
		uint16_t b_default_{0};
	};

	// --------------------------------------------------------------------------------------------------

	template <typename ConcreteParamType, class Assistant>
	class ConcreteParamCore: public Param {
	public:
		using Param::Param;
		using Param::operator=;

	protected:
		ConcreteParamType::ParamValueContainer value_;
		ConcreteParamType::ParamValueContainer default_;
	};

	using ParameterHistoryStackMarker = Param::ParameterHistoryStackMarker;

} // namespace 

// --------------------------------------------------------------------------------------------------

#include <parameters/sourceref_defend.h>

#endif

