// showcase libparameters history-based per-run tracking of parameter usage.
//
// example does not use any framework or library to parse command line arguments.

#include <parameters/parameters.h>

#include <iostream>
#include <format>
#include <cassert>

using namespace parameters;

namespace {

	// This is the component which performs the job on every run.
	class JobWorker {
	public:
		void do_the_work(std::vector<int> args);
	};

	// This is the part which run the entire batch of jobs through the JobWorker,
	// only reporting results at the end of the *batch*: indeed, reporting
	// is being *postponed* until the very end of the entire batch run: one
	// report per batch, not one report per job run!
	class BatchRunner {
	public:
		void process_the_entire_batch();
	};


}

static ParamsVector &ParamsManager(void) {
	static ParamsVector global_params("activity-callbacks"); // static auto-inits at startup
	return global_params;
}


#if defined(BUILD_MONOLITHIC)
#define main param_history_for_batched_runs_example_main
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

