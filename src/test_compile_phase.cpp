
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
		//flag1 = "Y";
		//flag1 = 1;
		//flag1 = 1.0f;
		//flag1 = ttt;
		flag2 = 7;
		//flag2 = 8.0f;
		//flag2 = true;
		//flag2 = "9";
		//flag2 = ttt;
		flag2f = 1.0f;
		//flag2f = 3.0;
//		flag2f = 7;
		//flag2f = true;
		//flag2f = "13.0";
		//flag2f = ttt;
		flag3 = "ya";
		//flag3 = 7;
		//flag3 = 2.1f;
		//flag3 = true;
		//flag3 = ttt;

		//flag1 = nullptr;
		flag1 = bool(0);
		//flag1 = 0;
		//flag2 = nullptr;
		flag2 = int(0);
		flag2 = 0;
		//flag2f = nullptr;
		flag2f = float(0);
		//flag2f = 0;
		flag2f = 0.0f;
		//flag3 = nullptr;
		//flag3 = 0;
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

		flag5.set_value("1234, 7, -55, 0, +123456789");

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

		std::cout << std::format("\n\nParameter values:\n\n  flag4 = {}\n  flag5 = {}\n  flag6 = \"{}\"\n\n", flag4.value(), flag5.value(), flag6.value());


		std::cout << std::format("\n\n... and then the globals:\n\n  a --> {}\n        {}  /  {}  /  {}\n\n", a.str(), a(), std::string(a ? "true" : "false"), a.value_str(ValueFetchPurpose::VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY));
	}

} // namespace 

