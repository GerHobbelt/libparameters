
// showcase parameter history management when dealing with large/complex applications
// where some components have interfaces with multiple entry points, i.e. you don't
// always enter and leave at that one, single, spot.
// 
// > The tesseract library is one such example of a complex component.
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
#include <vector>
#include <cassert>

using namespace parameters;

namespace {

	// Each component has its own parameter 'zone': A, B or C.

	// This is the first component with a multi-point entry API
	class Component_A {
	public:
		void entry_point_1(int arg);
		void entry_point_2(int arg1, int arg2);
	protected:
		void do_the_work(std::vector<int> args);
	};

	// This is a sub-component of the first zone, which is usually
	// invoked through component A, but MAY be invoked directly:
	// in this example, our component C is the nasty one doing the direct
	// calling.
	//
	// Note that this calls for advanced parameter history/section management
	// handling capabilities, as SUBcomponent_A1 suddenly needs to know
	// whether it has been called direct or via-via, as exiting it MAY
	// signify the run-time exiting the 'A zone'!
	class SubComponent_A_1 {
	public:
		void entry_point(int arg1, int arg2, int arg3);
	protected:
		void do_the_work(std::vector<int> args);
	};

	// This is the second component with a multi-point entry API
	class Component_B {
	public:
		void entry_point_0();
		void entry_point_1(int arg);
		void entry_point_2(int arg1, int arg2);
	protected:
		void do_the_work(std::vector<int> args);
	};

	// This is the third component.
	class Component_C {
	public:
		void entry_point(int arg1, int arg2, int arg3);
	protected:
		void do_the_work(std::vector<int> args);
	};

	// Notes:
	//
	// The calling structure we have here is:
	// 
	// - A & A_1 both belong to the single 'A zone', parameter-wise.
	// - B has its own zone and calls A, which, depending on the actual values being processed,
	//   MAY require the help of A_1 underneath the hood.
	// - C has its own zone, like B, and is a little nasty: it employs A_1
	//   directly! This implies we CANNOT pinpoint a single-point-of-entry
	//   for the 'A zone', nor CAN WE NOT pinpoint which of the 'zone A' classes
	//   will *always* serve as 'A zone' entry/exit guardian: this, in turn, makes it
	//   much harder to use a STACK for per-zone parameter tracking, as we want to keep
	//   A and A_1 together in that single A zone at the same time, while code flows may
	//   vary depending on the actual run-time data values being processed by the application.
	//
	// Consequently we have a need for a parameter history stack-like sytem which can
	// answer the question: "did we just enter section X or are we inside already?" and
	// *deal* with the answer being *anything*: both yes or no!
	//
	// To ensure we'll do the right thing, even when exceptions are involved, has the
	// stack index been wrapped in a ParameterHistoryStackMarker class, which has the
	// task, quite similar to std::unique_ptr et al, to take care of proper history stack
	// unwinding once the time is rife for it, i.e. when the owning marker goes out of
	// scope and no successor is assigned/moved to...
	//

	// ------ implementation of the components defined above ---------

}

static ParamsVector &ParamsManager(void) {
	static ParamsVector global_params("trace"); // static auto-inits at startup
	return global_params;
}


#if defined(BUILD_MONOLITHIC)
#define main param_history_dealing_with_multi_entry_points_example_main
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

