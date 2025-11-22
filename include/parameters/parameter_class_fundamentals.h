/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_CLASSES_FUNDAMENTALS_H_
#define _LIB_PARAMS_CLASSES_FUNDAMENTALS_H_

#include <parameters/fmt-support.h>
#include <cstdint>
#include <string>
#include <vector>
#include <functional>
#include <utility>
#include <stdexcept>


namespace parameters {

	class Param;
	class ParamsVector;
	class ParamsVectorSet;

	// The value types supported by the Param class hierarchy. These identifiers can be bitwise-OR-ed
	// to form a primitive selection/filter mask, as used in the `find()` functions and elsewhere.
	enum ParamType : uint16_t {
		UNKNOWN_PARAM = 0,

		// categories (identified by individual bits to make FIND() filter masks easy to implement: just mask the categories by bitmasking):
		CUSTOM_CATEGORY_PARAM =      0x1000, // any class type that's not a boolean, integer, floating point or string type, nor a vector of any of these: provided as an advanced-use generic parameter value storage container for when the other, basic, value types do not suffice in userland code. The tesseract core does not employ this value type anywhere: we do have compound parameter values, mostly sets of file paths, but those are encoded as *string* value in their parameter value.
		BOOL_CATEGORY_PARAM =        0x2000,
		INT_CATEGORY_PARAM =         0x3000, // any integer type.
		STRING_CATEGORY_PARAM =      0x4000, // any string type (we currently only support one: std::string).
		IEEE754_FP_CATEGORY_PARAM =  0x5000, // any floating point type.
		VECTOR_CATEGORY_PARAM =      0x8000, // any vector type.

		// individual specializations; when the "specialization" equals the generic category, then the offset is ONE(1)
		// for offset ZERO(0) denotes 'unknown'/'category-only' in filter mask expressions,
		// e.g. BOOL_PARAM is both a category (in the sense of its use as a filter search mask) and the only known type ("specialization"):
		// a C++ `bool` type -- which we, of course, can also *specifically* search for...
		// IFF there were more boolean-category parameter types, all of these would be dug up when you apply the
		// BOOL_CATEGORY_PARAM *category-only* mask.
		//
		// (See below for more examples and an important corolary note!)
		//
		// Hence `INT_PARAM` is the category INTEGER and the SPECIALIZATION C++ `int`.
		// For more integer specializations, see the next bunch (and note their 'offset' start with +1):
		INT_PARAM =         0x0001 | INT_CATEGORY_PARAM,
		INT8_PARAM =        0x0002 | INT_CATEGORY_PARAM,
		UINT8_PARAM =       0x0003 | INT_CATEGORY_PARAM,
		INT16_PARAM =       0x0004 | INT_CATEGORY_PARAM,
		UINT16_PARAM =      0x0005 | INT_CATEGORY_PARAM,
		INT32_PARAM =       0x0006 | INT_CATEGORY_PARAM,
		UINT32_PARAM =      0x0007 | INT_CATEGORY_PARAM,
		INT64_PARAM =       0x0008 | INT_CATEGORY_PARAM,
		UINT64_PARAM =      0x0009 | INT_CATEGORY_PARAM,

		FLOAT_PARAM =       0x0001 | IEEE754_FP_CATEGORY_PARAM,
		DOUBLE_PARAM =      0x0002 | IEEE754_FP_CATEGORY_PARAM,

		BOOL_PARAM =        0x0001 | BOOL_CATEGORY_PARAM,

		STRING_PARAM =      0x0001 | STRING_CATEGORY_PARAM,

		// the *first* custom type parameter your userland code might wish to introduce. Count up from here, or better yet: use the `CustomParamTypeId(offset)` API provided below.
		CUSTOM_PARAM_1 =    0x0001 | CUSTOM_CATEGORY_PARAM,

		INT_SET_PARAM =     INT_PARAM | VECTOR_CATEGORY_PARAM,
		BOOL_SET_PARAM =    BOOL_PARAM | VECTOR_CATEGORY_PARAM,
		DOUBLE_SET_PARAM =  DOUBLE_PARAM | VECTOR_CATEGORY_PARAM,
		FLOAT_SET_PARAM =   FLOAT_PARAM | VECTOR_CATEGORY_PARAM,
		STRING_SET_PARAM =  STRING_PARAM | VECTOR_CATEGORY_PARAM,
		CUSTOM_SET_PARAM_1 =  CUSTOM_PARAM_1 | VECTOR_CATEGORY_PARAM, // a yet-unspecified vector type.

		// catch-all identifier for the selection/filter functions: there this is used to match *any and all* parameter value types encountered.
		ANY_TYPE_PARAM =    0xFFFF,

