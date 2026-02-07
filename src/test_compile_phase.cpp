
#include <parameters/parameters.h>
//#include <parameters/parameter_classes.h>
//#include <parameters/parameter_sets.h>
//#include <parameters/utilities.h>
//#include <parameters/configreader.h>
//#include <parameters/reportwriter.h>
//#include <parameters/HelperMacros.hpp>
//#include <parameters/CString.hpp>
//#include <parameters/stdioconfigreader.h>
//#include <parameters/stdioreportwriter.h>
//#include <parameters/stringconfigreader.h>
//#include <parameters/stringreportwriter.h>

//#include "internal_helpers.hpp"
//#include "logchannel_helpers.hpp"
//#include "os_platform_helpers.hpp"

#include "internal_helpers.hpp"
#include "logchannel_helpers.hpp"
#include "os_platform_helpers.hpp"

#include <iostream>
#include <format>
#include <cassert>

#define TEST_COMPILE_FAIL__DO(stmt)			stmt
#if 01
#define TEST_COMPILE_FAIL__DONT(stmt)		/**/
#else
#define TEST_COMPILE_FAIL__DONT(stmt)		stmt
#endif

#define TEST_COMPILE_FAIL_T_0				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_1				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_2				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_3				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_4				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_5				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_6				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_7				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_8				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_9				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_10				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_11				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_12				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_13				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_14				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_15				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_16				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_17				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_18				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_19				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_20				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_21				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_22				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_23				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_24				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_25				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_26				TEST_COMPILE_FAIL__DO
#define TEST_COMPILE_FAIL_T_27				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_28				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_29				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_30				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_31				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_32				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_33				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_34				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_35				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_36				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_37				TEST_COMPILE_FAIL__DONT
#define TEST_COMPILE_FAIL_T_38				TEST_COMPILE_FAIL__DONT

#define TEST_COMPILE_FAIL_SEL(id)			TEST_COMPILE_FAIL_T_##id

#define TEST_COMPILE_FAIL_C(id, stmt)		TEST_COMPILE_FAIL_SEL(id)(stmt)

#define TEST_COMPILE_FAIL(stmt)		TEST_COMPILE_FAIL_C(__COUNTER__, stmt)


namespace parameters {

	static ParamsVector &ParamsManager(void) {
		static ParamsVector global_params("activity-callbacks"); // static auto-inits at startup
		return global_params;
	}

	static ParamsVector &TheOtherParamsManager(void) {
		static ParamsVector global_params("blargh"); // static auto-inits at startup
		return global_params;
	}


	// declare a parameter instance (variable) and hook it up to the global set:
	static BoolParam a(false, "a", "example variable `a`");


