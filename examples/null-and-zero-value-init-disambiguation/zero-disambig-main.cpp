// test C++ zero value use in parameter constructors: does libparameters have proper disambiguation?
//
// example does not use any framework or library to parse command line arguments.
//

/*
 * IMPORTANT DEVELOPER NOTE
 * ========================
 *
 * When altering / tweaking / doing-whatever-you-intend-to-do the Param-derived template classes' code,
 * you are advised to regard this particular source file as your first stop:
 *
 * IF ANYTHING IN HERE DOESN'T COMPILE, OR PRODUCES WARNINGS, YOU'RE BOUND FOR SOME DISASTER DOWN THE ROAD
 *
 * so, in order to keep your development cycle anywhere near manageable/acceptable, compile
 * this bugger often and always *first*, before you take on the rest of the libparameters codebase.
 *
 * I'm no C++ template expert and I have been burned *incessantly* by the peculiarities of the C++
 * template meta-language: this is not a fault of the language (from my PoV), but a fault of my failing
 * total and utter comprehension of said language -- and this language is *particularly* unforgiving.
 *
 * set the 'TEST_COMPILER_BEHAVIOUR' to 1 (instead of 0) to turn on all the code lines below:
 * this is meant to make the *entire set of possible uses* available as an orthogonal set.
 * YES, SOME of these declarations / uses WILL FAIL at compile time: those that I found don't work
 * in practice have been wrapped in this preprocessor check, for this source file is intended to
 * build without any problems when TEST_COMPILER_BEHAVIOUR=0.
 */

#define TEST_COMPILER_BEHAVIOUR       1

#include <parameters/parameters.h>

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
#define TEST_COMPILE_FAIL_T_26				TEST_COMPILE_FAIL__DONT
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


using namespace parameters;

static ParamsVector &ParamsManager(void) {
	static ParamsVector global_params("activity-callbacks"); // static auto-inits at startup
	return global_params;
}


#if defined(BUILD_MONOLITHIC)
#define main param_null_and_zero_disambiguation_example_main
#endif

