// showcase libparameters detecting colliding named parameters at application/parameter iniatilizating time.
//
// This example is expected to FAIL, i.e. report an error message very soon and abort/exit!
//
// N.B. make sure to define `LIBPARAM_DEMO_COLLISION_HANDLING` when building this example.
//

#include <parameters/parameters.h>

#include <iostream>
#include <format>
#include <type_traits>
#include <expected>
#include <cassert>

using namespace parameters;

namespace parameters {

	static int duplicate_detect_count = 0;

	// override default implementation from library:
	/* [[noreturn]] */ void throw_logic_error(const std::string &message) {
		throw std::logic_error(message);

		// MSVC apparently has the unsavory habit of resolving any unhandled exception (like the one above)
		// during application code startup/init phase (i.e. *way* before `main()` is invoked, e.g. while
		// you're busy initializing global variable instances) as a simple unresolved->continue-where-we-left-off
		// which is begging for spurious errors downrange.
		//
		// So we 'catch' that scenario right here and barf a big hairball, before leaving the building. ;-)
		duplicate_detect_count++;
	}

}

namespace {

	// declare a parameter instance (variable) and hook it up to the global set:
	static BoolParam coll1(false, "coll", "example variable `coll`");
	static BoolParam coll2(false, "coll", "example duplicate variable `coll`");

	static void run_demo(void) {
		printf("\nCOLLISIONS count: %d\n", duplicate_detect_count);
	}
}


#if defined(BUILD_MONOLITHIC)
#define main param_colliding_names_example_main
#endif

extern "C"
int main(void) {
	run_demo();
	return 0;
}

