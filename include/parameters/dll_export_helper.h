/*
 * Helpers for DLL import/export for the libparameter classes/templates.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_DLL_EXPORT_HELPER_H_
#define _LIB_PARAMS_DLL_EXPORT_HELPER_H_


#if defined(_MSC_VER)
#if defined(PARAMETERS_DYNAMICLIB)
#if defined(BUILDING_LIBPARAMETERS)
#define PARAMLIB_DLL_API __declspec(dllexport)
#else
#define PARAMLIB_DLL_API __declspec(dllimport) 
#endif
#else  // PARAMETERS_DYNAMICLIB
#define PARAMLIB_DLL_API 
#endif
#else  // _MSC_VER
#define PARAMLIB_DLL_API 
#endif

namespace parameters {
	namespace internal {
		enum class DummyForDllCrossBoundaryImport {
			PARAMLIB_DLL_IMPORTED
		};
	}
}

#endif
