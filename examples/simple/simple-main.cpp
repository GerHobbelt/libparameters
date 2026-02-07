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
#define main param_simple_example_main
#endif

extern "C"
int main(void) {
	BoolParam flag1(false, "f1", "bla bla bla bla", ParamsManager());
	IntParam flag2(999, "f2", "bla bla bla bla", ParamsManager());
	StringParam flag3("bugger", "f3", "bla bla bla bla", ParamsManager());

	flag1.parse_value("Yes");
	flag1.parse_value("True");
	flag1.parse_value("1");

	flag2.parse_value("1234");
	flag2.parse_value("-55");
	flag2.parse_value("+123456789");

	flag3.parse_value("fut");

	flag1 = true;
	flag2 = 1234;
	flag3 = "woo";

	flag1.set_raw_value(true);
	flag2.set_raw_value(7);
	flag3.set_raw_value("bagger");

	std::cout << std::format("\n\nParameter values:\n\n  flag1 = {}\n  flag2 = {}\n  flag3 = \"{}\"\n\n", flag1.value(), flag2.value(), flag3.value());
	return 0;
}

