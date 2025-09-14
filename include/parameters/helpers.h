/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_HELPERS_H_
#define _LIB_PARAMS_HELPERS_H_

#include <parameters/CString.hpp>

#include <cstdint>
#include <string>


#include <parameters/sourceref_defstart.h>

namespace parameters {

	// --------------------------------------------------------------------------------------------------

	// Utility functions for working with Tesseract parameters.
	class Utilities {
	public:
		/**
		 * The default application source_type starts out as PARAM_VALUE_IS_SET_BY_ASSIGN.
		 * Discerning applications may want to set the default source type to PARAM_VALUE_IS_SET_BY_APPLICATION
		 * or PARAM_VALUE_IS_SET_BY_CONFIGFILE, depending on where the main workflow is currently at,
		 * while the major OCR tesseract APIs will set source type to PARAM_VALUE_IS_SET_BY_CORE_RUN
		 * (if the larger, embedding, application hasn't already).
		 *
		 * The purpose here is to be able to provide improved diagnostics reports about *who* did *what* to
		 * *which* parameters *when* exactly.
		 */
		static void set_current_application_default_param_source_type(ParamSetBySourceType source_type);

		/**
		 * Produces the current default application source type; intended to be used internally by our parameters support library code.
		 */
		static ParamSetBySourceType get_current_application_default_param_source_type();

		// Set the application name to be mentioned in libparameters' error messages.
		static void SetApplicationName(const char *appname = nullptr);
		static const std::string &GetApplicationName();

		// --------------------------------------------------------------------------------------------------

		// Resets all parameters back to default values;
		static void ResetToDefaults(const ParamsVectorSet &set, SOURCE_TYPE);
	};

} // namespace 

// --------------------------------------------------------------------------------------------------

// remove the macros to help set up the member prototypes

#include <parameters/sourceref_defend.h>

#endif
