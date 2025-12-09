/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_CLASSES_USERDEF_H_
#define _LIB_PARAMS_CLASSES_USERDEF_H_

#include <parameters/impl/internal_dev_diagnostics.h>
#include <parameters/parameter_class_fundamentals.h>
#include <parameters/parameter_class_base.h>
#include <parameters/parameter_class_value_typed.h>
#include <parameters/parameter_class_ref_typed.h>
#include <parameters/helpers.h>
#include <parameters/fmt-support.h>
#include <cstdint>
#include <string>
#include <vector>
#include <functional>


#include <parameters/sourceref_defstart.h>

namespace parameters {

} // namespace 

// --------------------------------------------------------------------------------------------------

// remove the macros to help set up the member prototypes

#ifdef PARAM_TEMPLATES_IMPLEMENTATION
#include <parameters/impl/parameter_class_userdef_impl.h>
#endif

#include <parameters/sourceref_defend.h>

#endif
