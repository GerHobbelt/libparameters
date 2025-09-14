/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_CLASSES_SMALL_VALUE_TYPED_H_
#define _LIB_PARAMS_CLASSES_SMALL_VALUE_TYPED_H_

#include <parameters/parameter_class_fundamentals.h>
#include <parameters/parameter_class_base.h>
#include <parameters/parameter_class_base_template.h>
#include <parameters/parameter_globals.h>
#include <parameters/fmt-support.h>
#include <cstdint>
#include <string>
#include <vector>
#include <functional>
#include <limits>
#include <any>
#include <span>


namespace parameters {

#include <parameters/sourceref_defstart.h>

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

	template<typename T>
	constexpr bool IsSmallInteger16() {
		size_t n = std::numeric_limits<T>::max();
		return std::numeric_limits<T>::is_integer && (n <= 65536u);
	}

	// Using this one as the base for fundamental types:
	template <class T, class Assistant>
		requires (IsSmallInteger16<T>())
	class SmallValueTypedParam: public TypedParamBase<T, Assistant, SmallValueTypedParam<T, Assistant>> {
		using RTP = SmallValueTypedParam<T, Assistant>;
		using ParentClassType = TypedParamBase<T, Assistant, SmallValueTypedParam<T, Assistant>>;

	public:
		virtual ~SmallValueTypedParam();

		using ValueType = T;

		//using ParentClassType::Param;
		using ParentClassType::string_buffer_view;
		using ParentClassType::formatted_value_str;
		using ParentClassType::raw_value_str;
		using ParentClassType::formatted_default_value_str;
		using ParentClassType::raw_default_value_str;

		// Return when modify/write action may proceed; throw an exception on (non-recovered) error. `new_value` MAY have been adjusted by this modify handler. The modify handler is not supposed to modify any read/write/modify access accounting data. Minor infractions (which resulted in some form of recovery) may be signaled by flagging the parameter state via its fault() API method.
		typedef void ParamOnModifyCFunction(RTP &target, const T old_value, T &new_value, const T default_value, ParamSetBySourceType source_type);

		// Return when validation action passed and modify/write may proceed; throw an exception on (non-recovered) error. `new_value` MAY have been adjusted by this validation handler. The validation handler is not supposed to modify any read/write/modify access accounting data. Minor infractions (which resulted in some form of recovery) may be signaled by flagging the parameter state via its fault() API method.
		typedef void ParamOnValidateCFunction(RTP &target, const T old_value, T &new_value, const T default_value, ParamSetBySourceType source_type);

		// Return when the parse action (parsing `source_value_str` starting at offset `pos`) completed successfully or required only minor recovery; throw an exception on (non-recovered) error.
		// `new_value` will contain the parsed value produced by this parse handler, while `pos` will have been moved to the end of the parsed content.
		// The string parse handler is not supposed to modify any read/write/modify access accounting data.
		// Minor infractions (which resulted in some form of recovery) may be signaled by flagging the parameter state via its fault() API method.
		typedef void ParamOnParseCFunction(RTP& target, T& new_value, const std::string &source_value_str, unsigned int &pos, ParamSetBySourceType source_type);

		// Return the formatted string value, depending on the formatting purpose. The format handler is not supposed to modify any read/write/modify access accounting data.
		// This formatting action is supposed to always succeed or fail fatally (e.g. out of heap memory) by throwing an exception.
		// The formatter implementation is not supposed to signal any errors via the fault() API method.
		typedef std::string ParamOnFormatCFunction(const RTP &source, const T value, const T default_value, ValueFetchPurpose purpose);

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

		SmallValueTypedParam(const RTP &o) = delete;
		SmallValueTypedParam(RTP &&o) = delete;
		SmallValueTypedParam(const RTP &&o) = delete;

		RTP &operator=(const RTP &other) = delete;
		RTP &operator=(RTP &&other) = delete;
		RTP &operator=(const RTP &&other) = delete;


		// -----------------------------------------------------------------------------------------

		using ParentClassType::value_str;

		// generic:
		using ParentClassType::set_value;

		// return void instead of Param-based return type as we don't accept any copy/move constructors either!
		using ParentClassType::operator=;

	// -------------------------- dedicated constructors, copy, move constructors, operator= ---------------------------
		
	public:
		MK_CONSTRUCTORS(SmallValueTypedParam, const char *value);
		MK_CONSTRUCTORS(SmallValueTypedParam, T value);
		MK_EXPLICIT_CONSTRUCTORS(SmallValueTypedParam, T *value);

		operator T() const noexcept;
		//operator const T&() const noexcept;  //--> including this one will result in compiler errors about "ambiguous conversion"
		//operator const T *() const;

		void operator=(const T value) {
			set_value(value, PARAM_VALUE_IS_SET_BY_ASSIGN, nullptr);
		}
		//void operator=(const T &value);      //--> including this one will result in compiler errors about "operator= is ambiguous"
		//void operator=(const T *value);

		const T operator () (void) const noexcept;

#if defined(CLI11_VERSION)
		virtual CLI::callback_t as_CLI11_lambda() noexcept override {
			return [this](CLI::results_t res) {
				if (res.size() != 1)
					return false;
#if 0
				T v;
				bool worked = CLI::detail::lexical_cast(res[0], v);
				if (worked) {
					return this->set_value(v, PARAM_VALUE_IS_SET_BY_COMMANDLINE);
				}
				return worked;
#else
				return this->set_value(res[0], PARAM_VALUE_IS_SET_BY_COMMANDLINE);
#endif
			};
		}
#endif

		using ParentClassType::operator const std::string &;
		//virtual const char* c_str() const override;
		virtual std::string str() const override;

		virtual bool empty() const noexcept override;

		bool set_raw_value(const T v, SOURCE_REF);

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

		T value() const noexcept;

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
#if 0
			const char *delim = "Param({";
			for (const auto& name : names_) {
				out = std::format_to(std::move(out), "{}\"{}\"", std::exchange(delim, ", "), name);
			}
			return std::format_to(std::move(out), "}})");
#else
			return std::format_to(std::move(out), "{}: {}", this->name_str(), value());
#endif
		}

		static const TheEventHandlers getTheDefaultEventHandlers();

	protected:
		TheEventHandlers event_;

	protected:
		T value_;
		T default_;

		//using value_ = Param::b_value_;
		//using default_ = Param::b_default_;

		//std::vector<HistoryRecord> *history_;

		// Assistant assistant_;   --> use one instance for all instances; if you want more sophistication, replace the default `on_format_f_` instead.
	};

	// --------------------------------------------------------------------------------------------------

	// remove the macros to help set up the member prototypes

#include <parameters/sourceref_defend.h>

} // namespace 

#endif
