/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_CLASSES_VECTOR_BASE_H_
#define _LIB_PARAMS_CLASSES_VECTOR_BASE_H_

#include <parameters/impl/internal_dev_diagnostics.h>
#include <parameters/parameter_class_fundamentals.h>
#include <parameters/parameter_class_base.h>
#include <parameters/parameter_globals.h>
#include <parameters/helpers.h>
#include <parameters/impl/internal_helpers.h>
#include <parameters/fmt-support.h>
#include <cstdint>
#include <string>
#include <vector>
#include <functional>
#include <limits>
#include <any>
#include <span>
#include <cassert>

#include <parameters/sourceref_defstart.h>

namespace parameters {

	// --------------------------------------------------------------------------------------------------

/*
 * NOTE: a previous version of these typed parameter classes used C++ templates, but I find that templates cannot do one thing:
 * make sure that the copy and move constructors + operator= methods for the *final class* are matched, unless such a class is
 * only a `using` statement of a template instantiation.
 *
 * Hence we succumb to using preprocessor macros below instead, until someone better versed in C++ than me comes along and keeps things readable; I didn't succeed
 * for the RefTypeParam-based StringSetParam and IntSetParam classes, so those are produced with some help from the preprocessor
 * instead.
 */

	// Use this one for sets (array/vector) of basic types:
	template <class ElemT, class Assistant, ParamType ClassTypeId>
	class VectorTypedParam: public Param {
		using RTP = VectorTypedParam<ElemT, Assistant, ClassTypeId>;
		using VecT = std::vector<ElemT>;
		using ParentClassType = Param;

	public:
		// forward declaration for use by the protected constructor, et al.
		struct TheEventHandlers;

		using ClassPtr = RTP *;

		static constexpr const ParamType TypeId = ClassTypeId;

	protected:
		VectorTypedParam(const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO(RTP), ParamType type = ClassTypeId)
			: Param(name, comment, owner, state, type)
			, event_(remixTheEventHandlers(userdef_handlers, getTheDefaultEventHandlers()))
		{
			LIBPRMTR_DBG_HIT();
		}

	public:
		virtual ~VectorTypedParam()
		{
			LIBPRMTR_DBG_HIT();
		}

		using ValueType = VecT;
		using ElementValueType = ElemT;

		using initializer_list = std::initializer_list<ElemT>;
		
		using ParentClassType::Param;
		using ParentClassType::string_buffer_view;
		using ParentClassType::formatted_value_str;
		using ParentClassType::raw_value_str;
		using ParentClassType::formatted_default_value_str;
		using ParentClassType::raw_default_value_str;

		// Return when modify/write action may proceed; throw an exception on (non-recovered) error. `new_value` MAY have been adjusted by this modify handler. The modify handler is not supposed to modify any read/write/modify access accounting data. Minor infractions (which resulted in some form of recovery) may be signaled by flagging the parameter state via its fault() API method.
		typedef void ParamOnModifyCFunction(RTP &target, const VecT &old_value, VecT &new_value, const VecT &default_value);

		// Return when validation action passed and modify/write may proceed; throw an exception on (non-recovered) error. `new_value` MAY have been adjusted by this validation handler. The validation handler is not supposed to modify any read/write/modify access accounting data. Minor infractions (which resulted in some form of recovery) may be signaled by flagging the parameter state via its fault() API method.
		typedef void ParamOnValidateCFunction(RTP &target, const VecT &old_value, VecT &new_value, const VecT &default_value);

		// Return when the parse action (parsing `source_value_str` starting at offset `pos`) completed successfully or required only minor recovery; throw an exception on (non-recovered) error.
		// `new_value` will contain the parsed value produced by this parse handler, while `pos` will have been moved to the end of the parsed content.
		// The string parse handler is not supposed to modify any read/write/modify access accounting data.
		// Minor infractions (which resulted in some form of recovery) may be signaled by flagging the parameter state via its fault() API method.
		typedef void ParamOnParseCFunction(RTP &target, VecT &new_value, const std::string &source_value_str, unsigned int &pos);

