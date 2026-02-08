// showcase libparameters' history/stack usage when you have multiple sections or 'zones'
// in your application, where (some of) the same parameters are used, yet you want to
// keep those sections/zones clearly delineated, parameter-value wise: some sections
// MAY even set up their own *overriding* parameter values, which MUST NOT bleed into
// the outer sections' usage of the same!
//
// OR you simply wish to keep track of the usage statistics per section: this can easily
// be done by using our parameter history/stack!
//
// Then there's the issue of *reporting* of said per-section usage (and value) statistics!
// You may wish to report per-section, at the moment that section is completed and
// is exited by the run-time, OR you may want to *gather* these statistics until the very end
// of the application run, thus reporting on all sections at once, in a single reporting
// action!
//
// Both ways are doable and showcased in this example, controlled by a separate commnad line
// parameter!
//
// -------------------------------------------------------------------------------
//
// While the example work/job is kept trivial and 'silly', all of the above are rather viable
// scenarios in large applications.
// Here we wish to focus your attention to what can (and should) be done
// parameter-wise, hence our need for an otherwise 'stupid' example.
//
// example does not use any framework or library to parse command line arguments.

#include <parameters/parameters.h>

#include <iostream>
#include <format>
#include <cassert>

using namespace parameters;

namespace {

}

static ParamsVector &ParamsManager(void) {
	static ParamsVector global_params("activity-callbacks"); // static auto-inits at startup
	return global_params;
}


#if defined(BUILD_MONOLITHIC)
#define main param_sectioned_tracking_and_reporting_example_main
#endif

extern "C"
int main(void) {
	BoolParam flag1(false, "f1", "bla bla bla bla", ParamsManager());
	IntParam flag2(999, "f2", "bla bla bla bla", ParamsManager());
	StringParam flag3("bugger", "f3", "bla bla bla bla", ParamsManager());

	flag1 = true;
	flag2.parse_value("1234");
	flag3 = "default";

	std::cout << std::format("\n\nParameter values:\n\n  flag1 = {}\n  flag2 = {}\n  flag3 = \"{}\"\n\n", flag1.value(), flag2.value(), flag3.value());
	return 0;
}

