/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_CLASSES_VECTOR_BASE_H_
#define _LIB_PARAMS_CLASSES_VECTOR_BASE_H_

#include <parameters/parameter_class_fundamentals.h>
#include <parameters/parameter_class_base.h>
#include <parameters/parameter_class_base_template.h>
#include <parameters/parameter_globals.h>
#include <parameters/fmt-support.h>
#include <cstdint>
#include <string>
#include <vector>
#include <functional>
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

	// Use this one for sets (array/vector) of basic types:
	template <class ElemT, class Assistant>
	class VectorTypedParam: public TypedParamBase<ElemT, Assistant, VectorTypedParam<ElemT, Assistant>> {
		using RTP = VectorTypedParam<ElemT, Assistant>;
		using VecT = std::vector<ElemT>;
		using ParentClassType = TypedParamBase<ElemT, Assistant, VectorTypedParam<ElemT, Assistant>>;

	public:
		virtual ~VectorTypedParam();

		using ValueType = VecT;

		using initializer_list = std::initializer_list<ElemT>;
		
		//using ParentClassType::Param;
		using ParentClassType::string_buffer_view;
		using ParentClassType::formatted_value_str;
		using ParentClassType::raw_value_str;
		using ParentClassType::formatted_default_value_str;
		using ParentClassType::raw_default_value_str;

		// Return when modify/write action may proceed; throw an exception on (non-recovered) error. `new_value` MAY have been adjusted by this modify handler. The modify handler is not supposed to modify any read/write/modify access accounting data. Minor infractions (which resulted in some form of recovery) may be signaled by flagging the parameter state via its fault() API method.
		typedef void ParamOnModifyCFunction(RTP &target, const VecT &old_value, VecT &new_value, const VecT &default_value, ParamSetBySourceType source_type);

		// Return when validation action passed and modify/write may proceed; throw an exception on (non-recovered) error. `new_value` MAY have been adjusted by this validation handler. The validation handler is not supposed to modify any read/write/modify access accounting data. Minor infractions (which resulted in some form of recovery) may be signaled by flagging the parameter state via its fault() API method.
		typedef void ParamOnValidateCFunction(RTP &target, const VecT &old_value, VecT &new_value, const VecT &default_value, ParamSetBySourceType source_type);

		// Return when the parse action (parsing `source_value_str` starting at offset `pos`) completed successfully or required only minor recovery; throw an exception on (non-recovered) error.
		// `new_value` will contain the parsed value produced by this parse handler, while `pos` will have been moved to the end of the parsed content.
		// The string parse handler is not supposed to modify any read/write/modify access accounting data.
		// Minor infractions (which resulted in some form of recovery) may be signaled by flagging the parameter state via its fault() API method.
		typedef void ParamOnParseCFunction(RTP &target, VecT &new_value, const std::string &source_value_str, unsigned int &pos, ParamSetBySourceType source_type);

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

		using ParentClassType::value_str;

		// generic:
		using ParentClassType::set_value;

		// return void instead of Param-based return type as we don't accept any copy/move constructors either!
		using ParentClassType::operator=;

	// -------------------------- dedicated constructors, copy, move constructors, operator= ---------------------------

	public:
		MK_CONSTRUCTORS(VectorTypedParam, const char *value);
		MK_CONSTRUCTORS(VectorTypedParam, const VecT &value);
		MK_EXPLICIT_CONSTRUCTORS(VectorTypedParam, const VecT *value);
		MK_CONSTRUCTORS(VectorTypedParam, const initializer_list& value);

		// operator T() const;
		operator const VecT &() const noexcept;
		operator const VecT *() const noexcept;
		// void operator=(T value);
		void operator=(const VecT &value) {
			set_value(value, PARAM_VALUE_IS_SET_BY_ASSIGN, nullptr);
		}
		void operator=(const VecT *value) {
			set_value(value, PARAM_VALUE_IS_SET_BY_ASSIGN, nullptr);
		}

		const VecT& operator () (void) const noexcept;

#if defined(CLI11_VERSION)
		virtual CLI::callback_t as_CLI11_lambda() noexcept override {
			return [this](CLI::results_t res) {
				if (res.size() < 1)
					return false;
				//this->reset_fault();
				return this->set_value(res, PARAM_VALUE_IS_SET_BY_COMMANDLINE);
				//return !this->fault();
			};
		}
#endif

		using ParentClassType::operator const std::string &;
		//virtual const char* c_str() const override;
		virtual std::string str() const override;

		virtual bool empty() const noexcept override;

		bool set_value(const VecT& v, SOURCE_REF);
		bool set_value(const initializer_list& v, SOURCE_REF);

		template <typename U, typename = std::enable_if_t<!std::is_same_v<VecT, std::vector<std::string>>, U>>
		bool set_value(const std::vector<std::string>& v, SOURCE_REF);

		template <typename U, typename = std::enable_if_t<!std::is_same_v<VecT, std::vector<std::string_view>>, U>>
		bool set_value(const std::vector<std::string_view>& v, SOURCE_REF);

		template <typename U, typename = std::enable_if_t<!std::is_same_v<VecT, std::vector<const char *>>, U>>
		bool set_value(const std::vector<const char *>& v, SOURCE_REF);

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

		static TheEventHandlers getTheDefaultEventHandlers();

	protected:
		TheEventHandlers event_;

	protected:
		VecT value_;
		VecT default_;

		//std::vector<HistoryRecord> *history_;

		// Assistant assistant_;   --> use one instance for all instances; if you want more sophistication, replace the default `on_format_f_` instead.
	};

	// --------------------------------------------------------------------------------------------------

	// remove the macros to help set up the member prototypes

#include <parameters/sourceref_defend.h>

} // namespace 

#endif
