/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_CLASSES_VECTOR_BASE_H_
#define _LIB_PARAMS_CLASSES_VECTOR_BASE_H_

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

	protected:
		VectorTypedParam(const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO, ParamType type = ClassTypeId);

	public:
		virtual ~VectorTypedParam();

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

		// Return the index to the previous state, as it was before the *push*.
		virtual int push_historic_event(const std::string &title) override;

		// Push `title` event onto the history stack, if `title` is not already the currently active event.
		virtual int push_historic_event_if_not_yet_current(const std::string &title) override;

		// Pop one historic event. When the history stack is empty, the operation is a no-op.
		virtual void pop_historic_event(int event = -1) override;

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
		virtual std::string value_str(ValueFetchPurpose purpose) const override;
		virtual string_buffer_view value_str(string_buffer_view dst, ValueFetchPurpose purpose) const override;

		// generic:
		virtual bool set_value(const char *v) override;
		virtual bool set_value(string_buffer_view v) override;
		virtual bool set_value(std::string_view v) override;
		using ParentClassType::set_value;
		virtual bool set_value(const std::vector<const char *> &v);
		virtual bool set_value(const std::vector<std::string_view> &v);
		virtual bool set_value(const std::vector<std::string> &v);
		virtual bool set_value(std::initializer_list<const char *> v);
		virtual bool set_value(std::initializer_list<std::string_view> v);
		virtual bool set_value(std::initializer_list<std::string> v);

		// return void instead of Param-based return type as we don't accept any copy/move constructors either!
		using ParentClassType::operator=;

		// Optionally the `source_vec` can be used to source the value to reset the parameter to.
		// When no source vector is specified, or when the source vector does not specify this
		// particular parameter, then its value is reset to the default value which was
		// specified earlier in its constructor.
		virtual void ResetToDefault(const ParamsVectorSet *source_vec = nullptr) override;
		using ParentClassType::ResetToDefault;

	// -------------------------- dedicated constructors, copy, move constructors, operator= ---------------------------

	public:
		MK_CONSTRUCTORS(VectorTypedParam, const initializer_list &);
		MK_CONSTRUCTORS(VectorTypedParam, const VecT &);
#if 01
		MK_NON_NULLPTR_STRING_PTR_CONSTRUCTORS(VectorTypedParam, const char *);
		MK_NON_NULLPTR_VALUE_PTR_CONSTRUCTORS(VectorTypedParam, VecT *);
#else
		template <typename V>
		requires(
			std::enable_if_t<
				std::conjunction<
					std::is_convertible<V, const char *> ,
					std::negation< std::is_null_pointer<V> >
				>::type
				, bool>::value
		)
		SmallValueTypedParam(V value, const char *name, const char *comment, ParamsVector &owner):
			SmallValueTypedParam(T(!value), name, comment, owner, ParamState(), SmallValueTypedParam::TheEventHandlers())
		{ }

		template <typename V>
		requires(
			std::enable_if_t<
				std::conjunction<
					std::is_convertible<V, T *> ,
					std::negation< std::is_null_pointer<V> >
				>::type
				, bool>::value
		)
		SmallValueTypedParam(V value, const char *name, const char *comment, ParamsVector &owner):
			SmallValueTypedParam(!!value, name, comment, owner, ParamState(), SmallValueTypedParam::TheEventHandlers())
		{ }
#endif

		static constexpr ParamType type() noexcept;

		// operator T() const;
		operator const VecT &() const noexcept;
		operator const VecT *() const noexcept;
		// void operator=(T value);
		void operator=(const VecT &value);
		void operator=(const VecT *value);
		void operator=(const initializer_list &value);

		const VecT& operator () (void) const noexcept;

#if defined(CLI11_VERSION)
		virtual CLI::callback_t as_CLI11_lambda() noexcept override {
			return [this](CLI::results_t res) {
				if (res.size() < 1)
					return false;
				//this->reset_fault();
				return this->set_value(res);
				//return !this->fault();
			};
		}
#endif

		// Produce a reference to the parameter-internal assistant instance.
		// 
		// Used, for example, by the parse handler, to obtain info about delimiters, etc., necessary to successfully parse a string value into a T object.
		static Assistant &get_assistant();
		static const Assistant &cget_assistant();

		//virtual const char* c_str() const override;
		virtual std::string str() const override;

		virtual bool empty() const noexcept override;

		bool set_raw_value(const VecT& v);
		bool set_raw_value(const initializer_list& v);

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

		const VecT &value() const noexcept;

		ParamOnModifyFunction* set_on_modify_handler(ParamOnModifyFunction* on_modify_f);
		void clear_on_modify_handler();
		ParamOnValidateFunction* set_on_validate_handler(ParamOnValidateFunction* on_validate_f);
		void clear_on_validate_handler();
		ParamOnParseFunction* set_on_parse_handler(ParamOnParseFunction* on_parse_f);
		void clear_on_parse_handler();
		ParamOnFormatFunction* set_on_format_handler(ParamOnFormatFunction* on_format_f);
		void clear_on_format_handler();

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
#define PARAM_TEMPLATES_IMPLEMENTATION
#include <parameters/impl/parameter_class_vector_base_impl.h>
#undef PARAM_TEMPLATES_IMPLEMENTATION

#include <parameters/sourceref_defend.h>

#endif