		// catch-all identifier for the selection/filter functions: there this is used to match *any* (supported) parameter category.
		// Use this as a starting point to construct other cetegory-oriented filter masks, e.g. `Find(..., ANY_PARAM_CATEGORY & ~CUSTOM_PARAM)`
		// tells us to deliver all known parameters which are **not** any sort of 'custom category' type, hence we accept all booleans, integers,
		// floating point and string type parameters, but nothing else.
		//
		// NOTE: as a corolary of the above bit of filter logic, it mimplies that expressions such as `Find(..., ANY_PARAM_CATEGORY & ~CUSTOM_PARAM)`
		ANY_PARAM_CATEGORY = 0xF000,
	};
	DECL_FMT_FORMAT_PARAMENUMTYPE(ParamType);

	std::string format_as(ParamType t);

	consteval static inline ParamType CustomParamTypeId(unsigned int offset) {
		if (offset < 1) {
			throw std::invalid_argument("custom type offset must be +1 or higher");
		}
		else if (offset >= 0x0400) {
			throw std::invalid_argument("custom type offset must be less than 0x0400 for it must not clash with the category-identifying ParamTypes...");
		}

		auto c = static_cast<uint16_t>(ParamType::CUSTOM_CATEGORY_PARAM);
		return static_cast<ParamType>(c + offset);
	}

#if 0   // obsoleted; use the parameter event history/stack instead.

	// Identifiers used to indicate the *origin* of the current parameter value. Used for reporting/diagnostic purposes. Do not treat these
	// as gospel; these are often assigned under limited/reduced information conditions, so they merely serve as report *hints*.
	enum ParamSetBySourceType : uint8_t {
		PARAM_VALUE_IS_DEFAULT = 0,

		PARAM_VALUE_IS_RESET,
		PARAM_VALUE_IS_SET_BY_PRESET,          // 'indirect' write: a tesseract 'preset' parameter set was invoked and that one set this one as part of the action.
		PARAM_VALUE_IS_SET_BY_CONFIGFILE,      // 'explicit' write by loading and processing a config file.
		PARAM_VALUE_IS_SET_BY_COMMANDLINE,     // 'explicit' write by the (external) command line parser.
		PARAM_VALUE_IS_SET_BY_ASSIGN,		   // 'indirect' write: value is copied over from elsewhere via operator=.
		PARAM_VALUE_IS_SET_BY_PARAM,           // 'indirect' write: other Param's OnChange code set the param value, whatever it is now.
		PARAM_VALUE_IS_SET_BY_APPLICATION,     // 'explicit' write: user / application code set the param value, whatever it is now.
		PARAM_VALUE_IS_SET_BY_CORE_RUN,        // 'explicit' write by the running application core: before proceding with the next step the run-time adjusts this one, e.g. (incrementing) page number while processing a multi-page OCR run.
		PARAM_VALUE_IS_SET_BY_SNAPSHOT_REWIND, // 'explicit' write: parameter snapshot was rewound to a given snapshot/value.
	};

#endif

	enum ValueFetchPurpose : uint8_t {
		// Fetches the (raw, parseble for re-use via set_value() & for storing to serialized text data format files) value of the param as a string and DOES add
		// this access to the read counter tally. This is useful, f.e., when printing 'init'
		// (only-settable-before-first-use) parameters to config file, independent
		// from the actual work process.
		//
		// We DO count this read access as this method is for *semi-regular access* purposes and we DO
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		VALSTR_PURPOSE_DATA_4_USE, // value_str(0)

		// Fetches the (raw, parseble for re-use via set_value()) value of the param as a string and does not add
		// this access to the read counter tally. This is useful, f.e., when checking 
		// parameters' values before deciding to modify them via a CLI, UI interface or config file (re)load.
		//
		// We do not count this read access as this method is for *validation/comparison* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		VALSTR_PURPOSE_RAW_DATA_4_INSPECT, // raw_value_str()

		// Fetches the (formatted for print/display) value of the param as a string and does not add
		// this access to the read counter tally. This is useful, f.e., when printing 'init'
		// (only-settable-before-first-use) parameters to config file or log file, independent
		// from the actual work process.
		//
		// We do not count this read access as this method is for *display* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY, // formatted_value_str()

		// Fetches the (raw, parseble for re-use via set_value()) default value of the param as a string and does not add
		// this access to the read counter tally. This is useful, f.e., when checking
		// parameters' values before deciding to modify them via a CLI, UI interface or config file (re)load.
		//
		// We do not count this read access as this method is for *validation/comparison* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		VALSTR_PURPOSE_RAW_DEFAULT_DATA_4_INSPECT,

		// Fetches the (formatted for print/display) default value of the param as a string and does not add
		// this access to the read counter tally. This is useful, f.e., when printing 'init'
		// (only-settable-before-first-use) parameters to config file or log file, independent
		// from the actual work process.
		//
		// We do not count this read access as this method is for *display* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		VALSTR_PURPOSE_DEFAULT_DATA_FORMATTED_4_DISPLAY, // formatted_default_value_str()

