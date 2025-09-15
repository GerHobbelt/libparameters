/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#pragma once

#ifndef _LIB_PARAMS_2ND_WAVE_CLASSES_IMPL_H_
#define _LIB_PARAMS_2ND_WAVE_CLASSES_IMPL_H_

#include <parameters/parameter_classes.h>
#include <parameters/parameter_class_shorthand.h>
#include <parameters/parameter_sets.h>
#include <parameters/parameter_surplus_sets.h>
#include <parameters/parameter_globals.h>

#include <parameters/helpers.h>
#include <parameters/impl/internal_helpers.h>

#include <cassert>

#include <parameters/sourceref_defstart.h>

namespace parameters {

// ------------------------------------------------------------------------------
// implement the remaining Param classes' methods, which required knowledge about ParamVectorSets etc.
// ------------------------------------------------------------------------------

#define PARAM_TEMPLATES_IMPLEMENTATION

#define TEMPLATE_PRELUDE											\
	template <class T, class Assistant, ParamType ClassTypeId>		\
		requires (IsSmallInteger16<T>())

#define TEMPLATE_CLASS     SmallValueTypedParam<T, Assistant, ClassTypeId>

#include <parameters/impl/parameter_class_event_handlers_impl_genx.h>

#include <parameters/impl/parameter_class_2nd_wave_impl_genx.h>

#undef TEMPLATE_CLASS     
#undef TEMPLATE_PRELUDE

#define TEMPLATE_PRELUDE											\
	template <class T, class Assistant, ParamType ClassTypeId>

#define TEMPLATE_CLASS     ValueTypedParam<T, Assistant, ClassTypeId>

#include <parameters/impl/parameter_class_event_handlers_impl_genx.h>

#include <parameters/impl/parameter_class_2nd_wave_impl_genx.h>

#undef TEMPLATE_CLASS     

#define TEMPLATE_CLASS     StringTypedParam<T, Assistant, ClassTypeId>

#include <parameters/impl/parameter_class_event_handlers_impl_genx.h>

#include <parameters/impl/parameter_class_2nd_wave_impl_genx.h>

#undef TEMPLATE_CLASS     

#define TEMPLATE_CLASS     RefTypedParam<T, Assistant, ClassTypeId>

#include <parameters/impl/parameter_class_event_handlers_impl_genx.h>

#include <parameters/impl/parameter_class_2nd_wave_impl_genx.h>

#undef TEMPLATE_CLASS     

#define TEMPLATE_CLASS     VectorTypedParam<T, Assistant, ClassTypeId>

#include <parameters/impl/parameter_class_event_handlers_impl_genx.h>

#include <parameters/impl/parameter_class_2nd_wave_impl_genx.h>

#undef TEMPLATE_CLASS
#undef TEMPLATE_PRELUDE

#undef PARAM_TEMPLATES_IMPLEMENTATION

} // namespace tesseract

#include <parameters/sourceref_defend.h>

#endif
