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

#if 01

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
#endif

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

#if 01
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
#endif

	// ... time to test our vector-based parameters for real, then, eh?
	// starting with their initializerlist way of getting initialized.

	StringSetParam qflag14({"a", "b", "c"}, "bla", "bla");
	IntSetParam qflag15({0, 1, 2, 3, 4, 5}, "bla", "bla");
	BoolSetParam qflag16({false, false, false, true, true, true, false}, "bla", "bla");
	DoubleSetParam qflag17({1.0, -2.0, 3.0, -4.0, 5.0, -6.0}, "bla", "bla");
	FloatSetParam qflag18({1.0f, -2.0f, 3.0f, -4.0f, 5.0f, -6.0f}, "bla", "bla");
	// and now with a bit of minimal variation in the type...
#if 0       
	StringSetParam qflag14a({u8"a", u8"b", u8"c"}, "bla", "bla");
	StringSetParam qflag14b(std::vector<std::string>{u8"a", u8"b", u8"c"}, "bla", "bla");
#endif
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
	// This bugger should also be able to properly with the dreaded 0(zero).
	//
	// DO NOTE that `.set_value()` is the PARSED setter which wishes
	// to receive a STRING. See `.set_raw_value()` further below for
	// the direct-to-parameter TYPED write op.

	flag1.set_value(0);
	flag2.set_value(0);
	flag3.set_value(0);
	flag4.set_value(0);
	flag5.set_value(0);
	flag6.set_value(0);
	flag7.set_value(0);
	flag8.set_value(0);
	flag9.set_value(0);
	flag10.set_value(0);
	flag11.set_value(0);
	flag12.set_value(0);
	flag13.set_value(0);
	flag14.set_value(0);
	flag15.set_value(0);
	flag16.set_value(0);
	flag17.set_value(0);
	flag18.set_value(0);

	// assignment operator: ditto as above, except
	// this of course is a direct, TYPED, write.

	flag1 = 0;
	flag2 = 0;
	flag3 = 0;
	flag4 = 0;
	flag5 = 0;
	flag6 = 0;
	flag7 = 0;
	flag8 = 0;
	flag9 = 0;
	flag10 = 0;
	flag11 = 0;
	flag12 = 0;
	flag13 = 0;
	flag14 = 0;
	flag15 = 0;
	flag16 = 0;
	flag17 = 0;
	flag18 = 0;

	// and thenthis one (`.set_raw_value()`) is the regular
	// TYPED parameter setter.
	//
	// typed or not, this one whould be able to deal properly
	// with any literal 0(zero).

	flag1.set_raw_value(0);
	flag2.set_raw_value(0);
#if 0
	flag3.set_raw_value(0);
#else
	flag3.set_raw_value("0");
#endif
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
#if 0
	flag14.set_raw_value(0);
#else
	flag14.set_raw_value({});
#endif
#if 0
	flag15.set_raw_value(0);
#else
	flag15.set_raw_value({});
#endif
#if 0
	flag16.set_raw_value(0);
#else
	flag16.set_raw_value({});
#endif
#if 0
	flag17.set_raw_value(0);
#else
	flag17.set_raw_value({});
#endif
#if 0
	flag18.set_raw_value(0);
#else
	flag18.set_raw_value({});
#endif

	std::cout << std::format("\n\nParameter values:\n\n  flag1 = {}\n  flag2 = {}\n  flag3 = \"{}\"\n  flag4 = {}\n\n", flag1.value(), flag2.value(), flag3.value(), flag4.value());

	// now setting up each parameter with a stringvalue-to-be-parsed.
	// So of these mothers are supposed to NOT accept the input as is:
	// we're after compiler behaviour here, so we feed them the same
	// basic C string, each and and everyone...

	flag1.set_value("7");
	flag2.set_value("7");
	flag3.set_value("7");
	flag4.set_value("7");
	flag5.set_value("7");
	flag6.set_value("7");
	flag7.set_value("7");
	flag8.set_value("7");
	flag9.set_value("7");
	flag10.set_value("7");
	flag11.set_value("7");
	flag12.set_value("7");
	flag13.set_value("7");
	flag14.set_value("7");
	flag15.set_value("7");
	flag16.set_value("7");
	flag17.set_value("7");
	flag18.set_value("7");

	// testing `operator =` with some direct literal value setting...

	flag1 = !!7;
	flag2 = 7;
	flag3 = "7";
	flag4 = 7;
	flag5 = 7;
	flag6 = 7;
	flag7 = 7;
	flag8 = 7;
	flag9 = 7;
	flag10 = 7;
	flag11 = 7;
	flag12 = 7;
	flag13 = 7;
	flag14 = {"7", "8"};
	flag15 = {7, 8};
	flag16 = {!!7, false, true};
	flag17 = {7, 8, 2.1719};
	flag18 = {7, 8, 3.1415};

	// ditto, but now using the `.set_raw_value()` API which is
	// the one that is supposed to deal with this stuff from the start...

	flag1.set_raw_value(!!7);
	flag2.set_raw_value(7);