extern "C"
int main(void) {

	// the value 0 -- which in C++ also is *automatically* interpreted as nullptr,
	// making for some serious fun when you have type-overloaded constructors like we do.

	BoolParam flag1(0, "f1", "bla");
	BoolParam flag1a(bool(0), "f1", "bla");
	IntParam flag2(0, "f2", "bla");
	StringParam flag3a(0, "f3", "bla");
	StringParam flag3b({}, "f3", "bla");
	StringParam flag3(std::string{}, "f3", "bla");
	DoubleParam flag4(0.0, "f4", "bla");

	Int32Param flag5(0, "bla", "bla");
	UInt32Param flag6(0, "bla", "bla");
	Int64Param flag7(0, "bla", "bla");
	UInt64Param flag8(0, "bla", "bla");
	Int8Param flag9(0, "bla", "bla");
	UInt8Param flag10(0, "bla", "bla");
	Int16Param flag11(0, "bla", "bla");
	UInt16Param flag12(0, "bla", "bla");

	FloatParam flag13(0, "bla", "bla");

	StringSetParam flag14(0, "bla", "bla");
	IntSetParam flag15(0, "bla", "bla");
	BoolSetParam flag16(0, "bla", "bla");
	DoubleSetParam flag17(0, "bla", "bla");
	FloatSetParam flag18(0, "bla", "bla");

	// > ASIDE:
	// > and a bit of initializer list just to make set of declared variables complete right now:
	// > this is the first bunch of template instantiations being tested by the compiler so I want to
	// > see one of each PASS, at least!
	StringSetParam flag14a({""}, "bla", "bla");
	IntSetParam flag15a({0}, "bla", "bla");
	BoolSetParam flag16a({0}, "bla", "bla");
	DoubleSetParam flag17a({0}, "bla", "bla");
	FloatSetParam flag18a({0}, "bla", "bla");

	// The 'modern' variant of zero/empty: `{}`, which works for
	// regular basic types, e.g. `int var{}` === `int var = 0`

	BoolParam cflag1({}, "f1", "bla");
	BoolParam cflag1a(bool{}, "f1", "bla");
	IntParam cflag2({}, "f2", "bla");
	StringParam cflag3a({}, "f3", "bla");
	StringParam cflag3(std::string{}, "f3", "bla");
	DoubleParam cflag4({}, "f4", "bla");

	Int32Param cflag5({}, "bla", "bla");
	UInt32Param cflag6({}, "bla", "bla");
	Int64Param cflag7({}, "bla", "bla");
	UInt64Param cflag8({}, "bla", "bla");
	Int8Param cflag9({}, "bla", "bla");
	UInt8Param cflag10({}, "bla", "bla");
	Int16Param cflag11({}, "bla", "bla");
	UInt16Param cflag12({}, "bla", "bla");

	FloatParam cflag13({}, "bla", "bla");

	StringSetParam cflag14({}, "bla", "bla");
	IntSetParam cflag15({}, "bla", "bla");
	BoolSetParam cflag16({}, "bla", "bla");
	DoubleSetParam cflag17({}, "bla", "bla");
	FloatSetParam cflag18({}, "bla", "bla");

	// As we're also accepting a 'value string' instead of the (typed) value
	// itself, in which case we'll be parsing this bugger into the typed value,
	// we need to test this and make sure it travels through the `const char *`
	// constructor flavour...

	BoolParam sflag1("0", "f1", "bla");
	IntParam sflag2("0", "f2", "bla");
	StringParam sflag3("0", "f3", "bla");
	DoubleParam sflag4("0", "f4", "bla");

	Int32Param sflag5("0", "bla", "bla");
	UInt32Param sflag6("0", "bla", "bla");
	Int64Param sflag7("0", "bla", "bla");
	UInt64Param sflag8("0", "bla", "bla");
	Int8Param sflag9("0", "bla", "bla");
	UInt8Param sflag10("0", "bla", "bla");
	Int16Param sflag11("0", "bla", "bla");
	UInt16Param sflag12("0", "bla", "bla");

	FloatParam sflag13("0", "bla", "bla");

	StringSetParam sflag14("0", "bla", "bla");
	IntSetParam sflag15("0", "bla", "bla");
	BoolSetParam sflag16("0", "bla", "bla");
	DoubleSetParam sflag17("0", "bla", "bla");
	FloatSetParam sflag18("0", "bla", "bla");

	// Not what this library was designed for (the parameter
	// class instance SHOULD be the owner and the only one who
	// makes access to this tracker parameter value available,
	// but this way is the simplest to show T-typed instantiation
	// plus nobody said you can't have (constexpr?) initializing
	// expressions like these, e.g. when you want to precalc
	// the somewhat-complex initial parameter value.
	//
	// Anyhoo, this is quite different from feeding our constructors
	// a bare and blunt 0(zero).

	bool v1 = false;
	BoolParam vflag1(&v1, "f1", "bla");
	int v2 = 0;
	IntParam vflag2(&v2, "f2", "bla");
	std::string v3{};
	StringParam vflag3(&v3, "f3", "bla");
	double v4 = 0.0;
	DoubleParam vflag4(&v4, "f4", "bla");

	int32_t v5 = 0;
	Int32Param vflag5(&v5, "bla", "bla");
	uint32_t v6 = 0;
	UInt32Param vflag6(&v6, "bla", "bla");
	int64_t v7 = 0;
	Int64Param vflag7(&v7, "bla", "bla");
	uint64_t v8 = 0;
	UInt64Param vflag8(&v8, "bla", "bla");
	int8_t v9 = 0;
	Int8Param vflag9(&v9, "bla", "bla");
	uint8_t v10 = 0;
	UInt8Param vflag10(&v10, "bla", "bla");
	int16_t v11 = 0;
	Int16Param vflag11(&v11, "bla", "bla");
	uint16_t v12 = 0;
	UInt16Param vflag12(&v12, "bla", "bla");

	float v13 = 0.0;
	FloatParam vflag13(&v13, "bla", "bla");

	std::vector<std::string> v14;
	StringSetParam vflag14(&v14, "bla", "bla");
	std::vector<int> v15;
	IntSetParam vflag15(&v15, "bla", "bla");
	std::vector<bool> v16;
	BoolSetParam vflag16(&v16, "bla", "bla");
	std::vector<double> v17;
	DoubleSetParam vflag17(&v17, "bla", "bla");
	std::vector<float> v18;
	FloatSetParam vflag18(&v18, "bla", "bla");

	// now init them using nullptr: this should be accepted

	BoolParam xflag1(nullptr, "f1", "bla");
	IntParam xflag2(nullptr, "f2", "bla");
	StringParam xflag3(nullptr, "f3", "bla");
	DoubleParam xflag4(nullptr, "f4", "bla");

	Int32Param xflag5(nullptr, "bla", "bla");
	UInt32Param xflag6(nullptr, "bla", "bla");
	Int64Param xflag7(nullptr, "bla", "bla");
	UInt64Param xflag8(nullptr, "bla", "bla");
	Int8Param xflag9(nullptr, "bla", "bla");
	UInt8Param xflag10(nullptr, "bla", "bla");
	Int16Param xflag11(nullptr, "bla", "bla");
	UInt16Param xflag12(nullptr, "bla", "bla");

	FloatParam xflag13(nullptr, "bla", "bla");

	StringSetParam xflag14(nullptr, "bla", "bla");
	IntSetParam xflag15(nullptr, "bla", "bla");
	BoolSetParam xflag16(nullptr, "bla", "bla");
	DoubleSetParam xflag17(nullptr, "bla", "bla");
	FloatSetParam xflag18(nullptr, "bla", "bla");

	// ... time to test our vector-based parameters for real, then, eh?
	// starting with their initializerlist way of getting initialized.

	StringSetParam qflag14({"a", "b", "c"}, "bla", "bla");
	IntSetParam qflag15({0, 1, 2, 3, 4, 5}, "bla", "bla");
	BoolSetParam qflag16({false, false, false, true, true, true, false}, "bla", "bla");
	DoubleSetParam qflag17({1.0, -2.0, 3.0, -4.0, 5.0, -6.0}, "bla", "bla");
	FloatSetParam qflag18({1.0f, -2.0f, 3.0f, -4.0f, 5.0f, -6.0f}, "bla", "bla");

	// and now with a bit of minimal variation in the type...
	TEST_COMPILE_FAIL(StringSetParam qflag14a({u8"a", u8"b", u8"c"}, "bla", "bla"));
	TEST_COMPILE_FAIL(StringSetParam qflag14b(std::vector<std::string>{u8"a", u8"b", u8"c"}, "bla", "bla"));

	IntSetParam qflag15a({0u, 1u, 2u, 3u, 4u, 5u}, "bla", "bla");
	BoolSetParam qflag16a({0, 0, 0, 1, 1, 1, 0}, "bla", "bla");
	DoubleSetParam qflag17a({1.0f, -2.0f, 3.0f, -4.0f, 5.0f, -6.0f}, "bla", "bla");
	FloatSetParam qflag18a({1.0, -2.0, 3.0, -4.0, 5.0, -6.0}, "bla", "bla");
	DoubleSetParam qflag17b({1, -2, 3, -4, 5, -6}, "bla", "bla");
	FloatSetParam qflag18b({1, -2, 3, -4, 5, -6}, "bla", "bla");

	// subjecting our vector params to further type grief: `const VecT &`

	StringSetParam tqflag14(std::vector<std::string>{"a", "b", "c"}, "bla", "bla");
	IntSetParam tqflag15(std::vector<int>{0, 1, 2, 3, 4, 5}, "bla", "bla");
	BoolSetParam tqflag16(std::vector<bool>{false, false, false, true, true, true, false}, "bla", "bla");
	DoubleSetParam tqflag17(std::vector<double>{1.0, -2.0, 3.0, -4.0, 5.0, -6.0}, "bla", "bla");
	FloatSetParam tqflag18(std::vector<float>{1.0f, -2.0f, 3.0f, -4.0f, 5.0f, -6.0f}, "bla", "bla");

	// and once more, through the parser behind `const char *`, but now 'for real'...

	StringSetParam lqflag14("a\nb\nc", "bla", "bla");
	IntSetParam lqflag15("0, 1, 2, 3, 4, 5", "bla", "bla");
	BoolSetParam lqflag16("false, No, 0, true, Yes, 1, F", "bla", "bla");
	DoubleSetParam lqflag17("1.0, -2.0, 3.0, -4.0, 5.0, -6.0", "bla", "bla");
	FloatSetParam lqflag18("1.0; -2.0; 3.0; -4.0; 5.0; -6.0f", "bla", "bla");

	// ... and more: `VecT *`

	std::vector<std::string> set14{"a", "b", "c"};
	StringSetParam rqflag14(&set14, "bla", "bla");
	std::vector<int> set15{0, 1, 2, 3, 4, 5};
	IntSetParam rqflag15(&set15, "bla", "bla");
	std::vector<bool> set16{false, false, false, true, true, true, false};
	BoolSetParam rqflag16(&set16, "bla", "bla");
	std::vector<double> set17{1.0, -2.0, 3.0, -4.0, 5.0, -6.0};
	DoubleSetParam rqflag17(&set17, "bla", "bla");
	std::vector<float> set18{1.0f, -2.0f, 3.0f, -4.0f, 5.0f, -6.0f};
	FloatSetParam rqflag18(&set18, "bla", "bla");


	// Testing another API which allows us to SET the parameter
	// value after parameter instantiation, e.g. used when you load
	// new parameter setup values from elsewhere.
	//
	// This bugger should also be able to properly deal with the dreaded 0(zero):
	// here it's to be treated as equivalent to nullptr.
	//
	// DO NOTE that `.parse_value()` is the PARSED setter which wishes
	// to receive a STRING. See `.set_raw_value()` further below for
	// the direct-to-parameter TYPED write op.

	flag1.parse_value(0);
	flag2.parse_value(0);
	flag3.parse_value(0);
	flag4.parse_value(0);
	flag5.parse_value(0);
	flag6.parse_value(0);
	flag7.parse_value(0);
	flag8.parse_value(0);
	flag9.parse_value(0);
	flag10.parse_value(0);
	flag11.parse_value(0);
	flag12.parse_value(0);
	flag13.parse_value(0);
	flag14.parse_value(0);
	flag15.parse_value(0);
	flag16.parse_value(0);
	flag17.parse_value(0);
	flag18.parse_value(0);

	// assignment operator: ditto as above, except
	// this of course is a direct, TYPED, write.

	TEST_COMPILE_FAIL(flag1 = 0);
	flag1 = !!0;
	flag2 = 0;
	TEST_COMPILE_FAIL(flag3 = 0);
	flag3 = "";
	TEST_COMPILE_FAIL(flag4 = 0);
	flag4 = 0.0;
	flag5 = 0;
	TEST_COMPILE_FAIL(flag6 = 0);
	flag6 = 0u;
	TEST_COMPILE_FAIL(flag7 = 0);
	flag7 = 0i64;                        // https://stackoverflow.com/questions/33659846/microsoft-integer-literal-extensions-where-documented
	TEST_COMPILE_FAIL(flag8 = 0);
	flag8 = 0ui64;
	TEST_COMPILE_FAIL(flag9 = 0);
	flag9 = (int8_t)0;
	TEST_COMPILE_FAIL(flag10 = 0);
	flag10 = 0ui8;
	TEST_COMPILE_FAIL(flag11 = 0);
	flag11 = 0i16;
	TEST_COMPILE_FAIL(flag12 = 0);
	flag12 = 0ui16;
	TEST_COMPILE_FAIL(flag13 = 0);
	flag13 = 0.0f;
	flag14 = 0;  // --> these are treated as if nullptr (string, vector types)
	flag15 = 0;
	flag16 = 0;
	flag17 = 0;
	flag18 = 0;

	// and then this one (`.set_raw_value()`) is the regular
	// TYPED parameter setter.
	//
	// typed or not, this one whould be able to deal properly
	// with any literal 0(zero).

	flag1.set_raw_value(0);
	flag2.set_raw_value(0);

	TEST_COMPILE_FAIL(flag3.set_raw_value(0));
	TEST_COMPILE_FAIL(flag3.set_raw_value(nullptr));
	flag3.set_raw_value({});
	flag3.set_raw_value("0");

	flag4.set_raw_value(0);
	flag5.set_raw_value(0);
	flag6.set_raw_value(0);
	flag7.set_raw_value(0);
	flag8.set_raw_value(0);
	flag9.set_raw_value(0);
	flag10.set_raw_value(0);
	flag11.set_raw_value(0);
	flag12.set_raw_value(0);
	flag13.set_raw_value(0);

	TEST_COMPILE_FAIL(flag14.set_raw_value(0));
	flag14.set_raw_value({});

	TEST_COMPILE_FAIL(flag15.set_raw_value(0));
	flag15.set_raw_value({});

	TEST_COMPILE_FAIL(flag16.set_raw_value(0));
	flag16.set_raw_value({});

	TEST_COMPILE_FAIL(flag17.set_raw_value(0));
	flag17.set_raw_value({});

	TEST_COMPILE_FAIL(flag18.set_raw_value(0));
	flag18.set_raw_value({});

	std::cout << std::format("\n\nParameter values:\n\n  flag1 = {}\n  flag2 = {}\n  flag3 = \"{}\"\n  flag4 = {}\n\n", flag1.value(), flag2.value(), flag3.value(), flag4.value());

	// now setting up each parameter with a stringvalue-to-be-parsed.
	// So of these mothers are supposed to NOT accept the input as is:
	// we're after compiler behaviour here, so we feed them the same
	// basic C string, each and and everyone...

	flag1.parse_value("7");
	flag2.parse_value("7");
	flag3.parse_value("7");
	flag4.parse_value("7");
	flag5.parse_value("7");
	flag6.parse_value("7");
	flag7.parse_value("7");
	flag8.parse_value("7");
	flag9.parse_value("7");
	flag10.parse_value("7");
	flag11.parse_value("7");
	flag12.parse_value("7");
	flag13.parse_value("7");
	flag14.parse_value("7");
	flag15.parse_value("7");
	flag16.parse_value("7");
	flag17.parse_value("7");
	flag18.parse_value("7");

	// testing `operator =` with some direct literal value setting...

	flag1 = !!7;
	flag2 = 7;
	flag3 = "7";
	flag4 = 7.0;
	flag5 = 7;
	flag6 = 7u;
	flag7 = 7i64;               // https://stackoverflow.com/questions/33659846/microsoft-integer-literal-extensions-where-documented
	flag8 = 7ui64;				// ... etc.
	flag9 = int8_t(7);          // 7i8 does not compile on MSVC2026, despite all the other suffixes being available.
	flag10 = 7ui8;
	flag11 = 7i16;
	flag12 = 7ui16;
	flag13 = 7.0f;
	flag14 = {"7", "8"};
	flag15 = {7, 8};
	flag16 = {!!7, false, true};
	flag17 = {7, 8, 2.1719};
	flag18 = {7, 8, 3.1415};

	// ditto, but now using the `.set_raw_value()` API which is
	// the one that is supposed to deal with this stuff from the start...

	flag1.set_raw_value(7);          // compiler WARNING: int to bool. (not treated as an error by the compiler, alas)
	flag1.set_raw_value(!!7);

	flag2.set_raw_value(7);

	TEST_COMPILE_FAIL(flag3.set_raw_value(7));
	flag3.set_raw_value("7");

	flag4.set_raw_value(7);
	flag5.set_raw_value(7);
	flag6.set_raw_value(7);
	flag7.set_raw_value(7);
	flag8.set_raw_value(7);
	flag9.set_raw_value(7);
	flag10.set_raw_value(7);
	flag11.set_raw_value(7);
	flag12.set_raw_value(7);
	flag13.set_raw_value(7);

	TEST_COMPILE_FAIL(flag14.set_raw_value(7));
	flag14.set_raw_value({"7", "8"});

	TEST_COMPILE_FAIL(flag15.set_raw_value(7));
	flag15.set_raw_value({7, 8});

	TEST_COMPILE_FAIL(flag16.set_raw_value(7));
	flag16.set_raw_value({true, false});

	TEST_COMPILE_FAIL(flag17.set_raw_value(7));
	flag17.set_raw_value({7, 8, 9});

	TEST_COMPILE_FAIL(flag18.set_raw_value(7));
	flag18.set_raw_value({7, 8, 1e3});

	// ... and let's see if `operator =` copying-OUT the actual parameter
	// value into another corresponding basic C++ typed variable works.
	//
	// One of our design goals was to be able these 'tracked parameter instances'
	// as much as their corresponding basic C++ type variable instances
	// as possible.
	// What I mean here is: when you would have written:
	//
	//     int a = 3;
	//     int b = a;
	//     int c = a + b;
	//     a = c * 7;
	//
	// you SHOULD be able to do exactly the same with our Param-based
	// variables, i.e.:
	//
	//     //IntParam a = 3;   // <-- no can do! parameters MUST be named! hence -->
	//     IntParam a(3, "a", "now a tracked parameter, yay");
	//     int b = a;
	//     int c = a + b;
	//     a = c * 7;
	//
	// but before we get all enthousiastic about the above, let's see if
	// a basic assign-out is doable according to the compiler at hand...

	v1 = flag1;
	v2 = flag2;
	v3 = flag3;
	v4 = flag4;
	v5 = flag5;
	v6 = flag6;
	v7 = flag7;
	v8 = flag8;
	v9 = flag9;
	v10 = flag10;
	v11 = flag11;
	v12 = flag12;
	v13 = flag13;
	v14 = flag14;
	v15 = flag15;
	v16 = flag16;
	v17 = flag17;
	v18 = flag18;

	// unary operator +
	//
	// introduced as a shorthand for in printf and other function call/statements.

	auto vv1 = +flag1;
	auto vv2 = +flag2;
	auto vv3 = +flag3;
	auto vv4 = +flag4;
	auto vv5 = +flag5;
	auto vv6 = +flag6;
	auto vv7 = +flag7;
	auto vv8 = +flag8;
	auto vv9 = +flag9;
	auto vv10 = +flag10;
	auto vv11 = +flag11;
	auto vv12 = +flag12;
	auto vv13 = +flag13;
	auto vv14 = +flag14;
	auto vv15 = +flag15;
	auto vv16 = +flag16;
	auto vv17 = +flag17;
	auto vv18 = +flag18;

	// and what gives when traveling through the base class?
	// only then should THAT ONE's `operator +` kick in and
	// deliver the (generalized) string value, as Param has no
	// knowledge about to deal with the specialized parameter
	// value type, such as `int` or `std::vector<std::string>`, ...

	Param& pv1 = flag1;
	auto ps = +pv1;
	Param& pv2 = flag2;
	ps = +pv2;
	Param& pv3 = flag3;
	ps = +pv3;
	Param& pv4 = flag4;
	ps = +pv4;
	Param& pv5 = flag5;
	ps = +pv5;
	Param& pv6 = flag6;
	ps = +pv6;
	Param& pv7 = flag7;
	ps = +pv7;
	Param& pv8 = flag8;
	ps = +pv8;
	Param& pv9 = flag9;
	ps = +pv9;
	Param& pv10 = flag10;
	ps = +pv10;
	Param& pv11 = flag11;
	ps = +pv11;
	Param& pv12 = flag12;
	ps = +pv12;
	Param& pv13 = flag13;
	ps = +pv13;
	Param& pv14 = flag14;
	ps = +pv14;
	Param& pv15 = flag15;
	ps = +pv15;
	Param& pv16 = flag16;
	ps = +pv16;
	Param& pv17 = flag17;
	ps = +pv17;
	Param& pv18 = flag18;
	ps = +pv18;

	std::cout << std::format("\n\nParameter values:\n\n  flag1 = {}\n  flag2 = {}\n  flag3 = \"{}\"\n  flag4 = {}\n\n", +flag1, +flag2, +flag3, +flag4);

	// casting to and fro': Param
	Param* pp1 = &flag1;
	auto ps2 = +pp1[0];

	assert(pp1->is_type_of(BoolParam::type()));
	BoolParam *bpp1 = pp1->as_ptr<BoolParam>();
	assert(bpp1 != nullptr);

	// -------------------------------------------------------------------------------------

	// we should not forget there's also our 'cop out' fallback for dynamically defined & instantiated
	// parameters: our Surplus Parameters!

	SurplusParamsVector surplus{"properly buggered"};

	BoolParam *srplflag1 = surplus.add(false, "surpplus1", "bla").get();
	IntParam *srplflag2 = surplus.add(1, "surpplus1", "bla").get();
	StringParam *srplflag3 = surplus.add("ugh", "surpplus1", "bla").get();
	DoubleParam *srplflag4 = surplus.add(0.0, "surpplus1", "bla").get();

	// we don't offer these: all are IntParam type when created dynamically.

#if 01
	Int32Param *srplflag5 = surplus.add_i(int32_t{1}, "surpplus1", "bla").get();
	UInt32Param *srplflag6 = surplus.add_ui(uint32_t{1}, "surpplus1", "bla").get();
	Int64Param *srplflag7 = surplus.add_i(int64_t{1}, "surpplus1", "bla").get();
	UInt64Param *srplflag8 = surplus.add_ui(uint64_t{1}, "surpplus1", "bla").get();
	Int8Param *srplflag9 = surplus.add_i(int8_t{1}, "surpplus1", "bla").get();
	UInt8Param *srplflag10 = surplus.add_ui(uint8_t{1}, "surpplus1", "bla").get();
	Int16Param *srplflag11 = surplus.add_i(int16_t{1}, "surpplus1", "bla").get();
	UInt16Param *srplflag12 = surplus.add_ui(uint16_t{1}, "surpplus1", "bla").get();
#else
	IntParam *srplflag5a = surplus.add(int32_t{1}, "surpplus1", "bla").get();
	IntParam *srplflag6a = surplus.add(uint32_t{1}, "surpplus1", "bla").get();
	IntParam *srplflag7a = surplus.add(int64_t{1}, "surpplus1", "bla").get();
	IntParam *srplflag8a = surplus.add(uint64_t{1}, "surpplus1", "bla").get();
	IntParam *srplflag9a = surplus.add(int8_t{1}, "surpplus1", "bla").get();
	IntParam *srplflag10a = surplus.add(uint8_t{1}, "surpplus1", "bla").get();
	IntParam *srplflag11a = surplus.add(int16_t{1}, "surpplus1", "bla").get();
	IntParam *srplflag12a = surplus.add(uint16_t{1}, "surpplus1", "bla").get();
#endif

	FloatParam *srplflag13 = surplus.add(1.0f, "surpplus1", "bla").get();

	StringSetParam *srplflag14 = surplus.add_ss({"a", "b", "?"}, "surpplus1", "bla").get();
	IntSetParam *srplflag15 = surplus.add_vs({1, 2, 7, 8, 9}, "surpplus1", "bla").get();
	BoolSetParam *srplflag16 = surplus.add_vs({false, false, true, true, true}, "surpplus1", "bla").get();
	DoubleSetParam *srplflag17 = surplus.add_vs({1.0, -2.0, 3.0}, "surpplus1", "bla").get();
	FloatSetParam *srplflag18 = surplus.add_vs({-1.0f, -10.0f, -100.0f}, "surpplus1", "bla").get();

	StringSetParam *srplflag14a = surplus.add(std::vector<std::string>{"a", "b", "?"}, "surpplus1", "bla").get();
	IntSetParam *srplflag15a = surplus.add(std::vector<int>{1, 2, 7, 8, 9}, "surpplus1", "bla").get();
	BoolSetParam *srplflag16a = surplus.add(std::vector<bool>{false, false, true, true, true}, "surpplus1", "bla").get();
	DoubleSetParam *srplflag17a = surplus.add(std::vector<double>{1.0, -2.0, 3.0}, "surpplus1", "bla").get();
	FloatSetParam *srplflag18a = surplus.add(std::vector<float>{-1.0f, -10.0f, -100.0f}, "surpplus1", "bla").get();

	// -------------------------------------------------------------------------------------

	// now let's make sure the compiler cannot optimize-away any of those test parameters we constructed
	// above and do something crazy unexpected: we're going to *transfer their ownership* from the
	// *implied* global parameter manager to a app-local one we declared at the top of this source file:

	auto& mgr = ParamsManager();
	// generated using
	//         cat zero-disambig-main.cpp | tr ' \t\r{}[](),.<>:;&*!+' '\n' | sort -u | grep flag | xargs -I XXX echo 'mgr.add(XXX);' >> zero-disambig-main.cpp
	// and a quick bit of manual editing:
	mgr.add_but_do_not_own(cflag1);
	mgr.add_but_do_not_own(cflag10);
	mgr.add_but_do_not_own(cflag11);
	mgr.add_but_do_not_own(cflag12);
	mgr.add_but_do_not_own(cflag13);
	mgr.add_but_do_not_own(cflag14);
	mgr.add_but_do_not_own(cflag15);
	mgr.add_but_do_not_own(cflag16);
	mgr.add_but_do_not_own(cflag17);
	mgr.add_but_do_not_own(cflag18);
	mgr.add_but_do_not_own(cflag1a);
	mgr.add_but_do_not_own(cflag2);
	mgr.add_but_do_not_own(cflag3);
	mgr.add_but_do_not_own(cflag3a);
	mgr.add_but_do_not_own(cflag4);
	mgr.add_but_do_not_own(cflag5);
	mgr.add_but_do_not_own(cflag6);
	mgr.add_but_do_not_own(cflag7);
	mgr.add_but_do_not_own(cflag8);
	mgr.add_but_do_not_own(cflag9);
	mgr.add_but_do_not_own(flag1);
	mgr.add_but_do_not_own(flag10);
	mgr.add_but_do_not_own(flag11);
	mgr.add_but_do_not_own(flag12);
	mgr.add_but_do_not_own(flag13);
	mgr.add_but_do_not_own(flag14);
	mgr.add_but_do_not_own(flag14a);
	mgr.add_but_do_not_own(flag15);
	mgr.add_but_do_not_own(flag15a);
	mgr.add_but_do_not_own(flag16);
	mgr.add_but_do_not_own(flag16a);
	mgr.add_but_do_not_own(flag17);
	mgr.add_but_do_not_own(flag17a);
	mgr.add_but_do_not_own(flag18);
	mgr.add_but_do_not_own(flag18a);
	mgr.add_but_do_not_own(flag1a);
	mgr.add_but_do_not_own(flag2);
	mgr.add_but_do_not_own(flag3);
	mgr.add_but_do_not_own(flag3a);
	mgr.add_but_do_not_own(flag3b);
	mgr.add_but_do_not_own(flag4);
	mgr.add_but_do_not_own(flag5);
	mgr.add_but_do_not_own(flag6);
	mgr.add_but_do_not_own(flag7);
	mgr.add_but_do_not_own(flag8);
	mgr.add_but_do_not_own(flag9);
	mgr.add_but_do_not_own(lqflag14);
	mgr.add_but_do_not_own(lqflag15);
	mgr.add_but_do_not_own(lqflag16);
	mgr.add_but_do_not_own(lqflag17);
	mgr.add_but_do_not_own(lqflag18);
	mgr.add_but_do_not_own(qflag14);
	mgr.add_but_do_not_own(qflag15);
	mgr.add_but_do_not_own(qflag15a);
	mgr.add_but_do_not_own(qflag16);
	mgr.add_but_do_not_own(qflag16a);
	mgr.add_but_do_not_own(qflag17);
	mgr.add_but_do_not_own(qflag17a);
	mgr.add_but_do_not_own(qflag17b);
	mgr.add_but_do_not_own(qflag18);
	mgr.add_but_do_not_own(qflag18a);
	mgr.add_but_do_not_own(qflag18b);
	mgr.add_but_do_not_own(rqflag14);
	mgr.add_but_do_not_own(rqflag15);
	mgr.add_but_do_not_own(rqflag16);
	mgr.add_but_do_not_own(rqflag17);
	mgr.add_but_do_not_own(rqflag18);
	mgr.add_but_do_not_own(sflag1);
	mgr.add_but_do_not_own(sflag10);
	mgr.add_but_do_not_own(sflag11);
	mgr.add_but_do_not_own(sflag12);
	mgr.add_but_do_not_own(sflag13);
	mgr.add_but_do_not_own(sflag14);
	mgr.add_but_do_not_own(sflag15);
	mgr.add_but_do_not_own(sflag16);
	mgr.add_but_do_not_own(sflag17);
	mgr.add_but_do_not_own(sflag18);
	mgr.add_but_do_not_own(sflag2);
	mgr.add_but_do_not_own(sflag3);
	mgr.add_but_do_not_own(sflag4);
	mgr.add_but_do_not_own(sflag5);
	mgr.add_but_do_not_own(sflag6);
	mgr.add_but_do_not_own(sflag7);
	mgr.add_but_do_not_own(sflag8);
	mgr.add_but_do_not_own(sflag9);
	mgr.add_but_do_not_own(srplflag1);
	mgr.add_but_do_not_own(srplflag14a);
	mgr.add_but_do_not_own(srplflag15a);
	mgr.add_but_do_not_own(srplflag16a);
	mgr.add_but_do_not_own(srplflag17a);
	mgr.add_but_do_not_own(srplflag18a);
	mgr.add_but_do_not_own(srplflag2);
	mgr.add_but_do_not_own(srplflag3);
	mgr.add_but_do_not_own(srplflag4);
	mgr.add_but_do_not_own(tqflag14);
	mgr.add_but_do_not_own(tqflag15);
	mgr.add_but_do_not_own(tqflag16);
	mgr.add_but_do_not_own(tqflag17);
	mgr.add_but_do_not_own(tqflag18);
	mgr.add_but_do_not_own(vflag1);
	mgr.add_but_do_not_own(vflag10);
	mgr.add_but_do_not_own(vflag11);
	mgr.add_but_do_not_own(vflag12);
	mgr.add_but_do_not_own(vflag13);
	mgr.add_but_do_not_own(vflag14);
	mgr.add_but_do_not_own(vflag15);
	mgr.add_but_do_not_own(vflag16);
	mgr.add_but_do_not_own(vflag17);
	mgr.add_but_do_not_own(vflag18);
	mgr.add_but_do_not_own(vflag2);
	mgr.add_but_do_not_own(vflag3);
	mgr.add_but_do_not_own(vflag4);
	mgr.add_but_do_not_own(vflag5);
	mgr.add_but_do_not_own(vflag6);
	mgr.add_but_do_not_own(vflag7);
	mgr.add_but_do_not_own(vflag8);
	mgr.add_but_do_not_own(vflag9);
	mgr.add_but_do_not_own(xflag1);
	mgr.add_but_do_not_own(xflag10);
	mgr.add_but_do_not_own(xflag11);
	mgr.add_but_do_not_own(xflag12);
	mgr.add_but_do_not_own(xflag13);
	mgr.add_but_do_not_own(xflag14);
	mgr.add_but_do_not_own(xflag15);
	mgr.add_but_do_not_own(xflag16);
	mgr.add_but_do_not_own(xflag17);
	mgr.add_but_do_not_own(xflag18);
	mgr.add_but_do_not_own(xflag2);
	mgr.add_but_do_not_own(xflag3);
	mgr.add_but_do_not_own(xflag4);
	mgr.add_but_do_not_own(xflag5);
	mgr.add_but_do_not_own(xflag6);
	mgr.add_but_do_not_own(xflag7);
	mgr.add_but_do_not_own(xflag8);
	mgr.add_but_do_not_own(xflag9);

	// now that we have transferred them all (and sufficiently confused the compiler optimizer into keeping all that code!)
	// we'll do wee bit of reporting to round things off at run-time so this becomes a decent little test routine
	// all by itself.

	ParamsVectorSet all_variables_of_interest({&mgr});
	auto writer = StdioReportWriter("-");

	ParamUtils::PrintParams(writer, all_variables_of_interest);
	ParamUtils::ReportParamsUsageStatistics(writer, all_variables_of_interest);

	std::cout << std::format("\n\nParameter values:\n\n  flag1 = {}\n  flag2 = {}\n  flag3 = \"{}\"\n  flag4 = {}\n\n", flag1.value(), flag2.value(), flag3.value(), flag4.value());
	return 0;
}




