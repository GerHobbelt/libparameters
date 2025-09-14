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


namespace parameters {

	class Param;
	class ParamsVector;
	class ParamsVectorSet;

	// The value types supported by the Param class hierarchy. These identifiers can be bitwise-OR-ed
	// to form a primitive selection/filter mask, as used in the `find()` functions and elsewhere.
	enum ParamType : uint16_t {
		UNKNOWN_PARAM = 0,

		BOOL_PARAM =        0x0001,
		INT_PARAM =         0x0002,            // generic signed integer
		INT8_PARAM =        0x0003,
		UINT8_PARAM =       0x0004,
		INT16_PARAM =       0x0005,
		UINT16_PARAM =      0x0006,
		INT32_PARAM =       0x0007,
		UINT32_PARAM =      0x0008,
		INT64_PARAM =       0x0009,
		UINT64_PARAM =      0x000A,
		FLOAT_PARAM =       0x000B,
		DOUBLE_PARAM =      0x000C,
		STRING_PARAM =      0x000D,
		CUSTOM_PARAM =      0x000E, // a yet-unspecified type: provided as an advanced-use generic parameter value storage container for when the other, basic, value types do not suffice in userland code. The tesseract core does not employ this value type anywhere: we do have compound paramater values, mostly sets of file paths, but those are encoded as *string* value in their parameter value.

		VECTOR_PARAM =      0x1000, // any vector type.

		INT_SET_PARAM =     INT_PARAM | VECTOR_PARAM,
		BOOL_SET_PARAM =    BOOL_PARAM | VECTOR_PARAM,
		DOUBLE_SET_PARAM =  DOUBLE_PARAM | VECTOR_PARAM,
		FLOAT_SET_PARAM =   FLOAT_PARAM | VECTOR_PARAM,
		STRING_SET_PARAM =  STRING_PARAM | VECTOR_PARAM,
		CUSTOM_SET_PARAM =  CUSTOM_PARAM | VECTOR_PARAM, // a yet-unspecified vector type.

		ANY_TYPE_PARAM =    0xFFFF, // catch-all identifier for the selection/filter functions: there this is used to match *any and all* parameter value types encountered.
	};
	DECL_FMT_FORMAT_PARAMENUMTYPE(ParamType);

	std::string format_as(ParamType t);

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
	DECL_FMT_FORMAT_PARAMENUMTYPE(ParamSetBySourceType);

	std::string format_as(ParamSetBySourceType t);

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
		ParamSetBySourceType set_mode : 4      {PARAM_VALUE_IS_DEFAULT};

		static constexpr const unsigned int PARAM_REPORT_SECTION_INIT_PHASE   = 0;      // reserved for those Params which are only to be set & used in the initialization / setup phase of the module using them.
		static constexpr const unsigned int PARAM_REPORT_SECTION_REGULAR      = 1;
		static constexpr const unsigned int PARAM_REPORT_SECTION_EXPERIMENTAL = 2;
		static constexpr const unsigned int PARAM_REPORT_SECTION_OTHER        = 3;

		uint8_t report_section : 2             {PARAM_REPORT_SECTION_REGULAR};
		//uint8_t report_subsection : (16 - 5 - 4 - 2)  {0}; --> moved to the end of the struct to help compilers pack this whole ordeal in 2 bytes.

		bool debug : 1                         {false};
		bool set : 1                           {false};
		bool set_to_non_default_value : 1      {false};
		bool locked : 1                        {false};
		bool error : 1                         {false};	// signals a parse error occurred when the Param value was set (usually by way of a string value)

		uint8_t report_subsection : (16 - 5 - 4 - 2)  {0}; // we don't expect a lot of report sections iff you want a legible PAram usage report, but, heck, someone can, if they like (or have *lots* of Params...
	}) ParamState;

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