#if 0
	flag3.set_raw_value(7);
#else
	flag3.set_raw_value("7");
#endif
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
#if 0
	flag14.set_raw_value(7);
#else
	flag14.set_raw_value({"7", "8"});
#endif
#if 0
	flag15.set_raw_value(7);
#else
	flag15.set_raw_value({7, 8});
#endif
#if 0
	flag16.set_raw_value(7);
#else
	flag16.set_raw_value({true, false});
#endif
#if 0
	flag17.set_raw_value(7);
#else
	flag17.set_raw_value({7, 8, 9});
#endif
#if 0
	flag18.set_raw_value(7);
#else
	flag18.set_raw_value({7, 8, 1e3});
#endif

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

	BoolParam *srplflag1 = surplus.add(false, "surpplus1", "bla");
	IntParam *srplflag2 = surplus.add(1, "surpplus1", "bla");
	StringParam *srplflag3 = surplus.add("ugh", "surpplus1", "bla");
	DoubleParam *srplflag4 = surplus.add(0.0, "surpplus1", "bla");

#if 0 // we don't offer these: all are IntParam type when created dynamically.
	Int32Param *srplflag5 = surplus.add(int32_t{1}, "surpplus1", "bla");
	UInt32Param *srplflag6 = surplus.add(uin32_t{1}, "surpplus1", "bla");
	Int64Param *srplflag7 = surplus.add(int64_t{1}, "surpplus1", "bla");
	UInt64Param *srplflag8 = surplus.add(uint64_t{1}, "surpplus1", "bla");
	Int8Param *srplflag9 = surplus.add(int8_t{1}, "surpplus1", "bla");
	UInt8Param *srplflag10 = surplus.add(uint8_t{1}, "surpplus1", "bla");
	Int16Param *srplflag11 = surplus.add(int16_t{1}, "surpplus1", "bla");
	UInt16Param *srplflag12 = surplus.add(uint16_t{1}, "surpplus1", "bla");
	// ditto for FloatParam --> DoubleParam
	FloatParam *srplflag13 = surplus.add(1.0f, "surpplus1", "bla");
#endif

#if 0
	StringSetParam *srplflag14 = surplus.add({"a", "b", "?"}, "surpplus1", "bla");
	IntSetParam *srplflag15 = surplus.add({1, 2, 7, 8, 9}, "surpplus1", "bla");
	BoolSetParam *srplflag16 = surplus.add({false, false, true, true, true}, "surpplus1", "bla");
	DoubleSetParam *srplflag17 = surplus.add({1.0, -2.0, 3.0}, "surpplus1", "bla");
	FloatSetParam *srplflag18 = surplus.add({-1.0f, -10.0f, -100.0f}, "surpplus1", "bla");