		// Return the formatted string value, depending on the formatting purpose. The format handler is not supposed to modify any read/write/modify access accounting data.
		// This formatting action is supposed to always succeed or fail fatally (e.g. out of heap memory) by throwing an exception.
		// The formatter implementation is not supposed to signal any errors via the fault() API method.
		typedef std::string ParamOnFormatCFunction(const RTP &source, const VecT &value, const VecT& default_value, ValueFetchPurpose purpose);

		using ParamOnModifyFunction = ParamOnModifyCFunction;
		using ParamOnValidateFunction = ParamOnValidateCFunction;
		using ParamOnParseFunction = ParamOnParseCFunction;
		using ParamOnFormatFunction = ParamOnFormatCFunction;

		struct TheEventHandlers {
			ParamOnModifyFunction* on_modify_f{nullptr};
			ParamOnValidateFunction* on_validate_f{nullptr};
			ParamOnParseFunction* on_parse_f{nullptr};
			ParamOnFormatFunction* on_format_f{nullptr};
		};

		// -----------------------------------------------------------------------------------------

		VectorTypedParam(const RTP &o) = delete;
		VectorTypedParam(RTP &&o) = delete;
		VectorTypedParam(const RTP &&o) = delete;

		RTP &operator=(const RTP &other) = delete;
		RTP &operator=(RTP &&other) = delete;
		RTP &operator=(const RTP &&other) = delete;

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

		struct HistoryRecord : public HistoryRecordBase {
			ValueType value;
		};


		// Push `title` event onto the history stack.
		// 
		// Return the index to the previous state, as it was before the *push*,
		// which MAY be passed to `pop_historic_event()` at the end of the event's codde chunk.
		virtual int push_historic_event(const std::string &title) override;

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
		virtual int push_historic_event_if_not_yet_current(const std::string &title) override;

		// Pop one historic event. When the history stack is empty, the operation is a no-op.
		//
		// When the `event` parameter is used, this call is equivalent to `rewind_history_to(event)`.
		virtual void pop_historic_event(int event = -1) override;

#if 0
		void rewind_history_to(int event) {
			pop_historic_event(event);
		}
#else
		using ParentClassType::rewind_history_to;
#endif

		virtual int get_current_historic_event_index() const noexcept override;

		virtual const HistoryRecordBase & get_current_basic_historic_event(int event = INT_MAX) override;

		const HistoryRecord & get_current_historic_event(unsigned int event);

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
		virtual std::vector<HistoryRecordBase> get_basic_historic_statistics(int start_index = 0, int end_index = INT_MAX) override;

		std::vector<HistoryRecord> get_historic_statistics(int start_index = 0, int end_index = INT_MAX);

protected:
		virtual void clear_history() override;

public:
		// -----------------------------------------------------------------------------------------

		// Fetches the (possibly formatted) value of the param as a string; see the ValueFetchPurpose
		// enum documentation for detailed info which purposes are counted in the access statistics
		// and which aren't.
		virtual std::string value_str(ValueFetchPurpose purpose) const override
		{
			LIBPRMTR_DBG_HIT();
			if (purpose == VALSTR_PURPOSE_DATA_4_USE)
				safe_inc(access_counts_.reading);
			return event_.on_format_f(*this, value_, default_, purpose);
			/* VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY:
				std::string rv = "\u00AB";
				rv += value_;
				rv += "\u00BB";
				return std::move(rv);
			*/
		}
		virtual string_buffer_view value_str(string_buffer_view dst, ValueFetchPurpose purpose) const override
		{
			LIBPRMTR_DBG_HIT();
			std::string s = value_str(purpose);
			// TODO
			return dst;
		}

