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

#define TEST_COMPILE_FAIL(stmt)				TEST_COMPILE_FAIL_C(__COUNTER__, stmt)


using namespace parameters;

static ParamsVector &ParamsManager(void) {
    static ParamsVector global_params("activity-callbacks"); // static auto-inits at startup
    return global_params;
}

#define MK_NUM2STR(n)				#n
#define MK_CATSTR(a, b)				a /* ## */ b
#define MK_CATSTR_L0(a, b)			MK_CATSTR(a, b)
#define MK_CATSTR_EX(a, b)			MK_CATSTR_L0(a, MK_NUM2STR(b))

#define MK_VAR_NAME()				MK_CATSTR_EX("daf_", __LINE__)
#define MK_SURPLUS_VAR_NAME()		MK_CATSTR_EX("surplus_", __LINE__)


#if defined(BUILD_MONOLITHIC)
#define main param_null_and_zero_disambiguation_example_main
#endif

extern "C"
int main(void) {

    // the value 0 -- which in C++ also is *automatically* interpreted as nullptr,
    // making for some serious fun when you have type-overloaded constructors like we do.

    BoolParam flag1(0, MK_VAR_NAME(), "bla");
    BoolParam flag1a(bool(0), MK_VAR_NAME(), "bla");
    IntParam flag2(0, MK_VAR_NAME(), "bla");
    StringParam flag3a(0, MK_VAR_NAME(), "bla");
    StringParam flag3b({}, MK_VAR_NAME(), "bla");
    StringParam flag3(std::string{}, MK_VAR_NAME(), "bla");
    DoubleParam flag4(0.0, MK_VAR_NAME(), "bla");

    Int32Param flag5(0, MK_VAR_NAME(), "bla");
    UInt32Param flag6(0, MK_VAR_NAME(), "bla");
    Int64Param flag7(0, MK_VAR_NAME(), "bla");
    UInt64Param flag8(0, MK_VAR_NAME(), "bla");
    Int8Param flag9(0, MK_VAR_NAME(), "bla");
    UInt8Param flag10(0, MK_VAR_NAME(), "bla");
    Int16Param flag11(0, MK_VAR_NAME(), "bla");
    UInt16Param flag12(0, MK_VAR_NAME(), "bla");

    FloatParam flag13(0, MK_VAR_NAME(), "bla");

    StringSetParam flag14(0, MK_VAR_NAME(), "bla");
    IntSetParam flag15(0, MK_VAR_NAME(), "bla");
    BoolSetParam flag16(0, MK_VAR_NAME(), "bla");
    DoubleSetParam flag17(0, MK_VAR_NAME(), "bla");
    FloatSetParam flag18(0, MK_VAR_NAME(), "bla");

    // > ASIDE:
    // > and a bit of initializer list just to make set of declared variables complete right now:
    // > this is the first bunch of template instantiations being tested by the compiler so I want to
    // > see one of each PASS, at least!
    StringSetParam flag14a({""}, MK_VAR_NAME(), "bla");
    IntSetParam flag15a({0}, MK_VAR_NAME(), "bla");
    BoolSetParam flag16a({0}, MK_VAR_NAME(), "bla");
    DoubleSetParam flag17a({0}, MK_VAR_NAME(), "bla");
    FloatSetParam flag18a({0}, MK_VAR_NAME(), "bla");

    // The 'modern' variant of zero/empty: `{}`, which works for
    // regular basic types, e.g. `int var{}` === `int var = 0`

    BoolParam cflag1({}, MK_VAR_NAME(), "bla");
    BoolParam cflag1a(bool{}, MK_VAR_NAME(), "bla");
    IntParam cflag2({}, MK_VAR_NAME(), "bla");
    StringParam cflag3a({}, MK_VAR_NAME(), "bla");
    StringParam cflag3(std::string{}, MK_VAR_NAME(), "bla");
    DoubleParam cflag4({}, MK_VAR_NAME(), "bla");

    Int32Param cflag5({}, MK_VAR_NAME(), "bla");
    UInt32Param cflag6({}, MK_VAR_NAME(), "bla");
    Int64Param cflag7({}, MK_VAR_NAME(), "bla");
    UInt64Param cflag8({}, MK_VAR_NAME(), "bla");
    Int8Param cflag9({}, MK_VAR_NAME(), "bla");
    UInt8Param cflag10({}, MK_VAR_NAME(), "bla");
    Int16Param cflag11({}, MK_VAR_NAME(), "bla");
    UInt16Param cflag12({}, MK_VAR_NAME(), "bla");

    FloatParam cflag13({}, MK_VAR_NAME(), "bla");

    StringSetParam cflag14({}, MK_VAR_NAME(), "bla");
    IntSetParam cflag15({}, MK_VAR_NAME(), "bla");
    BoolSetParam cflag16({}, MK_VAR_NAME(), "bla");
    DoubleSetParam cflag17({}, MK_VAR_NAME(), "bla");
    FloatSetParam cflag18({}, MK_VAR_NAME(), "bla");

    // As we're also accepting a 'value string' instead of the (typed) value
    // itself, in which case we'll be parsing this bugger into the typed value,
    // we need to test this and make sure it travels through the `const char *`
    // constructor flavour...

    BoolParam sflag1("0", MK_VAR_NAME(), "bla");
    IntParam sflag2("0", MK_VAR_NAME(), "bla");
    StringParam sflag3("0", MK_VAR_NAME(), "bla");
    DoubleParam sflag4("0", MK_VAR_NAME(), "bla");

    Int32Param sflag5("0", MK_VAR_NAME(), "bla");
    UInt32Param sflag6("0", MK_VAR_NAME(), "bla");
    Int64Param sflag7("0", MK_VAR_NAME(), "bla");
    UInt64Param sflag8("0", MK_VAR_NAME(), "bla");
    Int8Param sflag9("0", MK_VAR_NAME(), "bla");
    UInt8Param sflag10("0", MK_VAR_NAME(), "bla");
    Int16Param sflag11("0", MK_VAR_NAME(), "bla");
    UInt16Param sflag12("0", MK_VAR_NAME(), "bla");

    FloatParam sflag13("0", MK_VAR_NAME(), "bla");

    StringSetParam sflag14("0", MK_VAR_NAME(), "bla");
    IntSetParam sflag15("0", MK_VAR_NAME(), "bla");
    BoolSetParam sflag16("0", MK_VAR_NAME(), "bla");
    DoubleSetParam sflag17("0", MK_VAR_NAME(), "bla");
    FloatSetParam sflag18("0", MK_VAR_NAME(), "bla");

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
    BoolParam vflag1(&v1, MK_VAR_NAME(), "bla");
    int v2 = 0;
    IntParam vflag2(&v2, MK_VAR_NAME(), "bla");
    std::string v3{};
    StringParam vflag3(&v3, MK_VAR_NAME(), "bla");
    double v4 = 0.0;
    DoubleParam vflag4(&v4, MK_VAR_NAME(), "bla");

    int32_t v5 = 0;
    Int32Param vflag5(&v5, MK_VAR_NAME(), "bla");
    uint32_t v6 = 0;
    UInt32Param vflag6(&v6, MK_VAR_NAME(), "bla");
    int64_t v7 = 0;
    Int64Param vflag7(&v7, MK_VAR_NAME(), "bla");
    uint64_t v8 = 0;
    UInt64Param vflag8(&v8, MK_VAR_NAME(), "bla");
    int8_t v9 = 0;
    Int8Param vflag9(&v9, MK_VAR_NAME(), "bla");
    uint8_t v10 = 0;
    UInt8Param vflag10(&v10, MK_VAR_NAME(), "bla");
    int16_t v11 = 0;
    Int16Param vflag11(&v11, MK_VAR_NAME(), "bla");
    uint16_t v12 = 0;
    UInt16Param vflag12(&v12, MK_VAR_NAME(), "bla");

    float v13 = 0.0;
    FloatParam vflag13(&v13, MK_VAR_NAME(), "bla");

    std::vector<std::string> v14;
    StringSetParam vflag14(&v14, MK_VAR_NAME(), "bla");
    std::vector<int> v15;
    IntSetParam vflag15(&v15, MK_VAR_NAME(), "bla");
    std::vector<bool> v16;
    BoolSetParam vflag16(&v16, MK_VAR_NAME(), "bla");
    std::vector<double> v17;
    DoubleSetParam vflag17(&v17, MK_VAR_NAME(), "bla");
    std::vector<float> v18;
    FloatSetParam vflag18(&v18, MK_VAR_NAME(), "bla");

    // now init them using nullptr: this should be accepted

    BoolParam xflag1(nullptr, MK_VAR_NAME(), "bla");
    IntParam xflag2(nullptr, MK_VAR_NAME(), "bla");
    StringParam xflag3(nullptr, MK_VAR_NAME(), "bla");
    DoubleParam xflag4(nullptr, MK_VAR_NAME(), "bla");

    Int32Param xflag5(nullptr, MK_VAR_NAME(), "bla");
    UInt32Param xflag6(nullptr, MK_VAR_NAME(), "bla");
    Int64Param xflag7(nullptr, MK_VAR_NAME(), "bla");
    UInt64Param xflag8(nullptr, MK_VAR_NAME(), "bla");
    Int8Param xflag9(nullptr, MK_VAR_NAME(), "bla");
    UInt8Param xflag10(nullptr, MK_VAR_NAME(), "bla");
    Int16Param xflag11(nullptr, MK_VAR_NAME(), "bla");
    UInt16Param xflag12(nullptr, MK_VAR_NAME(), "bla");

    FloatParam xflag13(nullptr, MK_VAR_NAME(), "bla");

    StringSetParam xflag14(nullptr, MK_VAR_NAME(), "bla");
    IntSetParam xflag15(nullptr, MK_VAR_NAME(), "bla");
    BoolSetParam xflag16(nullptr, MK_VAR_NAME(), "bla");
    DoubleSetParam xflag17(nullptr, MK_VAR_NAME(), "bla");
    FloatSetParam xflag18(nullptr, MK_VAR_NAME(), "bla");

    // ... time to test our vector-based parameters for real, then, eh?
    // starting with their initializerlist way of getting initialized.

    StringSetParam qflag14({"a", "b", "c"}, MK_VAR_NAME(), "bla");
    IntSetParam qflag15({0, 1, 2, 3, 4, 5}, MK_VAR_NAME(), "bla");
    BoolSetParam qflag16({false, false, false, true, true, true, false}, MK_VAR_NAME(), "bla");
    DoubleSetParam qflag17({1.0, -2.0, 3.0, -4.0, 5.0, -6.0}, MK_VAR_NAME(), "bla");
    FloatSetParam qflag18({1.0f, -2.0f, 3.0f, -4.0f, 5.0f, -6.0f}, MK_VAR_NAME(), "bla");

    // and now with a bit of minimal variation in the type...
    TEST_COMPILE_FAIL(StringSetParam qflag14a({u8"a", u8"b", u8"c"}, MK_VAR_NAME(), "bla"));
    TEST_COMPILE_FAIL(StringSetParam qflag14b(std::vector<std::string>{u8"a", u8"b", u8"c"}, MK_VAR_NAME(), "bla"));

    IntSetParam qflag15a({0u, 1u, 2u, 3u, 4u, 5u}, MK_VAR_NAME(), "bla");
    BoolSetParam qflag16a({0, 0, 0, 1, 1, 1, 0}, MK_VAR_NAME(), "bla");
    DoubleSetParam qflag17a({1.0f, -2.0f, 3.0f, -4.0f, 5.0f, -6.0f}, MK_VAR_NAME(), "bla");
    FloatSetParam qflag18a({1.0, -2.0, 3.0, -4.0, 5.0, -6.0}, MK_VAR_NAME(), "bla");
    DoubleSetParam qflag17b({1, -2, 3, -4, 5, -6}, MK_VAR_NAME(), "bla");
    FloatSetParam qflag18b({1, -2, 3, -4, 5, -6}, MK_VAR_NAME(), "bla");

    // subjecting our vector params to further type grief: `const VecT &`

    StringSetParam tqflag14(std::vector<std::string>{"a", "b", "c"}, MK_VAR_NAME(), "bla");
    IntSetParam tqflag15(std::vector<int>{0, 1, 2, 3, 4, 5}, MK_VAR_NAME(), "bla");
    BoolSetParam tqflag16(std::vector<bool>{false, false, false, true, true, true, false}, MK_VAR_NAME(), "bla");
    DoubleSetParam tqflag17(std::vector<double>{1.0, -2.0, 3.0, -4.0, 5.0, -6.0}, MK_VAR_NAME(), "bla");
    FloatSetParam tqflag18(std::vector<float>{1.0f, -2.0f, 3.0f, -4.0f, 5.0f, -6.0f}, MK_VAR_NAME(), "bla");

    // and once more, through the parser behind `const char *`, but now 'for real'...

    StringSetParam lqflag14("a\nb\nc", MK_VAR_NAME(), "bla");
    IntSetParam lqflag15("0, 1, 2, 3, 4, 5", MK_VAR_NAME(), "bla");
    BoolSetParam lqflag16("false, No, 0, true, Yes, 1, F", MK_VAR_NAME(), "bla");
    DoubleSetParam lqflag17("1.0, -2.0, 3.0, -4.0, 5.0, -6.0", MK_VAR_NAME(), "bla");
    FloatSetParam lqflag18("1.0; -2.0; 3.0; -4.0; 5.0; -6.0f", MK_VAR_NAME(), "bla");

    // ... and more: `VecT *`

    std::vector<std::string> set14{"a", "b", "c"};
    StringSetParam rqflag14(&set14, MK_VAR_NAME(), "bla");
    std::vector<int> set15{0, 1, 2, 3, 4, 5};
    IntSetParam rqflag15(&set15, MK_VAR_NAME(), "bla");
    std::vector<bool> set16{false, false, false, true, true, true, false};
    BoolSetParam rqflag16(&set16, MK_VAR_NAME(), "bla");
    std::vector<double> set17{1.0, -2.0, 3.0, -4.0, 5.0, -6.0};
    DoubleSetParam rqflag17(&set17, MK_VAR_NAME(), "bla");
    std::vector<float> set18{1.0f, -2.0f, 3.0f, -4.0f, 5.0f, -6.0f};
    FloatSetParam rqflag18(&set18, MK_VAR_NAME(), "bla");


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

#if 0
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
#endif

    flag1.parse_value({});
    flag2.parse_value({});
    flag3.parse_value({});
    flag4.parse_value({});
    flag5.parse_value({});
    flag6.parse_value({});
    flag7.parse_value({});
    flag8.parse_value({});
    flag9.parse_value({});
    flag10.parse_value({});
    flag11.parse_value({});
    flag12.parse_value({});
    flag13.parse_value({});
    flag14.parse_value({});
    flag15.parse_value({});
    flag16.parse_value({});
    flag17.parse_value({});
    flag18.parse_value({});

    flag14.parse_vec_value({std::string{},std::string{},std::string{}});
    flag15.parse_vec_value({std::string{},std::string{},std::string{}});
    flag16.parse_vec_value({std::string{},std::string{},std::string{}});
    flag17.parse_vec_value({std::string{},std::string{},std::string{}});
    flag18.parse_vec_value({std::string{},std::string{},std::string{}});

    flag1.parse_value("");
    flag2.parse_value("");
    flag3.parse_value("");
    flag4.parse_value("");
    flag5.parse_value("");
    flag6.parse_value("");
    flag7.parse_value("");
    flag8.parse_value("");
    flag9.parse_value("");
    flag10.parse_value("");
    flag11.parse_value("");
    flag12.parse_value("");
    flag13.parse_value("");
    flag14.parse_value("");
    flag15.parse_value("");
    flag16.parse_value("");
    flag17.parse_value("");
    flag18.parse_value("");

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
    // Some of these mothers are supposed to NOT accept the input as is:
    // we're after compiler behaviour here, so we feed them the same
    // basic C string, each and everyone...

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

    // https://learn.microsoft.com/fr-fr/cpp/preprocessor/warning?view=msvc-170
#pragma warning(suppress: 4800 4305)   // warning C4800: Implicit conversion from 'int' to bool. Possible information loss, warning C4305: 'argument': truncation from 'int' to 'const T'
    flag1.set_raw_value(7);            // compiler WARNING: int to bool. (not treated as an error by the compiler, alas)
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

    BoolParam *srplflag1 = surplus.add(false, MK_SURPLUS_VAR_NAME(), "bla").get();
    IntParam *srplflag2 = surplus.add(1, MK_SURPLUS_VAR_NAME(), "bla").get();
    StringParam *srplflag3 = surplus.add("ugh", MK_SURPLUS_VAR_NAME(), "bla").get();
    DoubleParam *srplflag4 = surplus.add(0.0, MK_SURPLUS_VAR_NAME(), "bla").get();

    // we don't offer these: all are IntParam type when created dynamically.

#if 01
    Int32Param *srplflag5 = surplus.add_i(int32_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    UInt32Param *srplflag6 = surplus.add_ui(uint32_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    Int64Param *srplflag7 = surplus.add_i(int64_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    UInt64Param *srplflag8 = surplus.add_ui(uint64_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    Int8Param *srplflag9 = surplus.add_i(int8_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    UInt8Param *srplflag10 = surplus.add_ui(uint8_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    Int16Param *srplflag11 = surplus.add_i(int16_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    UInt16Param *srplflag12 = surplus.add_ui(uint16_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
#else
    IntParam *srplflag5a = surplus.add(int32_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    IntParam *srplflag6a = surplus.add(uint32_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    IntParam *srplflag7a = surplus.add(int64_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    IntParam *srplflag8a = surplus.add(uint64_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    IntParam *srplflag9a = surplus.add(int8_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    IntParam *srplflag10a = surplus.add(uint8_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    IntParam *srplflag11a = surplus.add(int16_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
    IntParam *srplflag12a = surplus.add(uint16_t{1}, MK_SURPLUS_VAR_NAME(), "bla").get();
#endif

    FloatParam *srplflag13 = surplus.add(1.0f, MK_SURPLUS_VAR_NAME(), "bla").get();

    StringSetParam *srplflag14 = surplus.add_ss({"a", "b", "?"}, MK_SURPLUS_VAR_NAME(), "bla").get();
    IntSetParam *srplflag15 = surplus.add_vs({1, 2, 7, 8, 9}, MK_SURPLUS_VAR_NAME(), "bla").get();
    BoolSetParam *srplflag16 = surplus.add_vs({false, false, true, true, true}, MK_SURPLUS_VAR_NAME(), "bla").get();
    DoubleSetParam *srplflag17 = surplus.add_vs({1.0, -2.0, 3.0}, MK_SURPLUS_VAR_NAME(), "bla").get();
    FloatSetParam *srplflag18 = surplus.add_vs({-1.0f, -10.0f, -100.0f}, MK_SURPLUS_VAR_NAME(), "bla").get();

    StringSetParam *srplflag14a = surplus.add(std::vector<std::string>{"a", "b", "?"}, MK_SURPLUS_VAR_NAME(), "bla").get();
    IntSetParam *srplflag15a = surplus.add(std::vector<int>{1, 2, 7, 8, 9}, MK_SURPLUS_VAR_NAME(), "bla").get();
    BoolSetParam *srplflag16a = surplus.add(std::vector<bool>{false, false, true, true, true}, MK_SURPLUS_VAR_NAME(), "bla").get();
    DoubleSetParam *srplflag17a = surplus.add(std::vector<double>{1.0, -2.0, 3.0}, MK_SURPLUS_VAR_NAME(), "bla").get();
    FloatSetParam *srplflag18a = surplus.add(std::vector<float>{-1.0f, -10.0f, -100.0f}, MK_SURPLUS_VAR_NAME(), "bla").get();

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
    // we'll do a wee bit of reporting to round things off at run-time so this becomes a decent little test routine
    // all by itself.

    ParamsVectorSet all_variables_of_interest({&mgr});
    auto writer = StdioReportWriter("-");

    ParamUtils::PrintParams(writer, all_variables_of_interest);
    ParamUtils::ReportParamsUsageStatistics(writer, all_variables_of_interest);

    std::cout << std::format("\n\nParameter values:\n\n  flag1 = {}\n  flag2 = {}\n  flag3 = \"{}\"\n  flag4 = {}\n\n", flag1.value(), flag2.value(), flag3.value(), flag4.value());

    return 0;
}




/*





========== Build completed at 20:37 and took 01,877 seconds ==========






*/


