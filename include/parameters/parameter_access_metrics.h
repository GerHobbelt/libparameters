/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_ACCESS_METRICS_H_
#define _LIB_PARAMS_ACCESS_METRICS_H_

#include <parameters/dll_export_helper.h>
#include <parameters/parameter_class_fundamentals.h>

namespace parameters {

	// We track Param/Variable setup/changes/usage through this administrative struct.
	// It helps us to diagnose and report which tesseract Params (Variables) are actually
	// USED in which program section and in the program as a whole, while we can also 
	// diagnose which variables have been set up during this session, and by *whom*, as
	// some Params will have been modified due to others having been set, e.g. `debug_all`.
	typedef struct access_counts {
		// the current section's counts
		statistics_uint_t reading{0};
		statistics_uint_t writing{0};   // counting the number of *write* actions, answering the question "did we assign a value to this one during this run?"
		statistics_uint_t changing{0};  // counting the number of times a *write* action resulted in an actual *value change*, answering the question "did we use a non-default value for this one during this run?"
		statistics_uint_t faulting{0};  // counting the number of times a *parse* action produced a *fault* instead of a legal value to be written into the parameter.
	} access_counts_t;

} // namespace 

#endif
