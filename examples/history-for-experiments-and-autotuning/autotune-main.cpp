
// showcase using the libparameters history stack with scenarios like the one,
// where a component B in a larger application (A+B+C) goes through a "trial",
// "experiment" or "(auto)tuning" phase in order to possibly obtain parameter
// values which are closer to optimal for dealing with the actual data at hand.
//
// While the example work/job is kept trivial and 'silly', this is a rather viable
// scenario in large applications where some form of 'adjustment' a.k.a. 'tuning'
// is part of the deal.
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

	// This is the first component. Nothing special. All it does is use
	// components B and C to get the job done.
	class Component_A {
	public:
		void entry_point();
	protected:
		void do_the_work(std::vector<int> args);
	};

	// This is the second component, which is the one doing that extra bit
	// of "personalization/tuning/auto-adjusting" as part of its job!
	//
	// As such, this one will be modifying ("trying out") several parameters,
	// an operation we DO NOT want to see the "side effects"
	// (altered parameter values!) from in ANY calling component, so this one
	// definitely needs its own parameter history/stack slot, so we can recover
	// parameter values as they were before invoking B, as we exit B!
	class Component_B {
	public:
		void entry_point();
	protected:
		void do_the_work(std::vector<int> args);
	};

	// This is the third component. This one follows after B and MUST NOT ever
	// see the parameter "tweaking" that B did internally!
	class Component_C {
	public:
		void entry_point();
	protected:
		void do_the_work(std::vector<int> args);
	};

}

static ParamsVector &ParamsManager(void) {
	static ParamsVector global_params("activity-callbacks"); // static auto-inits at startup
	return global_params;
}


#if defined(BUILD_MONOLITHIC)
#define main param_history_for_experiments_and_autotuning_example_main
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

