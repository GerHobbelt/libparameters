// test C++ zero value use in parameter constructors: does libparameters have proper disambiguation?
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
	BoolParam flag1(0, "f1", "bla", ParamsManager());
	BoolParam flag1a(bool(0), "f1", "bla", ParamsManager());
	IntParam flag2(0, "f2", "bla", ParamsManager());
	StringParam flag3(0, "f3", "bla", ParamsManager());
	DoubleParam flag4(0, "f4", "bla", ParamsManager());

	BoolParam sflag1("0", "f1", "bla", ParamsManager());
	IntParam sflag2("0", "f2", "bla", ParamsManager());
	StringParam sflag3("0", "f3", "bla", ParamsManager());
	DoubleParam sflag4("0", "f4", "bla", ParamsManager());

	const bool v1 = false;
	BoolParam sflag1(v1, "f1", "bla", ParamsManager());
	const int v2 = 0;
	IntParam sflag2(v2, "f2", "bla", ParamsManager());
	const std::string v3{};
	StringParam sflag3(v3, "f3", "bla", ParamsManager());
	const double v4 = 0.0;
	DoubleParam sflag4(v4, "f4", "bla", ParamsManager());

	BoolParam xflag1(nullptr, "f1", "bla", ParamsManager());
	IntParam xflag2(nullptr, "f2", "bla", ParamsManager());
	StringParam xflag3(nullptr, "f3", "bla", ParamsManager());
	DoubleParam xflag4(nullptr, "f4", "bla", ParamsManager());

	flag1.set_value(0);
	flag2.set_value(0);
	flag3.set_value(0);
	flag4.set_value(0);

	flag1 = 0;
	flag2 = 0;
	flag3 = 0;
	flag4 = 0;

	flag1.set_raw_value(0);
	flag2.set_raw_value(0);
	flag3.set_raw_value(0);
	flag4.set_raw_value(0);

	std::cout << std::format("\n\nParameter values:\n\n  flag1 = {}\n  flag2 = {}\n  flag3 = \"{}\"\n  flag4 = {}\n\n", flag1.value(), flag2.value(), flag3.value(), flag4.value());
	return 0;
}