	static void dummy(void) {
		BoolParam::TheEventHandlers evt_handlers_4_bool{
			.on_modify_f = [](BoolParam &target, const bool old_value, bool &new_value, const bool default_value) {
				std::cout << std::format("\nevent: modifying parameter: {}\n", target.name_str());
				new_value = old_value;
			},
			.on_validate_f = [](BoolParam &target, const bool old_value, bool &new_value, const bool default_value) {
				std::cout << std::format("\nevent: validating new value for parameter: {} :: old:{} --> new:{} / default:{}\n", target.name_str(), old_value, new_value, default_value);
				new_value = old_value;
			},
			.on_parse_f = [](BoolParam& target, bool& new_value, const std::string &source_value_str, unsigned int &pos) {
				std::cout << std::format("\nevent: parsing input string for parameter: {} :: {}\n", target.name_str(), source_value_str);
			},
			.on_format_f = [](const BoolParam &source, const bool value, const bool default_value, ValueFetchPurpose purpose) -> std::string {
				std::cout << std::format("\nevent: formatting parameter to string: {} = {}\n", source.name_str(), value);
				return std::format("custom: {}", value);
			},
		};

		BoolParam flag1(false, "f1", "bla bla bla bla", ParamsManager(), evt_handlers_4_bool);
		IntParam flag2(999, "f2", "bla bla bla bla", ParamsManager());
		FloatParam flag2f(3.14, "f2f", "bla bla bla bla", ParamsManager());
		StringParam flag3("bugger", "f3", "bla bla bla bla", ParamsManager());

		struct TTT { int xyz; } ttt{0};

		flag1 = true;
		// error C2280: 'void parameters::SmallValueTypedParam<bool,parameters::BasicValueParamParseAssistant,parameters::BOOL_PARAM>::operator =<const char*>(const V)': attempting to reference a deleted function
		TEST_COMPILE_FAIL_C(0, flag1 = "Y");
		TEST_COMPILE_FAIL_C(1, flag1 = 1);
		TEST_COMPILE_FAIL_C(2, flag1 = 1.0f);
		TEST_COMPILE_FAIL_C(3, flag1 = ttt);
		flag2 = 7;
		TEST_COMPILE_FAIL_C(4, flag2 = 8.0f);
		TEST_COMPILE_FAIL_C(5, flag2 = true);
		TEST_COMPILE_FAIL_C(6, flag2 = "9");
		TEST_COMPILE_FAIL_C(7, flag2 = ttt);
		flag2f = 1.0f;
		TEST_COMPILE_FAIL_C(8, flag2f = 3.0);
		TEST_COMPILE_FAIL_C(9, flag2f = 7);
		TEST_COMPILE_FAIL_C(10, flag2f = true);
		TEST_COMPILE_FAIL_C(11, flag2f = "13.0");
		TEST_COMPILE_FAIL_C(12, flag2f = ttt);
		flag3 = "ya";
		TEST_COMPILE_FAIL_C(13, flag3 = 7);
		TEST_COMPILE_FAIL_C(14, flag3 = 2.1f);
		TEST_COMPILE_FAIL_C(15, flag3 = true);
		TEST_COMPILE_FAIL_C(16, flag3 = ttt);

		TEST_COMPILE_FAIL_C(17, flag1 = nullptr);
		flag1 = bool(0);
		TEST_COMPILE_FAIL_C(18, flag1 = 0);
		TEST_COMPILE_FAIL_C(19, flag2 = nullptr);
		flag2 = int(0);
		flag2 = 0;
		TEST_COMPILE_FAIL_C(20, flag2f = nullptr);
		flag2f = float(0);
		TEST_COMPILE_FAIL_C(21, flag2f = 0);
		flag2f = 0.0f;
		TEST_COMPILE_FAIL_C(22, flag3 = nullptr);
		TEST_COMPILE_FAIL_C(23, flag3 = 0);
		flag3 = "";
		flag3 = (const char *)nullptr;

#if 0
		flag2.parse_value("1234");
		flag2.set_value("1234");
		flag2.set_value(1234);
		flag2.set_value(12.34f);
#endif

		flag3 = "default";

		std::cout << std::format("\n\nParameter values:\n\n  flag1 = {}\n  flag2 = {}\n  flag3 = \"{}\"\n\n", flag1.value(), flag2.value(), flag3.value());

		// and when the programmer forgot to use '.value()' to obtain the parameter VALUE for printing via std::format you get this:
		//std::cout << std::format("\n\n... and raw std::format of those gets you:\n\n  {}\n  {}\n  {}\n\n", flag1, flag2, flag3);

		BoolSetParam flag4({false, false, true, false, false, true}, "f1", "bla bla bla bla", ParamsManager());
		IntSetParam flag5({999, 666, 42, -555, 0, 7, 11, INT_MIN, INT_MAX, 3333}, "f2", "bla bla bla bla", ParamsManager());
		StringSetParam flag6({"bugger", "rats", "bar", "foo", "", "millenium shrimp!"}, "f3", "bla bla bla bla", ParamsManager());

		flag5.parse_value("1234, 7, -55, 0, +123456789");

		flag4 = decltype(flag4.value()){true, true, true, false, false, false};
		flag5 = decltype(flag5.value()){1234, 7, -55, 0, +123456789};
		flag6 = decltype(flag6.value()){"default", "bagger", "woo", "fut"};

		flag4.set_raw_value(std::initializer_list<bool>{true, true, true, false, false, false});
		flag5.set_raw_value(std::initializer_list<int>{1234, 7, -55, 0, +123456789});
		flag6.set_raw_value(std::initializer_list<std::string>{"default", "bagger", "woo", "fut"});

		flag4.set_raw_value({true, true, true, false, false, false});
		flag5.set_raw_value({1234, 7, -55, 0, +123456789});
		flag6.set_raw_value({"default", "bagger", "woo", "fut"});

		flag4 = BoolSetParam::initializer_list{true, true, true, false, false, false};
		flag5 = IntSetParam::initializer_list{1234, 7, -55, 0, +123456789};
		flag6 = StringSetParam::initializer_list{"default", "bagger", "woo", "fut"};

		flag4 = {true, true, true, false, false, false};
		flag5 = {1234, 7, -55, 0, +123456789};
		flag6 = {"default", "bagger", "woo", "fut"};

		/*
		* As can be seen from the lines which produce compiler errors AND WHICH ONES DON'T
		* the vector parameter types are less typesafe: initializerlists of int will be
		* readily converted to booleans, etc. by the C++ compiler, at least in many cases.
		*
		* All the lines below were *supposed* to error out at compile-time, but no such luck...
		*/

		// these should produce BOTH error & warning:
		// - error C2398: Element '1': conversion from 'int' to 'bool' requires a narrowing conversion
		// - warning C4800: Implicit conversion from 'const char *' to bool. Possible information loss
		TEST_COMPILE_FAIL_C(24, flag4.set_raw_value({1234, 7, -55, 0, +123456789}) );
		TEST_COMPILE_FAIL_C(25, flag4.set_raw_value({"default", "bagger", "woo", "fut"}) );

// THIS ONE PASSES:
		TEST_COMPILE_FAIL_C(26, flag5.set_raw_value({true, true, true, false, false, false}) );
		// error C2665: 'parameters::VectorTypedParam<int,parameters::BasicVectorParamParseAssistant,parameters::INT_SET_PARAM>::set_raw_value': no overloaded function could convert all the argument types
		TEST_COMPILE_FAIL_C(27, flag5.set_raw_value({"default", "bagger", "woo", "fut"}) );

		// error C2665: 'parameters::VectorTypedParam<std::string,parameters::BasicVectorParamParseAssistant,parameters::STRING_SET_PARAM>::set_raw_value': no overloaded function could convert all the argument types
		//				could be 'bool parameters::VectorTypedParam<std::string,parameters::BasicVectorParamParseAssistant,parameters::STRING_SET_PARAM>::set_raw_value(const std::initializer_list<_Ty> &)'
		//              with [ _Ty=std::string ]
		//              'bool parameters::VectorTypedParam<std::string,parameters::BasicVectorParamParseAssistant,parameters::STRING_SET_PARAM>::set_raw_value(const std::initializer_list<_Ty> &)': cannot convert
		//              argument 1 from 'initializer list' to 'const std::initializer_list<_Ty> &' with [ _Ty=std::string ]
		//              Reason: cannot convert from 'initializer list' to 'const std::initializer_list<_Ty>' with [ _Ty=std::string ]
		TEST_COMPILE_FAIL_C(28, flag6.set_raw_value({true, true, true, false, false, false}) );
		// ditto for this one:
		TEST_COMPILE_FAIL_C(29, flag6.set_raw_value({1234, 7, -55, 0, +123456789}) );

		/* --- end of compiler errors' producing vector set up statements --- */

		// Q: use the vector parameters as if these were regular vectors?
		// A: see the notes and #if0..#endif decommissioned facade APIs in parameter_class_vector_base.h:
		//    this code approach MAY LOOK NICE, but introduces a *hidden cost* of O(N) full vector copies
		//    for the N write/assignment statements below!
		//    Ouch! Pain!
		//
		//    So we suggest the 'slightly convoluted' O(1) vector copy overhead code demonstrated further
		//    below...

#if defined(STRONGLY_DISCOURAGED_PARAM_VECTOR_FACDE_CODE)

		flag4[2] = false;
		flag5[1] = 9;
		flag6[2] = "blub";

		bool v1 = flag4[2];
		bool v2 = flag4.at(2);
		int v3 = flag5[1];
		int v4 = flag5.at(1);
		std::string v5 = flag6[2];
		std::string v6 = flag6.at(2);

#endif

		// get() is an alias for value(), and will return a const-reference to the vector stored inside the parameter:
		const std::vector<bool>& vec4 = flag4;
		const std::vector<int>& vec5 = flag5;
		const std::vector<std::string>& vec6 = flag6;

		const std::vector<bool>& vec7 = flag4.get();
		const std::vector<int>& vec8 = flag5.get();
		const std::vector<std::string>& vec9 = flag6.get();

		const std::vector<bool>& vec10 = flag4.value();
		const std::vector<int>& vec11 = flag5.value();
		const std::vector<std::string>& vec12 = flag6.value();

		// consequently, assignments to NON-CONST reference types MUST fail:

		TEST_COMPILE_FAIL_C(30, std::vector<bool>& vec13 = flag4);
		TEST_COMPILE_FAIL_C(31, std::vector<int>& vec14 = flag5);
		TEST_COMPILE_FAIL_C(32, std::vector<std::string>& vec15 = flag6);

		TEST_COMPILE_FAIL_C(33, std::vector<bool>& vec16 = flag4.get());
		TEST_COMPILE_FAIL_C(34, std::vector<int>& vec17 = flag5.get());
		TEST_COMPILE_FAIL_C(35, std::vector<std::string>& vec18 = flag6.get());

		TEST_COMPILE_FAIL_C(36, std::vector<bool>& vec19 = flag4.value());
		TEST_COMPILE_FAIL_C(37, std::vector<int>& vec20 = flag5.value());
		TEST_COMPILE_FAIL_C(38, std::vector<std::string>& vec21 = flag6.value());

		// consequently, assignments to NON-CONST reference types MUST fail:

		std::vector<bool> vec23 = flag4;
		std::vector<int> vec24 = flag5;
		std::vector<std::string> vec25 = flag6;

		std::vector<bool> vec26 = flag4.get();
		std::vector<int> vec27 = flag5.get();
		std::vector<std::string> vec28 = flag6.get();

		std::vector<bool> vec29 = flag4.value();
		std::vector<int> vec30 = flag5.value();
		std::vector<std::string> vec31 = flag6.value();


		std::cout << std::format("\n\nParameter values:\n\n  flag4 = {}\n  flag5 = {}\n  flag6 = \"{}\"\n\n", flag4.value(), flag5.value(), flag6.value());


		std::cout << std::format("\n\n... and then the globals:\n\n  a --> {}\n        {}  /  {}  /  {}\n\n", a.str(), a(), std::string(a ? "true" : "false"), a.value_str(ValueFetchPurpose::VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY));
	}

} // namespace 