		// Return string representing the type of the parameter value, e.g. "integer"
		//
		// We do not count this read access as this method is for *print/write-to-file* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		VALSTR_PURPOSE_TYPE_INFO_4_INSPECT, // raw_value_type_str()

		// Return string representing the type of the parameter value, e.g. "integer"
		//
		// We do not count this read access as this method is for *display* purposes only and we do not
		// wish to tally those together with the actual work code accessing this parameter through
		// the other functions: set_value() and assignment operators.
		VALSTR_PURPOSE_TYPE_INFO_4_DISPLAY, // value_type_str()
	};
	DECL_FMT_FORMAT_PARAMENUMTYPE(ValueFetchPurpose);

	std::string format_as(ValueFetchPurpose t);

	// --------------------------------------------------------------------------------------------------

#ifdef _MSC_VER
#define PACK( __Declaration__ )		\
	__pragma( pack(push, 1) )		\
	__Declaration__					\
	__pragma( pack(pop))
#else // __GNUC__, clang
#define PACK( __Declaration__ )		\
	__Declaration__					\
	__attribute__((__packed__))
#endif

	typedef PACK( struct ParamState {
		static constexpr const unsigned int PARAM_REPORT_SECTION_INIT_PHASE   = 0;      // reserved for those Params which are only to be set & used in the initialization / setup phase of the module using them.
		static constexpr const unsigned int PARAM_REPORT_SECTION_REGULAR      = 1;
		static constexpr const unsigned int PARAM_REPORT_SECTION_EXPERIMENTAL = 2;
		static constexpr const unsigned int PARAM_REPORT_SECTION_OTHER        = 3;

		uint8_t report_section : 3             {PARAM_REPORT_SECTION_REGULAR};
		//uint8_t report_subsection : (16 - 5 - 4 - 2)  {0}; --> moved to the end of the struct to help compilers pack this whole ordeal in 2 bytes.

		bool debug : 1                         {false};
		bool set : 1                           {false};
		bool set_to_non_default_value : 1      {false};
		bool locked : 1                        {false};
		bool error : 1                         {false};	// signals a parse error occurred when the Param value was set (usually by way of a string value)
	}) ParamState;

	// --------------------------------------------------------------------------------------------------

	template <typename T>
	struct Result {
		T *variable_ptr				{nullptr};
	protected:
		const char *error_str		{nullptr};
		bool error_allocated        {false};

		static constexpr const char *generic_error_message(void) {
			return "unidentified/generic failure in parameter Result<T> response.";
		}

		Result() = delete;

	public:
		Result(T *v) :
			variable_ptr(v),
			error_str(nullptr),
			error_allocated(false)
		{}
		Result(const char *error) :
			error_str(error != nullptr ? strdup(error) : generic_error_message()),
			error_allocated(error != nullptr),
			variable_ptr(nullptr)
		{}
		Result(const std::string &error) :
			error_str(!error.empty() ? strdup(error.c_str()) : generic_error_message()),
			error_allocated(!error.empty()),
			variable_ptr(nullptr)
		{}

		~Result() {
			if (error_allocated) {
				free((void *)error_str);
			}
		}

		std::string error_msg(void) const {
			if (variable_ptr != nullptr) {
				return ""; // success!
			}
			if (error_str) {
				return error_str;
			}
			return generic_error_message();
		}

		void throw_on_error(void) const {
			if (variable_ptr == nullptr) {
				throw std::invalid_argument(error_msg());
			}
		}

		T* value_or_throw_on_error(void) const {
			if (variable_ptr != nullptr) {
				return variable_ptr;
			}
			throw std::invalid_argument(error_msg());
		}
	};

	// --------------------------------------------------------------------------------------------------

	// Readability helper types: reference and pointer to `Param` base class.
	typedef Param & ParamRef;
	typedef Param * ParamPtr;

	typedef void *ParamVoidPtrDataType;

	using statistics_uint_t = uint16_t;

	struct ParamArbitraryOtherType {
		void *data_ptr;
		size_t data_size;
		size_t extra_size;
		void *extra_ptr;
	};

	typedef std::vector<std::string> ParamStringSetType;
	typedef std::vector<int32_t> ParamIntSetType;
	typedef std::vector<bool> ParamBoolSetType;
	typedef std::vector<double> ParamDoubleSetType;

	// --- section setting up various C++ template constraint helpers ---
	//
	// These assist C++ authors to produce viable template instances. 

#if defined(__cpp_concepts)

#if 0

