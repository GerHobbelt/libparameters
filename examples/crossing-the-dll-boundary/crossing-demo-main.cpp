
// showcase using libparameters in a DLL+EXE environment, i.e. where some parameters are defined both
// in the DLL and EXE & all these parameters are used and reported on in the EXE.

#include <parameters/parameters.h>

#include "monolithic_examples.h"

#include <iostream>
#include <format>

using namespace parameters;

// defined/declared in crossing-dll.cpp, BUT WITH OTHER DEFAULT VALUES (so we can quickly spot whether the code actually jumped the DLL boundary or did not!):

using DUMMY = parameters::internal::DummyForDllCrossBoundaryImport;

extern PARAMLIB_DLL_API BoolParam var1;
extern PARAMLIB_DLL_API IntParam var2;
extern PARAMLIB_DLL_API BoolParam var3;
extern PARAMLIB_DLL_API IntParam var4;

extern PARAMLIB_DLL_API Int8Param var5;
extern PARAMLIB_DLL_API UInt8Param var6;
extern PARAMLIB_DLL_API Int16Param var7;
extern PARAMLIB_DLL_API UInt16Param var8;
extern PARAMLIB_DLL_API Int32Param var9;
extern PARAMLIB_DLL_API UInt32Param var10;
extern PARAMLIB_DLL_API Int64Param var11;
extern PARAMLIB_DLL_API UInt64Param var12;

extern PARAMLIB_DLL_API FloatParam var13;
extern PARAMLIB_DLL_API DoubleParam var14;

extern PARAMLIB_DLL_API StringParam var15;

// --------------

extern PARAMLIB_DLL_API StringSetParam var101;
extern PARAMLIB_DLL_API IntSetParam var102;
extern PARAMLIB_DLL_API BoolSetParam var103;
extern PARAMLIB_DLL_API DoubleSetParam var104;
extern PARAMLIB_DLL_API FloatSetParam var105;

namespace {

	template <typename T>
	static void display(T &var) {
		// grab the var and display it:
		std::cout << std::format("Parameter value:  {} [{}] = {}\n   --> as string: {}\n", var.name_str(), var.value_type_str(), var.value(), var.formatted_value_str());
		std::cout << std::format("   --> direct: {}\n", var);
	}

} // namespace 

extern "C"
PARAMLIB_DLL_API int function_exported_from_dll(void);

#if !defined(PARAMETERS_DYNAMICLIB)
#error "Make sure "PARAMETERS_DYNAMICLIB" define is set for both libparameters sources (DLL) and ditto for EXE build."
#endif

extern "C" void log_dbg_set_anti_crash_for_MSWin(int state);


#if defined(BUILD_MONOLITHIC)
#define main param_crossing_dll_boundary_example_main
#endif

extern "C"
int main(int argc, const char **argv) {
	log_dbg_set_anti_crash_for_MSWin(1);
	atexit([]() {
		log_dbg_set_anti_crash_for_MSWin(0);
	});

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

	return function_exported_from_dll();
}