#endif
	StringSetParam *srplflag14a = surplus.add(std::vector<std::string>{"a", "b", "?"}, "surpplus1", "bla");
	IntSetParam *srplflag15a = surplus.add(std::vector<int>{1, 2, 7, 8, 9}, "surpplus1", "bla");
	BoolSetParam *srplflag16a = surplus.add(std::vector<bool>{false, false, true, true, true}, "surpplus1", "bla");
	DoubleSetParam *srplflag17a = surplus.add(std::vector<double>{1.0, -2.0, 3.0}, "surpplus1", "bla");
	FloatSetParam *srplflag18a = surplus.add(std::vector<float>{-1.0f, -10.0f, -100.0f}, "surpplus1", "bla");

	// -------------------------------------------------------------------------------------

	// now let's make sure the compiler cannot optimize-away any of those test parameters we constructed
	// above and do something crazy unexpected: we're going to *transfer their ownership* from the
	// *implied* global parameter manager to a app-local one we declared at the top of this source file:

	auto& mgr = ParamsManager();
	// generated using
	//         cat zero-disambig-main.cpp | tr ' \t\r{}[](),.<>:;&*!+' '\n' | sort -u | grep flag | xargs -I XXX echo 'mgr.add(XXX);' >> zero-disambig-main.cpp
	// and a quick bit of manual editing:
	mgr.add(cflag1);
	mgr.add(cflag10);
	mgr.add(cflag11);
	mgr.add(cflag12);
	mgr.add(cflag13);
	mgr.add(cflag14);
	mgr.add(cflag15);
	mgr.add(cflag16);
	mgr.add(cflag17);
	mgr.add(cflag18);
	mgr.add(cflag1a);
	mgr.add(cflag2);
	mgr.add(cflag3);
	mgr.add(cflag3a);
	mgr.add(cflag4);
	mgr.add(cflag5);
	mgr.add(cflag6);
	mgr.add(cflag7);
	mgr.add(cflag8);
	mgr.add(cflag9);
	mgr.add(flag1);
	mgr.add(flag10);
	mgr.add(flag11);
	mgr.add(flag12);
	mgr.add(flag13);
	mgr.add(flag14);
	mgr.add(flag14a);
	mgr.add(flag15);
	mgr.add(flag15a);
	mgr.add(flag16);
	mgr.add(flag16a);
	mgr.add(flag17);
	mgr.add(flag17a);
	mgr.add(flag18);
	mgr.add(flag18a);
	mgr.add(flag1a);
	mgr.add(flag2);
	mgr.add(flag3);
	mgr.add(flag3a);
	mgr.add(flag3b);
	mgr.add(flag4);
	mgr.add(flag5);
	mgr.add(flag6);
	mgr.add(flag7);
	mgr.add(flag8);
	mgr.add(flag9);
	mgr.add(lqflag14);
	mgr.add(lqflag15);
	mgr.add(lqflag16);
	mgr.add(lqflag17);
	mgr.add(lqflag18);
	mgr.add(qflag14);
	mgr.add(qflag15);
	mgr.add(qflag15a);
	mgr.add(qflag16);
	mgr.add(qflag16a);
	mgr.add(qflag17);
	mgr.add(qflag17a);
	mgr.add(qflag17b);
	mgr.add(qflag18);
	mgr.add(qflag18a);
	mgr.add(qflag18b);
	mgr.add(rqflag14);
	mgr.add(rqflag15);
	mgr.add(rqflag16);
	mgr.add(rqflag17);
	mgr.add(rqflag18);
	mgr.add(sflag1);
	mgr.add(sflag10);
	mgr.add(sflag11);
	mgr.add(sflag12);
	mgr.add(sflag13);
	mgr.add(sflag14);
	mgr.add(sflag15);
	mgr.add(sflag16);
	mgr.add(sflag17);
	mgr.add(sflag18);
	mgr.add(sflag2);
	mgr.add(sflag3);
	mgr.add(sflag4);
	mgr.add(sflag5);
	mgr.add(sflag6);
	mgr.add(sflag7);
	mgr.add(sflag8);
	mgr.add(sflag9);
	mgr.add(srplflag1);
	mgr.add(srplflag14a);
	mgr.add(srplflag15a);
	mgr.add(srplflag16a);
	mgr.add(srplflag17a);
	mgr.add(srplflag18a);
	mgr.add(srplflag2);
	mgr.add(srplflag3);
	mgr.add(srplflag4);
	mgr.add(tqflag14);
	mgr.add(tqflag15);
	mgr.add(tqflag16);
	mgr.add(tqflag17);
	mgr.add(tqflag18);
	mgr.add(vflag1);
	mgr.add(vflag10);
	mgr.add(vflag11);
	mgr.add(vflag12);
	mgr.add(vflag13);
	mgr.add(vflag14);
	mgr.add(vflag15);
	mgr.add(vflag16);
	mgr.add(vflag17);
	mgr.add(vflag18);
	mgr.add(vflag2);
	mgr.add(vflag3);
	mgr.add(vflag4);
	mgr.add(vflag5);
	mgr.add(vflag6);
	mgr.add(vflag7);
	mgr.add(vflag8);
	mgr.add(vflag9);
	mgr.add(xflag1);
	mgr.add(xflag10);
	mgr.add(xflag11);
	mgr.add(xflag12);
	mgr.add(xflag13);
	mgr.add(xflag14);
	mgr.add(xflag15);
	mgr.add(xflag16);
	mgr.add(xflag17);
	mgr.add(xflag18);
	mgr.add(xflag2);
	mgr.add(xflag3);
	mgr.add(xflag4);
	mgr.add(xflag5);
	mgr.add(xflag6);
	mgr.add(xflag7);
	mgr.add(xflag8);
	mgr.add(xflag9);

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