	template<class T>struct tag_t {};
	template<class T>constexpr tag_t<T> tag{};
	namespace detect_string {
		template<class T, class...Ts>
		constexpr bool is_stringlike(tag_t<T>, Ts&&...) { return false; }
		template<class T, class A>
		constexpr bool is_stringlike(tag_t<std::basic_string<T, A>>) { return true; }
		template<class T>
		constexpr bool detect = is_stringlike(tag<T>); // enable ADL extension
	}
	namespace detect_character {
		template<class T, class...Ts>
		constexpr bool is_charlike(tag_t<T>, Ts&&...) { return false; }
		constexpr bool is_charlike(tag_t<char>) { return true; }
		constexpr bool is_charlike(tag_t<wchar_t>) { return true; }
		// ETC
		template<class T>
		constexpr bool detect = is_charlike(tag<T>); // enable ADL extension
	}

#endif

	// as per https://stackoverflow.com/questions/874298/how-do-you-constrain-a-template-to-only-accept-certain-types
	template<typename T>
	concept ParamAcceptableValueType = std::is_integral<T>::value
		//|| std::is_base_of<bool, T>::value 
		|| std::is_floating_point<T>::value
		// || std::is_base_of<char*, T>::value  // fails as per https://stackoverflow.com/questions/23986784/why-is-base-of-fails-when-both-are-just-plain-char-type
		// || std::is_same<char*, T>::value
		// || std::is_same<const char*, T>::value
		//|| std::is_nothrow_convertible<char*, T>::value
		//|| std::is_nothrow_convertible<const char*, T>::value
		|| std::is_nothrow_convertible<bool, T>::value
		|| std::is_nothrow_convertible<double, T>::value
		|| std::is_nothrow_convertible<int32_t, T>::value
		//|| std::is_base_of<std::string, T>::value
		;

	template <typename T>
	concept ParamAcceptableOtherType = !ParamAcceptableValueType<T>;

	static_assert(ParamAcceptableValueType<int>);
	static_assert(ParamAcceptableValueType<double>);
	static_assert(ParamAcceptableValueType<bool>);
	static_assert(!ParamAcceptableValueType<const char *>);
	static_assert(!ParamAcceptableValueType<char*>);
	static_assert(!ParamAcceptableValueType<const wchar_t *>);
	static_assert(!ParamAcceptableValueType<wchar_t*>);
	static_assert(!ParamAcceptableValueType<std::string>);
	static_assert(!ParamAcceptableValueType<std::string&>);
	static_assert(!ParamAcceptableValueType<std::wstring>);
	static_assert(!ParamAcceptableValueType<std::wstring&>);
	static_assert(ParamAcceptableOtherType<ParamVoidPtrDataType>);
	static_assert(ParamAcceptableOtherType<ParamArbitraryOtherType>);
	static_assert(ParamAcceptableOtherType<ParamStringSetType>);
	static_assert(ParamAcceptableOtherType<ParamIntSetType>);
	static_assert(ParamAcceptableOtherType<ParamBoolSetType>);
	static_assert(ParamAcceptableOtherType<ParamDoubleSetType>);

	template<typename T>
	concept ParamDerivativeType = std::is_base_of<Param, T>::value;

#else

#define ParamAcceptableValueType   class

#define ParamDerivativeType   typename

#endif

	// type trait used to help determine if / filter for Param class-derived instances.
	// 
	// Example use in the Param base class' `decltype(parameter_type<T>::type) & cast_as<T>()` and `decltype(parameter_type<T>::type) * as_ptr<T>()` run-time type-casting methods.

		// class T MUST have member functions type() and is_type_of(), or it'll be rejected.
		// 
		// SFINAE as per https://stackoverflow.com/questions/257288/how-can-you-check-whether-a-templated-class-has-a-member-function
		// https://www.geeksforgeeks.org/cpp/check-if-template-class-has-given-member-function-in-cpp/
		// and https://en.cppreference.com/w/cpp/language/decltype.html
		//decltype(std::declval<T>().type(), std::declval<T>().is_type_of(std::declval<T>().type()), void(), std::declval<T>()) type;

	template<class T>
	struct parameter_type : public std::true_type
	{
		//using value_type = T;
		//using type = T::type();

		using rvalue_type = decltype(std::declval<T>().type(), std::declval<T>().is_type_of(std::declval<T>().type()), void(), std::declval<T>());
	};

	template<class T, class U>
	struct is_parameter_type: std::false_type {};

	template<class T>
	struct is_parameter_type<T, T>: parameter_type<T> {};

	// --- END of section setting up various C++ template constraint helpers ---


	// --------------------------------------------------------------------------------------------------

	// A set (vector) of parameters. While this is named *vector* the internal organization
	// is hash table based to provide fast random-access add / remove / find functionality.
	class ParamsVector;

	// --------------------------------------------------------------------------------------------------

	// an (ad-hoc?) collection of ParamsVector instances.
	class ParamsVectorSet;

} // namespace 

#endif
