/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_CLASSES_SET_INSTANCES_H_
#define _LIB_PARAMS_CLASSES_SET_INSTANCES_H_

#include <parameters/dll_export_helper.h>
#include <parameters/parameter_classes.h>
#include <parameters/parameter_class_shorthand.h>
#include <parameters/parameter_sets.h>
#include <parameters/fmt-support.h>
#include <cstdint>
#include <string>
#include <vector>
#include <type_traits>

namespace parameters {

	// template instances:

	// ready-made template instances:
	template <>
	IntParam *ParamsVectorSet::find<IntParam>(
			const char *name) const;
	template <>
	BoolParam *ParamsVectorSet::find<BoolParam>(
			const char *name) const;
	template <>
	DoubleParam *ParamsVectorSet::find<DoubleParam>(
			const char *name) const;
	template <>
	StringParam *ParamsVectorSet::find<StringParam>(
			const char *name) const;
	template <>
	Param *ParamsVectorSet::find<Param>(
			const char *name) const;

} // namespace 

#endif
