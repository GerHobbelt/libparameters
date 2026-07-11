/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_HELPERS_H_
#define _LIB_PARAMS_HELPERS_H_

#include <parameters/dll_export_helper.h>
#include <parameters/CString.hpp>

#include <cstdint>
#include <string>


#include <parameters/sourceref_defstart.h>

namespace parameters {

	// --------------------------------------------------------------------------------------------------

	// Utility functions for working with Tesseract parameters.
	class PARAMLIB_DLL_API AppUtilities {
	public:
		// Set the application name to be mentioned in libparameters' error messages.
		static void SetApplicationName(const char *appname = nullptr);
		static const std::string &GetApplicationName();
	};

	// --------------------------------------------------------------------------------------------------

	class ParamsVectorSet;

	class PARAMLIB_DLL_API Utilities {
	public:
		// Resets all parameters back to default values;
		static void ResetToDefaults(const ParamsVectorSet &set);
	};

} // namespace 

// --------------------------------------------------------------------------------------------------

// remove the macros to help set up the member prototypes

#include <parameters/sourceref_defend.h>

#endif
