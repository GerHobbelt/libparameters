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
	BoolParam flag1(0, "f1", "bla");
	BoolParam flag1a(bool(0), "f1", "bla");
	IntParam flag2(0, "f2", "bla");
	//StringParam flag3(0, "f3", "bla");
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

	//StringSetParam flag14(0, "bla", "bla");
	//IntSetParam flag15(0, "bla", "bla");
	//BoolSetParam flag16(0, "bla", "bla");
	//DoubleSetParam flag17(0, "bla", "bla");
	//FloatSetParam flag18(0, "bla", "bla");
	
	StringSetParam flag14({""}, "bla", "bla");
	IntSetParam flag15({0}, "bla", "bla");
	BoolSetParam flag16({0}, "bla", "bla");
	DoubleSetParam flag17({0}, "bla", "bla");
	FloatSetParam flag18({0}, "bla", "bla");

#if 01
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

	std::cout << std::format("\n\nParameter values:\n\n  flag1 = {}\n  flag2 = {}\n  flag3 = \"{}\"\n  flag4 = {}\n\n", flag1.value(), flag2.value(), flag3.value(), flag4.value());
	return 0;
}

