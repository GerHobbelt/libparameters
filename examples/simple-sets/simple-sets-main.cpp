// showcase basic libparameters usage.
//
// example does not use any framework or library to parse command line arguments.

#include <parameters/parameters.h>

#include <iostream>
#include <format>
#include <cassert>

using namespace parameters;

static ParamsVector &ParamsManager(void) {
	static ParamsVector global_params("activity-callbacks"); // static auto-inits at startup
	return global_params;
}


#if defined(BUILD_MONOLITHIC)
#define main param_simple_sets_example_main
#endif

extern "C"
int main(void) {
	BoolSetParam flag1({false, false, true, false, false, true}, "f1", "bla bla bla bla", ParamsManager());
	IntSetParam flag2({999, 666, 42, -555, 0, 7, 11, INT_MIN, INT_MAX, 3333}, "f2", "bla bla bla bla", ParamsManager());
	StringSetParam flag3({"bugger", "rats", "bar", "foo", "", "millenium shrimp!"}, "f3", "bla bla bla bla", ParamsManager());

	flag1.parse_value("Yes, True, 1, False, No, 0");
	flag2.parse_value("1234, 7, -55, 0, +123456789");
	flag3.parse_value("default;bagger;woo;fut");

	flag1 = decltype(flag1.value()){true, true, true, false, false, false};
	flag2 = decltype(flag2.value()){1234, 7, -55, 0, +123456789};
	flag3 = decltype(flag3.value()){"default", "bagger", "woo", "fut"};

	flag1.set_raw_value({true, true, true, false, false, false});
	flag2.set_raw_value({1234, 7, -55, 0, +123456789});
	flag3.set_raw_value({"default", "bagger", "woo", "fut"});

	flag1 = BoolSetParam::initializer_list{true, true, true, false, false, false};
	flag2 = IntSetParam::initializer_list{1234, 7, -55, 0, +123456789};
	flag3 = StringSetParam::initializer_list{"default", "bagger", "woo", "fut"};

	std::cout << std::format("\n\nParameter values:\n\n  flag1 = {}\n  flag2 = {}\n  flag3 = \"{}\"\n\n", flag1.value(), flag2.value(), flag3.value());
	return 0;
}