		// generic:
		virtual bool parse_value(const char *v) override
		{
			LIBPRMTR_DBG_HIT();
			unsigned int pos = 0;
			std::string vs(v == nullptr ? "" : v);
			VecT vv;
			reset_fault();
			event_.on_parse_f(*this, vv, vs, pos); // minor(=recoverable) errors shall have signalled by calling fault()
			// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
			if (!has_faulted()) {
				return set_raw_value(vv);
			}
			return has_faulted();
		}
		virtual bool parse_value(string_buffer_view v) override;
		virtual bool parse_value(std::string_view v) override;
		using ParentClassType::parse_value;
		virtual bool parse_value(const std::vector<const char *> &va)
		{
			LIBPRMTR_DBG_HIT();
			VecT vv;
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
		virtual bool parse_value(const std::vector<std::string_view> &va)
		{
			LIBPRMTR_DBG_HIT();
			VecT vv;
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
		virtual bool parse_value(const std::vector<std::string> &va)
		{
			LIBPRMTR_DBG_HIT();
			VecT vv;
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
		virtual bool parse_value(std::initializer_list<const char *> va)
		{
			LIBPRMTR_DBG_HIT();
			VecT vv;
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
		virtual bool parse_value(std::initializer_list<std::string_view> va)
		{
			LIBPRMTR_DBG_HIT();
			VecT vv;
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
		virtual bool parse_value(std::initializer_list<std::string> va)
		{
			LIBPRMTR_DBG_HIT();
			VecT vv;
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

		// return void instead of Param-based return type as we don't accept any copy/move constructors either!
#if 0   // --> this clashes badly with the `operator=` in any derived classes and it's precisely *those* we want this `operator=` to use, so we ditch these!
		using ParentClassType::operator=;
#endif

		// Optionally the `source_vec` can be used to source the value to reset the parameter to.
		// When no source vector is specified, or when the source vector does not specify this
		// particular parameter, then its value is reset to the default value which was
		// specified earlier in its constructor.
		virtual void ResetToDefault(const ParamsVectorSet *source_vec = nullptr) override
		{
			LIBPRMTR_DBG_HIT();
			if (source_vec != nullptr) {
				RTP *source = source_vec->find<RTP>(name_str());
				if (source != nullptr) {
					set_raw_value(source->value());
					return;
				}
			}
			set_raw_value(default_);
		}
		using ParentClassType::ResetToDefault;

	// -------------------------- dedicated constructors, copy, move constructors, operator= ---------------------------

	public:
		MK_CONSTRUCTORS(VectorTypedParam, /* template<bool dummy = true> */ , const initializer_list &)
		MK_CONSTRUCTORS(VectorTypedParam, /* template<bool dummy = true> */ , nullptr_t)
		MK_CONSTRUCTORS(VectorTypedParam, /* template<bool dummy = true> */ , const VecT &)
		MK_CONSTRUCTORS(VectorTypedParam, template<bool dummy = true>, const char *)
		MK_CONSTRUCTORS(VectorTypedParam, template<bool dummy = true>, VecT *)

		VectorTypedParam(const initializer_list &value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO(RTP))
			: VectorTypedParam(name, comment, GlobalParams(), ParamState(), TheEventHandlers())
		{
			LIBPRMTR_DBG_HIT();
			value_ = VecT(value);
			default_ = value_;
		}
		VectorTypedParam(nullptr_t, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO(RTP))
			: VectorTypedParam(name, comment, GlobalParams(), ParamState(), TheEventHandlers())
		{
			LIBPRMTR_DBG_HIT();
			value_ = {};
			default_ = {};
		}
		VectorTypedParam(const VecT &value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO(RTP))
			: VectorTypedParam(name, comment, GlobalParams(), ParamState(), TheEventHandlers())
		{
			LIBPRMTR_DBG_HIT();
			value_ = value;
			default_ = value;
		}
		VectorTypedParam(const char *value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO(RTP))
			: VectorTypedParam(name, comment, GlobalParams(), ParamState(), TheEventHandlers())
		{
			LIBPRMTR_DBG_HIT();
			value_ = {};
			default_ = {};

			unsigned int pos = 0;
			std::string vs(value == nullptr ? "" : value);
			VecT vv;
			reset_fault();
			event_.on_parse_f(*this, vv, vs, pos); // minor(=recoverable) errors shall have signalled by calling fault()
			// when a signaled parse error occurred, we won't write the (faulty/undefined) value:
			if (!has_faulted()) {
				// parse_value(vv, PARAM_VALUE_IS_DEFAULT, nullptr);
				value_ = vv;
				default_ = vv;
			}
		}
		VectorTypedParam(VecT *value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO(RTP))
			: VectorTypedParam(name, comment, GlobalParams(), ParamState(), TheEventHandlers())
		{
			LIBPRMTR_DBG_HIT();
			if (value != nullptr) {
				value_ = *value;
				default_ = *value;
			} else {
				value_ = {};
				default_ = {};
			}
		}

		static constexpr ParamType type() noexcept
		{
			return ClassTypeId;
		}

		// operator T() const;
		operator const VecT &() const noexcept
		{
			LIBPRMTR_DBG_HIT();
			return value();
		}
		operator const VecT *() const noexcept
		{
			LIBPRMTR_DBG_HIT();
			return &value();
		}
		// void operator=(T value);
		void operator=(const VecT &value)
		{
			LIBPRMTR_DBG_HIT();
			set_raw_value(value);
		}
		void operator=(const VecT *value)
		{
			LIBPRMTR_DBG_HIT();
			set_raw_value(value == nullptr ? VecT() : *value);
		}
		void operator=(const initializer_list &value)
		{
			LIBPRMTR_DBG_HIT();
			set_raw_value(value);
		}

		const VecT& operator + (void) const noexcept
		{
			LIBPRMTR_DBG_HIT();
			return value();
		}

		const VecT& operator () (void) const noexcept
		{
			LIBPRMTR_DBG_HIT();
			return value();
		}

#if defined(CLI11_VERSION)
		virtual CLI::callback_t as_CLI11_lambda() noexcept override {
			LIBPRMTR_DBG_HIT();
			return [this](CLI::results_t res) {
				LIBPRMTR_DBG_HIT();
				if (res.size() < 1)
					return false;
				//this->reset_fault();
				return this->parse_value(res);
				//return !this->fault();
			};
		}

		virtual CLI11_function as_CLI11_func() override {
			LIBPRMTR_DBG_HIT();
			assert(!"as_CLI11_func() method is not supported for Vector-type Parameters.");
			throw std::invalid_argument("as_CLI11_func() method is not supported for Vector-type Parameters.");
		}

#if 0
		virtual CLI::Option as_CLI11_Option(CLI::App *parent) override {
			LIBPRMTR_DBG_HIT();

			return CLI::Option(std::format("--{}", this->name_str()), this->info_str(), this->as_CLI11_lambda(), parent);
		}
#endif
#endif

		// Produce a reference to the parameter-internal assistant instance.
		// 
		// Used, for example, by the parse handler, to obtain info about delimiters, etc., necessary to successfully parse a string value into a T object.
		static Assistant &get_assistant();
		static const Assistant &cget_assistant();

		//virtual const char* c_str() const override;
		virtual std::string str() const override
		{
			LIBPRMTR_DBG_HIT();
			return value_str(ValueFetchPurpose::VALSTR_PURPOSE_DATA_4_USE);
		}

		virtual bool empty() const noexcept override
		{
			LIBPRMTR_DBG_HIT();
			return value().empty();
		}

		bool set_raw_value(const VecT& v)
		{
			LIBPRMTR_DBG_HIT();
			reset_fault();

			VecT value{v};

			safe_inc(access_counts_.writing);
			// ^^^^^^^ --
			// Our 'writing' statistic counts write ATTEMPTS, in reality.
			// Any real change is tracked by the 'changing' statistic (see further below)!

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
		bool set_raw_value(const initializer_list& v)
		{
			LIBPRMTR_DBG_HIT();
			reset_fault();

			safe_inc(access_counts_.writing);
			// ^^^^^^^ --
			// Our 'writing' statistic counts write ATTEMPTS, in reality.
			// Any real change is tracked by the 'changing' statistic (see further below)!

			VecT value{v};		// just to drop the const modifier, as we don't accept that in the on_validate_f() call.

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

		template <typename U, typename = std::enable_if_t<!std::is_same_v<VecT, std::vector<std::string>>, U>>
		bool set_raw_value(const std::vector<std::string>& v);

		template <typename U, typename = std::enable_if_t<!std::is_same_v<VecT, std::vector<std::string_view>>, U>>
		bool set_raw_value(const std::vector<std::string_view>& v);

		template <typename U, typename = std::enable_if_t<!std::is_same_v<VecT, std::vector<const char *>>, U>>
		bool set_raw_value(const std::vector<const char *>& v);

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

		const VecT &value() const noexcept
		{
			LIBPRMTR_DBG_HIT();
			safe_inc(access_counts_.reading);
			return value_;
		}

		const VecT &get() const noexcept
		{
			LIBPRMTR_DBG_HIT();
			safe_inc(access_counts_.reading);
			return value_;
		}

		// ------- facade: vector-type methods, mimicking std::vector<T> behaviour ??? -----------------

		// Well, here's a conundrum: we want to track read & write operations to our *parameter*
		// individually (gathering access statistics), so, while presenting a facade-like interface
		// to the underlying std::vector here could be a readability (transparency) boon,
		// we are *technically* better off treating our underlying vector as a sort of *atomic unit*.
		//
		// Ergo, we WILL NOT present a facade-like interface here to allow read (and write!) access
		// to its *elements* here.
		// The consequence is userland code which desires to do this anyway (i.e. edit individual elements
		// in the vector) will be a little convoluted as there's a mandatory vector read (copy) plus
		// re-assignment into this parameter at the end, instead.
		// For large vectors especially this is extra copy overhead, but here's our argument to stick to
		// our guns in this aspect:
		// - parameters are assumed to be set up and 'assigned' (edited) 'as a single unit'.
		// - parameters which carry large(-ish) vectors are assumed to be rare, as most application
		//   configuration and parameterization involved single values, not vectors loaded with that stuff!
		// - we're not aiming to become a 'instrumentation' toolkit for software engineering tasks such
		//   as application profiling. While this library MAY be used for that and similar 'performance check'
		//   tasks, it's design goal was to help application users to 'discover' which parameters in the
		//   applications are actually used (and possibly where, at a large module/component abstraction
		//   level), rather than line/function-precise profiling & reporting.
		// - C++ operator[] and other means don't hand us an *easy* means to discern whether the current
		//   parameter *element access* is a READ or WRITE operation:
		//
		//       vector_param[idx] = elem_value;	// read
		//
		//   and
		//
		//       elem_value = vector_param[idx];	// write
		//
		//   travel through the same `operator[]`, as does:
		//
		//       value2 = vector_param[idx] = elem_value;	// write & read! :: actually a write + copy.
		//
		// Consequently we (grudgingly) accept that we won't be providing a std::vector interface facade
		// as part of this parameter type.
		//
		// The way to deal with in userland code is this (slightly convoluted in our opinion) vector-replicating code:
		//
		//      const VecT& v = parameter.get();		// read
		//      foo = v[idx1];
		//      bar = v[idx2];
		//
		// and
		//
		//      VecT v = parameter.get();				// read --> copy the vector!
		//		// element write ops we won't be observing:
		//      v[idx1] = foo;
		//      v[idx2] = bar;
		//      parameter = v;							// write --> replacing the stored vector!
		//

#if defined(STRONGLY_DISCOURAGED_PARAM_VECTOR_FACDE_CODE)

		const ElementValueType& operator[](const int index) const noexcept
		{
			LIBPRMTR_DBG_HIT();
			// an all-const prototype like this suggests we're only *reading* from the vector.
			// That's nice...
			// (It's the non-const simile that's where all the trouble gathers!...)
			safe_inc(access_counts_.reading);
			return value_[index];
		}

		ElementValueType& operator[](const int index) noexcept
		{
			LIBPRMTR_DBG_HIT();
			// First problem with this API, or rather... its *use*:
			// 'uncareful' userland code may cause the compiler to pick this one over the read-access-only
			// one immediately above, while the userland code *does not assign into the element* and
			// thus conflates a READ with an assumed-WRITE action, without any means available to us,
			// right here, to find out this is happening.
			// This is, in my opinion, a strong argument NOT to provide this interface, as it makes
			// things hard and overly ambiguous, while we designed this library and spent considerable
			// effort to ensure it does what its goals demand.
			//
			//     ElementValueType user_v = param[idx];
			//     // ...
			//     // ... using user_v, no changes to param...
			//
			// is sufficient to accomplish this. Another nail in the coffin of 'transparent use' of
			// vector-based parameters, alas.

			safe_inc(access_counts_.writing);
			// oh boy! NEXT PROBLEM: we must pump this change through the change detector callback
			// function and that one won't be able to see *anything* unless we feed it a
			// *modified COPY* of the vector!
			//
			// > If we don't, our `.changed` statistic will be b0rked, at least! Plus, with custom callbacks,
			// > you can different behaviour iff we decide not to invoke that callback here!
			// 
			// Hence we require a whole-vector copy for every element change done via any API
			// like this one, which, when you take a second to think about it, is *horribly inefficient*
			// as now you have an (facade) interface introducing O(N) vector COPIES for N element
			// writes!
			//
			// See the note further above about our rationale for not providing this vector facade:
			// now that ONE(1) VECTOR COPY per bunch-of-element-edits, resulting from the suggested
			// 'slightly convoluted' work-around mentioned there, turns out to be rather
			// *more efficient* as that's O(1) vector copies' overhead per bunch of element edits,
			// rather than the O(N) overhead effected through this facade approach!
			return value_[index];
		}

		const ElementValueType& at(const int index) const
		{
			LIBPRMTR_DBG_HIT();
			// an all-const prototype like this suggests we're only *reading* from the vector.
			// That's nice...
			// (It's the non-const simile that's where all the trouble gathers!...)
			safe_inc(access_counts_.reading);
			return value_.at(index);
		}

		ElementValueType& at(const int index)
		{
			LIBPRMTR_DBG_HIT();
			// all the same trouble as `operator[]` above. 'Nuf said...
			safe_inc(access_counts_.writing);
			// access_counts_.changed = ???
			return value_.at(index);
		}

#endif

		// -----------------------------------------------------------------------------------------

		ParamOnModifyFunction* set_on_modify_handler(ParamOnModifyFunction* on_modify_f)
		{
			RTP::ParamOnModifyFunction* rv = event_.on_modify_f;
			if (!on_modify_f)
				on_modify_f = getTheDefaultEventHandlers().on_modify_f;
			event_.on_modify_f = on_modify_f;
			return rv;
		}
		void clear_on_modify_handler()
		{
			event_.on_modify_f = getTheDefaultEventHandlers().on_modify_f;
		}
		ParamOnValidateFunction* set_on_validate_handler(ParamOnValidateFunction* on_validate_f)
		{
			RTP::ParamOnValidateFunction* rv = event_.on_validate_f;
			if (!on_validate_f)
				on_validate_f = getTheDefaultEventHandlers().on_validate_f;
			event_.on_validate_f = on_validate_f;
			return rv;
		}
		void clear_on_validate_handler()
		{
			event_.on_validate_f = getTheDefaultEventHandlers().on_validate_f;
		}
		ParamOnParseFunction* set_on_parse_handler(ParamOnParseFunction* on_parse_f)
		{
			RTP::ParamOnParseFunction* rv = event_.on_parse_f;
			if (!on_parse_f)
				on_parse_f = getTheDefaultEventHandlers().on_parse_f;
			event_.on_parse_f = on_parse_f;
			return rv;
		}
		void clear_on_parse_handler()
		{
			event_.on_parse_f = getTheDefaultEventHandlers().on_parse_f;
		}
		ParamOnFormatFunction* set_on_format_handler(ParamOnFormatFunction* on_format_f)
		{
			RTP::ParamOnFormatFunction* rv = event_.on_format_f;
			if (!on_format_f)
				on_format_f = getTheDefaultEventHandlers().on_format_f;
			event_.on_format_f = on_format_f;
			return rv;
		}
		void clear_on_format_handler()
		{
			event_.on_format_f = getTheDefaultEventHandlers().on_format_f;
		}

		template<std::output_iterator<char> It>
		It format_to(It out) const {
			out = std::format_to(std::move(out), "{}: ", this->name_str());
			const char *delim = "{";
			const VecT &v = value();
			for (const auto& elem : v) {
				out = std::format_to(std::move(out), "{}{}", std::exchange(delim, ", "), elem);
			}
			return std::format_to(std::move(out), "}}");
		}

		static const TheEventHandlers getTheDefaultEventHandlers();

	protected:
		TheEventHandlers event_;

	protected:
		VecT value_;
		VecT default_;

		std::vector<HistoryRecord> *history_;

		// Assistant assistant_;   --> use one instance for all instances; if you want more sophistication, replace the default `on_format_f_` instead.
	};

} // namespace 

// --------------------------------------------------------------------------------------------------

// remove the macros to help set up the member prototypes
#ifdef PARAM_TEMPLATES_IMPLEMENTATION
#include <parameters/impl/parameter_class_vector_base_impl.h>
#endif

#include <parameters/sourceref_defend.h>

#endif