/*









1>------ Build started: Project: libparameters_example_zeroing, Configuration: Debug x64 ------
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::pop_historic_event(int)" (?pop_historic_event@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAAXH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::pop_historic_event(int)" (?pop_historic_event@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEBAHXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::clear_history(void)" (?clear_history@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@MEAAXXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::clear_history(void)" (?clear_history@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::set_value(class std::span<char,-1>)" (?set_value@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::set_value(class std::span<char,-1>)" (?set_value@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12289>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>test_compile_phase.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>test_compile_phase.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::pop_historic_event(int)" (?pop_historic_event@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAXH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::pop_historic_event(int)" (?pop_historic_event@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAXH@Z)
1>test_compile_phase.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::pop_historic_event(int)" (?pop_historic_event@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEBAHXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEBAHXZ)
1>test_compile_phase.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>test_compile_phase.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>test_compile_phase.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::clear_history(void)" (?clear_history@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@MEAAXXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::clear_history(void)" (?clear_history@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@MEAAXXZ)
1>test_compile_phase.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::clear_history(void)" (?clear_history@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>test_compile_phase.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::set_value(class std::span<char,-1>)" (?set_value@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::set_value(class std::span<char,-1>)" (?set_value@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>test_compile_phase.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::set_value(class std::span<char,-1>)" (?set_value@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>test_compile_phase.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<bool,struct parameters::BasicValueParamParseAssistant,8193>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$SmallValueTypedParam@_NUBasicValueParamParseAssistant@parameters@@$0CAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::pop_historic_event(int)" (?pop_historic_event@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAAXH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::pop_historic_event(int)" (?pop_historic_event@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEBAHXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::clear_history(void)" (?clear_history@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@MEAAXXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::clear_history(void)" (?clear_history@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::set_value(class std::span<char,-1>)" (?set_value@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::set_value(class std::span<char,-1>)" (?set_value@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<double,struct parameters::BasicValueParamParseAssistant,20482>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$ValueTypedParam@NUBasicValueParamParseAssistant@parameters@@$0FAAC@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::pop_historic_event(int)" (?pop_historic_event@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAAXH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::pop_historic_event(int)" (?pop_historic_event@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEBAHXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::clear_history(void)" (?clear_history@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@MEAAXXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::clear_history(void)" (?clear_history@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::set_value(class std::span<char,-1>)" (?set_value@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::set_value(class std::span<char,-1>)" (?set_value@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::StringTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicStringParamParseAssistant,16385>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$StringTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicStringParamParseAssistant@parameters@@$0EAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::pop_historic_event(int)" (?pop_historic_event@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAAXH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::pop_historic_event(int)" (?pop_historic_event@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEBAHXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::clear_history(void)" (?clear_history@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@MEAAXXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::clear_history(void)" (?clear_history@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::set_value(class std::span<char,-1>)" (?set_value@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::set_value(class std::span<char,-1>)" (?set_value@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::pop_historic_event(int)" (?pop_historic_event@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAAXH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::pop_historic_event(int)" (?pop_historic_event@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEBAHXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::clear_history(void)" (?clear_history@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@MEAAXXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::clear_history(void)" (?clear_history@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::set_value(class std::span<char,-1>)" (?set_value@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::set_value(class std::span<char,-1>)" (?set_value@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: static struct parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::TheEventHandlers const __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::getTheDefaultEventHandlers(void)" (?getTheDefaultEventHandlers@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@SA?BUTheEventHandlers@12@XZ) referenced in function "protected: __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>(char const *,char const *,class parameters::ParamsVector &,struct parameters::ParamState,struct parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::TheEventHandlers const &,enum parameters::ParamType)" (??0?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@IEAA@PEBD0AEAVParamsVector@1@UParamState@1@AEBUTheEventHandlers@01@W4ParamType@1@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: static struct parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::TheEventHandlers const __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::getTheDefaultEventHandlers(void)" (?getTheDefaultEventHandlers@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@SA?BUTheEventHandlers@12@XZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::pop_historic_event(int)" (?pop_historic_event@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAAXH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::pop_historic_event(int)" (?pop_historic_event@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEBAHXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::clear_history(void)" (?clear_history@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@MEAAXXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::clear_history(void)" (?clear_history@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::set_value(class std::span<char,-1>)" (?set_value@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::set_value(class std::span<char,-1>)" (?set_value@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: static struct parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::TheEventHandlers const __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::getTheDefaultEventHandlers(void)" (?getTheDefaultEventHandlers@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@SA?BUTheEventHandlers@12@XZ) referenced in function "protected: __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>(char const *,char const *,class parameters::ParamsVector &,struct parameters::ParamState,struct parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::TheEventHandlers const &,enum parameters::ParamType)" (??0?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@IEAA@PEBD0AEAVParamsVector@1@UParamState@1@AEBUTheEventHandlers@01@W4ParamType@1@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: static struct parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::TheEventHandlers const __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::getTheDefaultEventHandlers(void)" (?getTheDefaultEventHandlers@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@SA?BUTheEventHandlers@12@XZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::pop_historic_event(int)" (?pop_historic_event@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAAXH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::pop_historic_event(int)" (?pop_historic_event@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEBAHXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::clear_history(void)" (?clear_history@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@MEAAXXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::clear_history(void)" (?clear_history@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::set_value(class std::span<char,-1>)" (?set_value@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::set_value(class std::span<char,-1>)" (?set_value@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: static struct parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::TheEventHandlers const __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::getTheDefaultEventHandlers(void)" (?getTheDefaultEventHandlers@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@SA?BUTheEventHandlers@12@XZ) referenced in function "protected: __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>(char const *,char const *,class parameters::ParamsVector &,struct parameters::ParamState,struct parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::TheEventHandlers const &,enum parameters::ParamType)" (??0?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@IEAA@PEBD0AEAVParamsVector@1@UParamState@1@AEBUTheEventHandlers@01@W4ParamType@1@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: static struct parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::TheEventHandlers const __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::getTheDefaultEventHandlers(void)" (?getTheDefaultEventHandlers@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@SA?BUTheEventHandlers@12@XZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::pop_historic_event(int)" (?pop_historic_event@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAAXH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::pop_historic_event(int)" (?pop_historic_event@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEBAHXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::clear_history(void)" (?clear_history@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@MEAAXXZ)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::clear_history(void)" (?clear_history@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::set_value(class std::span<char,-1>)" (?set_value@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::set_value(class std::span<char,-1>)" (?set_value@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294>::pop_historic_event(int)" (?pop_historic_event@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294>::clear_history(void)" (?clear_history@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294>::set_value(class std::span<char,-1>)" (?set_value@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295>::pop_historic_event(int)" (?pop_historic_event@?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295>::clear_history(void)" (?clear_history@?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295>::set_value(class std::span<char,-1>)" (?set_value@?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296>::pop_historic_event(int)" (?pop_historic_event@?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296>::clear_history(void)" (?clear_history@?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296>::set_value(class std::span<char,-1>)" (?set_value@?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297>::pop_historic_event(int)" (?pop_historic_event@?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297>::clear_history(void)" (?clear_history@?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297>::set_value(class std::span<char,-1>)" (?set_value@?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290>::pop_historic_event(int)" (?pop_historic_event@?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290>::clear_history(void)" (?clear_history@?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290>::set_value(class std::span<char,-1>)" (?set_value@?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291>::pop_historic_event(int)" (?pop_historic_event@?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291>::clear_history(void)" (?clear_history@?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291>::set_value(class std::span<char,-1>)" (?set_value@?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292>::pop_historic_event(int)" (?pop_historic_event@?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292>::clear_history(void)" (?clear_history@?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292>::set_value(class std::span<char,-1>)" (?set_value@?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293>::pop_historic_event(int)" (?pop_historic_event@?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293>::clear_history(void)" (?clear_history@?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293>::set_value(class std::span<char,-1>)" (?set_value@?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481>::push_historic_event(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event@?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481>::push_historic_event_if_not_yet_current(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?push_historic_event_if_not_yet_current@?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@UEAAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual void __cdecl parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481>::pop_historic_event(int)" (?pop_historic_event@?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@UEAAXH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual int __cdecl parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481>::get_current_historic_event_index(void)const " (?get_current_historic_event_index@?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@UEBAHXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual struct parameters::Param::HistoryRecordBase const & __cdecl parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481>::get_current_basic_historic_event(int)" (?get_current_basic_historic_event@?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@UEAAAEBUHistoryRecordBase@Param@2@H@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::vector<struct parameters::Param::HistoryRecordBase,class std::allocator<struct parameters::Param::HistoryRecordBase> > __cdecl parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481>::get_basic_historic_statistics(int,int)" (?get_basic_historic_statistics@?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@UEAA?AV?$vector@UHistoryRecordBase@Param@parameters@@V?$allocator@UHistoryRecordBase@Param@parameters@@@std@@@std@@HH@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "protected: virtual void __cdecl parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481>::clear_history(void)" (?clear_history@?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@MEAAXXZ)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual class std::span<char,-1> __cdecl parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481>::value_str(class std::span<char,-1>,enum parameters::ValueFetchPurpose)const " (?value_str@?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@UEBA?AV?$span@D$0?0@std@@V34@W4ValueFetchPurpose@2@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481>::set_value(class std::span<char,-1>)" (?set_value@?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@UEAA_NV?$span@D$0?0@std@@@Z)
1>zero-disambig-main.obj : error LNK2001: unresolved external symbol "public: virtual bool __cdecl parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481>::set_value(class std::basic_string_view<char,struct std::char_traits<char> >)" (?set_value@?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@UEAA_NV?$basic_string_view@DU?$char_traits@D@std@@@std@@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249> * __cdecl parameters::ParamsVectorSet::find<class parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249> >(char const *)const " (??$find@V?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: class parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249> * __cdecl parameters::ParamsVectorSet::find<class parameters::VectorTypedParam<float,struct parameters::BasicVectorParamParseAssistant,53249> >(char const *)const " (??$find@V?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$VectorTypedParam@MUBasicVectorParamParseAssistant@parameters@@$0NAAB@@1@PEBD@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250> * __cdecl parameters::ParamsVectorSet::find<class parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250> >(char const *)const " (??$find@V?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: class parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250> * __cdecl parameters::ParamsVectorSet::find<class parameters::VectorTypedParam<double,struct parameters::BasicVectorParamParseAssistant,53250> >(char const *)const " (??$find@V?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$VectorTypedParam@NUBasicVectorParamParseAssistant@parameters@@$0NAAC@@1@PEBD@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961> * __cdecl parameters::ParamsVectorSet::find<class parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961> >(char const *)const " (??$find@V?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: class parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961> * __cdecl parameters::ParamsVectorSet::find<class parameters::VectorTypedParam<bool,struct parameters::BasicVectorParamParseAssistant,40961> >(char const *)const " (??$find@V?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$VectorTypedParam@_NUBasicVectorParamParseAssistant@parameters@@$0KAAB@@1@PEBD@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057> * __cdecl parameters::ParamsVectorSet::find<class parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057> >(char const *)const " (??$find@V?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: class parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057> * __cdecl parameters::ParamsVectorSet::find<class parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057> >(char const *)const " (??$find@V?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@1@PEBD@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153> * __cdecl parameters::ParamsVectorSet::find<class parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153> >(char const *)const " (??$find@V?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>SurplusParamsVector.obj : error LNK2001: unresolved external symbol "public: class parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153> * __cdecl parameters::ParamsVectorSet::find<class parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153> >(char const *)const " (??$find@V?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@1@PEBD@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481> * __cdecl parameters::ParamsVectorSet::find<class parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481> >(char const *)const " (??$find@V?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::ValueTypedParam<float,struct parameters::BasicValueParamParseAssistant,20481>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$ValueTypedParam@MUBasicValueParamParseAssistant@parameters@@$0FAAB@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293> * __cdecl parameters::ParamsVectorSet::find<class parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293> >(char const *)const " (??$find@V?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::SmallValueTypedParam<unsigned short,struct parameters::BasicValueParamParseAssistant,12293>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$SmallValueTypedParam@GUBasicValueParamParseAssistant@parameters@@$0DAAF@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292> * __cdecl parameters::ParamsVectorSet::find<class parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292> >(char const *)const " (??$find@V?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::SmallValueTypedParam<short,struct parameters::BasicValueParamParseAssistant,12292>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$SmallValueTypedParam@FUBasicValueParamParseAssistant@parameters@@$0DAAE@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291> * __cdecl parameters::ParamsVectorSet::find<class parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291> >(char const *)const " (??$find@V?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::SmallValueTypedParam<unsigned char,struct parameters::BasicValueParamParseAssistant,12291>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$SmallValueTypedParam@EUBasicValueParamParseAssistant@parameters@@$0DAAD@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290> * __cdecl parameters::ParamsVectorSet::find<class parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290> >(char const *)const " (??$find@V?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::SmallValueTypedParam<signed char,struct parameters::BasicValueParamParseAssistant,12290>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$SmallValueTypedParam@CUBasicValueParamParseAssistant@parameters@@$0DAAC@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297> * __cdecl parameters::ParamsVectorSet::find<class parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297> >(char const *)const " (??$find@V?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::ValueTypedParam<unsigned __int64,struct parameters::BasicValueParamParseAssistant,12297>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$ValueTypedParam@_KUBasicValueParamParseAssistant@parameters@@$0DAAJ@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296> * __cdecl parameters::ParamsVectorSet::find<class parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296> >(char const *)const " (??$find@V?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::ValueTypedParam<__int64,struct parameters::BasicValueParamParseAssistant,12296>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$ValueTypedParam@_JUBasicValueParamParseAssistant@parameters@@$0DAAI@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295> * __cdecl parameters::ParamsVectorSet::find<class parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295> >(char const *)const " (??$find@V?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::ValueTypedParam<unsigned int,struct parameters::BasicValueParamParseAssistant,12295>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$ValueTypedParam@IUBasicValueParamParseAssistant@parameters@@$0DAAH@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>zero-disambig-main.obj : error LNK2019: unresolved external symbol "public: class parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294> * __cdecl parameters::ParamsVectorSet::find<class parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294> >(char const *)const " (??$find@V?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@@ParamsVectorSet@parameters@@QEBAPEAV?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@1@PEBD@Z) referenced in function "public: virtual void __cdecl parameters::ValueTypedParam<int,struct parameters::BasicValueParamParseAssistant,12294>::ResetToDefault(class parameters::ParamsVectorSet const *)" (?ResetToDefault@?$ValueTypedParam@HUBasicValueParamParseAssistant@parameters@@$0DAAG@@parameters@@UEAAXPEBVParamsVectorSet@2@@Z)
1>ParamArrayType_NumericBaseType.obj : error LNK2019: unresolved external symbol "void __cdecl parameters::diagnostics_error(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?diagnostics_error@parameters@@YAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z) referenced in function "void __cdecl parameters::IntSetParam_ParamOnParseFunction(class parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057> &,class std::vector<int,class std::allocator<int> > &,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,unsigned int &)" (?IntSetParam_ParamOnParseFunction@parameters@@YAXAEAV?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@1@AEAV?$vector@HV?$allocator@H@std@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@4@AEAI@Z)
1>ParamCoreType_Boolean.obj : error LNK2001: unresolved external symbol "void __cdecl parameters::diagnostics_error(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?diagnostics_error@parameters@@YAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>ParamCoreType_FloatingPoint.obj : error LNK2001: unresolved external symbol "void __cdecl parameters::diagnostics_error(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?diagnostics_error@parameters@@YAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>ParamCoreType_Integer.obj : error LNK2001: unresolved external symbol "void __cdecl parameters::diagnostics_error(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &)" (?diagnostics_error@parameters@@YAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z)
1>ReportFile.obj : error LNK2019: unresolved external symbol "public: class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl parameters::Param::value_type_str(void)const " (?value_type_str@Param@parameters@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ) referenced in function "public: void __cdecl parameters::ReportWriter::WriteParamInfoLine(class parameters::Param const &,enum parameters::ReportWriter::ParamInfoElement)" (?WriteParamInfoLine@ReportWriter@parameters@@QEAAXAEBVParam@2@W4ParamInfoElement@12@@Z)
1>ParamArrayType_NumericBaseType.obj : error LNK2001: unresolved external symbol "public: class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl parameters::Param::value_type_str(void)const " (?value_type_str@Param@parameters@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ)
1>ParamCoreType_Boolean.obj : error LNK2001: unresolved external symbol "public: class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl parameters::Param::value_type_str(void)const " (?value_type_str@Param@parameters@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ)
1>ParamCoreType_FloatingPoint.obj : error LNK2001: unresolved external symbol "public: class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl parameters::Param::value_type_str(void)const " (?value_type_str@Param@parameters@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ)
1>ParamCoreType_Integer.obj : error LNK2001: unresolved external symbol "public: class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl parameters::Param::value_type_str(void)const " (?value_type_str@Param@parameters@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ)
1>ParamArrayType_NumericBaseType.obj : error LNK2019: unresolved external symbol "public: static struct parameters::BasicVectorParamParseAssistant & __cdecl parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057>::get_assistant(void)" (?get_assistant@?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@parameters@@SAAEAUBasicVectorParamParseAssistant@2@XZ) referenced in function "class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl parameters::IntSetParam_ParamOnFormatFunction(class parameters::VectorTypedParam<int,struct parameters::BasicVectorParamParseAssistant,45057> const &,class std::vector<int,class std::allocator<int> > const &,class std::vector<int,class std::allocator<int> > const &,enum parameters::ValueFetchPurpose)" (?IntSetParam_ParamOnFormatFunction@parameters@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AEBV?$VectorTypedParam@HUBasicVectorParamParseAssistant@parameters@@$0LAAB@@1@AEBV?$vector@HV?$allocator@H@std@@@3@1W4ValueFetchPurpose@1@@Z)
1>ParamArrayType_StringBaseType.obj : error LNK2019: unresolved external symbol "public: static struct parameters::BasicVectorParamParseAssistant & __cdecl parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153>::get_assistant(void)" (?get_assistant@?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@parameters@@SAAEAUBasicVectorParamParseAssistant@2@XZ) referenced in function "class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl parameters::StringSetParam_ParamOnFormatFunction(class parameters::VectorTypedParam<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,struct parameters::BasicVectorParamParseAssistant,49153> const &,class std::vector<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,class std::allocator<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > > > const &,class std::vector<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,class std::allocator<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > > > const &,enum parameters::ValueFetchPurpose)" (?StringSetParam_ParamOnFormatFunction@parameters@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AEBV?$VectorTypedParam@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@UBasicVectorParamParseAssistant@parameters@@$0MAAB@@1@AEBV?$vector@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@3@1W4ValueFetchPurpose@1@@Z)
1>ParamBaseType.obj : error LNK2019: unresolved external symbol "protected: virtual void __cdecl parameters::Param::clear_history(void)" (?clear_history@Param@parameters@@MEAAXXZ) referenced in function "public: virtual __cdecl parameters::Param::~Param(void)" (??1Param@parameters@@UEAA@XZ)
1>Z:\lib\tooling\qiqqa\MuPDF\platform\win32\bin\Debug-Unicode-64bit-x64\libparameters_example_zeroing.exe : fatal error LNK1120: 202 unresolved externals
========== Build: 0 succeeded, 1 failed, 6 up-to-date, 0 skipped ==========
========== Build completed at 20:37 and took 01,877 seconds ==========






*/


