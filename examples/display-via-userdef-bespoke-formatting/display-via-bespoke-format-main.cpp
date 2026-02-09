
// showcase using libparameters with parameter bespoke formatting, using either the Param-provided formatting APIs 
// and/or bespoke formatting on a per-parameter basis using the userdef method handler/callback approach.

#include <parameters/parameters.h>

#include "monolithic_examples.h"

#include <iostream>
#include <format>

using namespace parameters;

namespace {

	BoolParam var1(false, "vb_1", "bla bla bla bla");
	IntParam var2(999, "vi_2", "bla bla bla bla");
	BoolParam var3(false, "vb_3", "bla bla bla bla");
	IntParam var4(42, "vi_4", "bla bla bla bla");

	Int8Param var5(-42, "vi8_5", "bla bla bla bla");
	UInt8Param var6(142, "vui8_6", "bla bla bla bla");
	Int16Param var7(-342, "vi16_7", "bla bla bla bla");
	UInt16Param var8(342, "vui16_8", "bla bla bla bla");
	Int32Param var9(-40042, "vi32_9", "bla bla bla bla");
	UInt32Param var10(40042, "vui32_10", "bla bla bla bla");
	Int64Param var11(-100000000042, "vi64_11", "bla bla bla bla");
	UInt64Param var12(100000000042, "vui64_12", "bla bla bla bla");

	FloatParam var13(423.1415, "vf_13", "bla bla bla bla");
	DoubleParam var14(42e87, "vd_14", "bla bla bla bla");

	StringParam var15("s42", "vs_15", "bla bla bla bla");

	// --------------

	StringSetParam var101({"a", "b", "c", "d", "e", "f"}, "vec_vs_101", "bla bla bla bla");
	IntSetParam var102({1, 2, 3, 4, 5, 6, 7}, "vec_vi_102", "bla bla bla bla");
	BoolSetParam var103({false, true, false, true, false, true, false, true}, "vec_vb_103", "bla bla bla bla");
	DoubleSetParam var104({1.0, -5e0, 3.14, 2.54e3, 7e6 / 3}, "vec_vd_104", "bla bla bla bla");
	FloatSetParam var105({1.0, -5e4, 3.14, 2.54e-4, 7e6 / 3}, "vec_vf_105", "bla bla bla bla");

	template <typename T>
	static void display(T &var) {
		// grab the var and display it:
		std::cout << std::format("Parameter value:  {} [{}] = {}\n   --> as string: {}\n", var.name_str(), var.value_type_str(), var.value(), var.formatted_value_str());
		std::cout << std::format("   --> direct: {}\n", var);
	}

} // namespace 

#if defined(BUILD_MONOLITHIC)
#define main param_display_userdef_bespoke_format_example_main
#endif

extern "C"
int main(int argc, const char **argv) {
	for (int i = 1; i < argc; i++) {
		const char *arg = argv[i];
		//var101.append_raw_value(arg);
	}

	display(var1);
	display(var2);
	display(var3);
	display(var4);
	display(var5);
	display(var6);
	display(var7);
	display(var8);
	display(var9);
	display(var10);
	display(var11);
	display(var12);
	display(var13);
	display(var14);
	display(var15);

	display(var101);
	display(var102);
	display(var103);
	display(var104);
	display(var105);

	return 0;
}
